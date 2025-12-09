#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <dht.h>
#include "ssd1366.h"
#include "nvs_flash.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include "freertos/semphr.h"

#include "wifi.h"
#include "mqtt.h"

#define SENSOR_TYPE DHT_TYPE_DHT11
#define GPIO_DHT_PORT 4
#define SDA_PIN 21
#define SCL_PIN 22
#define KY031_PIN 5
#define TAG_DISPLAY "DISPLAY"

volatile int ky031_state = 0;
volatile int knock_event = 0;

SemaphoreHandle_t conexaoWifiSemaphore;
SemaphoreHandle_t conexaoMQTTSemaphore;

void conectadoWifi(void* params)
{
	while (true)
	{
		if (xSemaphoreTake(conexaoWifiSemaphore, portMAX_DELAY))
		{
			// Processamento Internet
			mqtt_start();
		}
	}
}

// Handler de interrupção para o sensor KY-031
void IRAM_ATTR knock_isr_handler(void* arg) {
	knock_event = 1;
}

// Task para tratar o evento de knock
void task_knock_sensor(void* params) {
	while (1) {
		if (knock_event) {
			knock_event = 0;
			ky031_state = !ky031_state;
			printf("Knock detected! Estado: %d\n", ky031_state);
		}
		vTaskDelay(50 / portTICK_PERIOD_MS);
	}
}

// Ponteiro para função de atualização do display
void (*atualizar_display_cb)(const char* mensagem) = NULL;

// Função de atualização do Display OLED 0.98 (I2c)
void atualizar_display(const char* mensagem) {
	ssd1306_display_clear(NULL);
	vTaskDelay(100 / portTICK_PERIOD_MS);
	ssd1306_display_text((void*)mensagem);
}

// Task para enviar dados do sensor de temperatura DHT11 via MQTT
void task_sensor_temperatura(void* params) {
	if (xSemaphoreTake(conexaoMQTTSemaphore, portMAX_DELAY)) {
		while (true) {
			char data[100];
			float temperature, humidity;
			gpio_set_pull_mode(GPIO_DHT_PORT, GPIO_PULLUP_ONLY);
			if (dht_read_float_data(SENSOR_TYPE, GPIO_DHT_PORT, &humidity, &temperature) == ESP_OK) {
				if (ky031_state)
					sprintf(data, "\n\n Umidade: %.1f%%\n", humidity);
				else
					sprintf(data, "\n\n Temp: %.1f C\n", temperature);

				// sprintf(data, "\n\n Umidade: %.1f%%\n Temp: %.1f C\n", humidity, temperature);
				mqtt_envia_mensagem("sensores/temperatura", data);
				sprintf(data, "{\"umidade\": %.1f, \n\"temperatura\": %.1f}", humidity, temperature);
				mqtt_envia_mensagem("v1/devices/me/telemetry", data);

				static int request = 0;
				sprintf(data, "{\"quantidade\": %d , \n\"umidade\": %.1f, \n\"temperatura\": %.1f}", request++, humidity, temperature);
				mqtt_envia_mensagem("v1/devices/me/attributes", data);
			}
			else
				printf("Could not read data from sensor\n");

			vTaskDelay(2000 / portTICK_PERIOD_MS);
		}
	}
}

void app_main(void) {
	// Inicializa o NVS
	esp_err_t ret = nvs_flash_init();
	if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
		ESP_ERROR_CHECK(nvs_flash_erase());
		ret = nvs_flash_init();
	}
	ESP_ERROR_CHECK(ret);

	conexaoWifiSemaphore = xSemaphoreCreateBinary();
	conexaoMQTTSemaphore = xSemaphoreCreateBinary();

	// Configura o pino do KY-031 como entrada com interrupção na borda de descida
	gpio_config_t io_conf = {
		.intr_type = GPIO_INTR_NEGEDGE,
		.mode = GPIO_MODE_INPUT,
		.pin_bit_mask = (1ULL << KY031_PIN),
		.pull_up_en = GPIO_PULLUP_ENABLE
	};
	gpio_config(&io_conf);
	gpio_install_isr_service(0);
	gpio_isr_handler_add(KY031_PIN, knock_isr_handler, NULL);

	wifi_start();
	i2c_master_init();
	ssd1306_init();

	atualizar_display_cb = atualizar_display;
	xTaskCreate(&conectadoWifi, "Conexão ao MQTT", 4096, NULL, 1, NULL);
	xTaskCreate(&task_sensor_temperatura, "Sensor Temperatura DHT11", 4096, NULL, 1, NULL);
	xTaskCreate(&task_knock_sensor, "Task Knock Sensor", 2048, NULL, 1, NULL);
}
