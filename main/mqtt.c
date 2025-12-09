#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "esp_system.h"
#include "esp_event.h"
#include "esp_netif.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/queue.h"

#include "lwip/sockets.h"
#include "lwip/dns.h"
#include "lwip/netdb.h"

#include "esp_log.h"
#include "mqtt_client.h"

#include "mqtt.h"


#define TAG "MQTT"

extern SemaphoreHandle_t conexaoMQTTSemaphore;
esp_mqtt_client_handle_t client_tb; // ThingsBoard
esp_mqtt_client_handle_t client_mosq; // Mosquitto

static void log_error_if_nonzero(const char* message, int error_code)
{
    if (error_code != 0) {
        ESP_LOGE(TAG, "Last error %s: 0x%x", message, error_code);
    }
}

// Ponteiro para função de callback definida no main
extern void (*atualizar_display_cb)(const char* mensagem);

static void mqtt_event_handler_tb(void* handler_args, esp_event_base_t base, int32_t event_id, void* event_data)
{
    ESP_LOGD(TAG, "Event dispatched from event loop base=%s, event_id=%d", base, (int)event_id);
    esp_mqtt_event_handle_t event = event_data;
    esp_mqtt_client_handle_t client = event->client;
    int msg_id;
    switch ((esp_mqtt_event_id_t)event_id) {
    case MQTT_EVENT_CONNECTED:
        ESP_LOGI(TAG, "MQTT_EVENT_CONNECTED");
        xSemaphoreGive(conexaoMQTTSemaphore);
        break;
    case MQTT_EVENT_DISCONNECTED:
        ESP_LOGI(TAG, "MQTT_EVENT_DISCONNECTED");
        break;

    case MQTT_EVENT_SUBSCRIBED:
        ESP_LOGI(TAG, "MQTT_EVENT_SUBSCRIBED, msg_id=%d", event->msg_id);
        msg_id = esp_mqtt_client_publish(client, "/topic/qos0", "data", 0, 0, 0);
        ESP_LOGI(TAG, "sent publish successful, msg_id=%d", msg_id);
        break;
    case MQTT_EVENT_UNSUBSCRIBED:
        ESP_LOGI(TAG, "MQTT_EVENT_UNSUBSCRIBED, msg_id=%d", event->msg_id);
        break;
    case MQTT_EVENT_PUBLISHED:
        ESP_LOGI(TAG, "MQTT_EVENT_PUBLISHED, msg_id=%d", event->msg_id);
        break;
    case MQTT_EVENT_DATA:
        ESP_LOGI(TAG, "MQTT_EVENT_DATA");
        printf("TOPIC=%.*s\r\n", event->topic_len, event->topic);
        printf("DATA=%.*s\r\n", event->data_len, event->data);
        break;
    case MQTT_EVENT_ERROR:
        ESP_LOGI(TAG, "MQTT_EVENT_ERROR");
        if (event->error_handle->error_type == MQTT_ERROR_TYPE_TCP_TRANSPORT) {
            log_error_if_nonzero("reported from esp-tls", event->error_handle->esp_tls_last_esp_err);
            log_error_if_nonzero("reported from tls stack", event->error_handle->esp_tls_stack_err);
            log_error_if_nonzero("captured as transport's socket errno", event->error_handle->esp_transport_sock_errno);
            ESP_LOGI(TAG, "Last errno string (%s)", strerror(event->error_handle->esp_transport_sock_errno));

        }
        break;
    default:
        ESP_LOGI(TAG, "Other event id:%d", event->event_id);
        break;
    }
}

static void mqtt_event_handler_mosq(void* handler_args, esp_event_base_t base, int32_t event_id, void* event_data)
{
    ESP_LOGD(TAG, "Event dispatched from event loop base=%s, event_id=%d", base, (int)event_id);
    esp_mqtt_event_handle_t event = event_data;
    esp_mqtt_client_handle_t client = event->client;
    int msg_id;
    switch ((esp_mqtt_event_id_t)event_id) {
    case MQTT_EVENT_CONNECTED:
        ESP_LOGI(TAG, "MQTT_EVENT_CONNECTED (Mosquitto)");
        msg_id = esp_mqtt_client_subscribe(client, "sensores/temperatura", 0);
        ESP_LOGI(TAG, "Inscrito no tópico (Mosquitto): sensores/temperatura, ID: %d", msg_id);
        break;
    case MQTT_EVENT_DISCONNECTED:
        ESP_LOGI(TAG, "MQTT_EVENT_DISCONNECTED");
        break;

    case MQTT_EVENT_SUBSCRIBED:
        ESP_LOGI(TAG, "MQTT_EVENT_SUBSCRIBED, msg_id=%d", event->msg_id);
        msg_id = esp_mqtt_client_publish(client, "/topic/qos0", "data", 0, 0, 0);
        ESP_LOGI(TAG, "sent publish successful, msg_id=%d", msg_id);
        break;
    case MQTT_EVENT_UNSUBSCRIBED:
        ESP_LOGI(TAG, "MQTT_EVENT_UNSUBSCRIBED, msg_id=%d", event->msg_id);
        break;
    case MQTT_EVENT_PUBLISHED:
        ESP_LOGI(TAG, "MQTT_EVENT_PUBLISHED, msg_id=%d", event->msg_id);
        break;
    case MQTT_EVENT_DATA:
        ESP_LOGI(TAG, "MQTT_EVENT_DATA");
        printf("TOPIC=%.*s\r\n", event->topic_len, event->topic);
        printf("DATA=%.*s\r\n", event->data_len, event->data);
        // Atualiza display se for o tópico de temperatura
        if (strncmp(event->topic, "sensores/temperatura", event->topic_len) == 0) {
            // Garante que o payload é uma string válida
            char payload[128];
            int len = event->data_len < sizeof(payload) - 1 ? event->data_len : sizeof(payload) - 1;
            memcpy(payload, event->data, len);
            payload[len] = '\0';
            if (atualizar_display_cb) atualizar_display_cb(payload);
        }
        break;
    case MQTT_EVENT_ERROR:
        ESP_LOGI(TAG, "MQTT_EVENT_ERROR");
        if (event->error_handle->error_type == MQTT_ERROR_TYPE_TCP_TRANSPORT) {
            log_error_if_nonzero("reported from esp-tls", event->error_handle->esp_tls_last_esp_err);
            log_error_if_nonzero("reported from tls stack", event->error_handle->esp_tls_stack_err);
            log_error_if_nonzero("captured as transport's socket errno", event->error_handle->esp_transport_sock_errno);
            ESP_LOGI(TAG, "Last errno string (%s)", strerror(event->error_handle->esp_transport_sock_errno));

        }
        break;
    default:
        ESP_LOGI(TAG, "Other event id:%d", event->event_id);
        break;
    }
}

void mqtt_start()
{
    // ThingsBoard client
    esp_mqtt_client_config_t tb_config = {
        .broker.address.uri = "mqtt://tb.fse.lappis.rocks",
        .credentials.username = "cyWrepcfOdWvYLP86sHi"
    };
    client_tb = esp_mqtt_client_init(&tb_config);
    esp_mqtt_client_register_event(client_tb, ESP_EVENT_ANY_ID, mqtt_event_handler_tb, NULL);
    esp_mqtt_client_start(client_tb);

    // Mosquitto client (ajuste o endereço conforme necessário)
    esp_mqtt_client_config_t mosq_config = {
        .broker.address.uri = "mqtt://test.mosquitto.org"
    };
    client_mosq = esp_mqtt_client_init(&mosq_config);
    esp_mqtt_client_register_event(client_mosq, ESP_EVENT_ANY_ID, mqtt_event_handler_mosq, NULL);
    esp_mqtt_client_start(client_mosq);
}


void mqtt_envia_mensagem(char* topico, char* mensagem)
{
    int message_id = -1;
    // Envia para Mosquitto se for sensores/temperatura
    if (strcmp(topico, "sensores/temperatura") == 0) {
        message_id = esp_mqtt_client_publish(client_mosq, topico, mensagem, 0, 1, 0);
        ESP_LOGI(TAG, "Mensagem enviada (Mosquitto), ID: %d", message_id);
    }
    // Envia para ThingsBoard se for telemetry ou attributes
    else if (strcmp(topico, "v1/devices/me/telemetry") == 0 || strcmp(topico, "v1/devices/me/attributes") == 0) {
        message_id = esp_mqtt_client_publish(client_tb, topico, mensagem, 0, 1, 0);
        ESP_LOGI(TAG, "Mensagem enviada (ThingsBoard), ID: %d", message_id);
    }
    else {
        ESP_LOGW(TAG, "Tópico desconhecido: %s", topico);
    }
}