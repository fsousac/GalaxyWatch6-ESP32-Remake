# **Galaxy Watch 6 - Sensors Remake**

## **1. Objetivos**

O presente trabalho tem como proposta realizar uma investigação teórica e exploratória sobre o dispositivo embarcado Samsung Galaxy Watch 6, analisando suas funcionalidades principais e avaliando de que forma algumas delas poderiam ser reproduzidas, total ou parcialmente, utilizando uma ESP32 combinada a sensores simples disponíveis para essa plataforma.

Busca-se compreender as limitações entre um sistema embarcado avançado e um protótipo de baixo custo, além de demonstrar como conceitos de sensores, comunicação MQTT, interação e exibição dinâmica podem ser aplicados. O projeto resultante consiste em um protótipo capaz de:

- Coletar temperatura e umidade através do sensor DHT11;

- Detectar toque capacitivo com o KY-031, emulando interações básicas semelhantes ao toque do smartwatch;

- Exibir dinamicamente dados em uma tela OLED, alternando entre temperatura e umidade com base no toque;

- Enviar dados em tempo real para dois brokers MQTT diferentes, incluindo o ThingsBoard, permitindo monitoramento remoto.

## **2. Seleção do sistema embarcado**

Para este trabalho, escolhemos o Samsung Galaxy Watch 6 como referência principal. A decisão foi motivada pelo fato de ele ser um smartwatch moderno, muito completo e amplamente utilizado. Ele combina diversos sensores, boa capacidade de processamento e uma interface pensada para uso constante, o que o torna um excelente exemplo de sistema embarcado avançado.

O Galaxy Watch 6 utiliza um hardware robusto, baseado no SoC Exynos W930, além de sensores biométricos, GPS, Bluetooth, Wi-Fi e uma tela sensível ao toque muito responsiva. Tudo isso funciona de forma integrada e eficiente, permitindo monitoramento contínuo de dados, interação com o usuário e envio de informações para plataformas externas. Por essas características, ele é ideal para entendermos como sistemas embarcados reais operam no dia a dia.

Como o nosso objetivo não é reproduzir todas as funções do relógio, mas sim entender seu funcionamento e criar uma versão simplificada, optamos por usar a placa ESP32 junto com sensores mais acessíveis. As escolhas feitas para o protótipo seguiram principalmente critérios de praticidade, facilidade de implementação e compatibilidade com a comunicação via MQTT e com o ThingsBoard.

As principais decisões foram:

- Trocar o sensor de temperatura inicial pelo DHT11, pois ele é simples de usar e já fornece temperatura e umidade de forma digital, eliminando a necessidade de ADC ou calibração manual.

- Adicionar o sensor de toque KY-31, que funciona como uma forma básica de interação com o sistema. No protótipo, um toque altera uma variável que define se a tela deve mostrar temperatura ou umidade.

- Atualizar a tela por meio de um callback, seguindo uma lógica parecida com a de dispositivos vestíveis reais. A tela é atualizada sempre que o sistema recebe uma nova mensagem no tópico sensores/temperatura do broker MQTT interno.

- Usar dois brokers MQTT diferentes, cada um com uma função:

  - mqtt://test.mosquitto.org para a comunicação interna entre os componentes da ESP32.

  - mqtt://tb.fse.lappis.rocks para enviar dados ao ThingsBoard usado no laboratório.

Enviar os dados em tempo real para o ThingsBoard, o que permite visualizar as informações de forma organizada, semelhante ao que acontece em plataformas de saúde de smartwatches comerciais.

Com essas escolhas, conseguimos um equilíbrio entre estudar um sistema real e montar uma versão simplificada, mas funcional, que mostra claramente como sensores, comunicação e interface trabalham juntos em um dispositivo vestível. O protótipo não tenta replicar tudo o que o Galaxy Watch 6 faz, mas captura o essencial do funcionamento de um sistema embarcado moderno.

## **3. Informações sobre o sistema**

O **Samsung Galaxy Watch 6** é um smartwatch de sexta geração desenvolvido pela Samsung Electronics que foi lançado oficialmente em julho de 2023 com o objetivo de oferecer monitoramento abrangente de saúde, rastreamento de atividades físicas e conectividade inteligente com dispositivos móveis <sup><a href="#ref:samsung-launch">1</a></sup>.
Integrado ao ecossistema Samsung por meio do aplicativo "Galaxy Wearable" e "Samsung Health", o Galaxy Watch 6 utiliza uma combinação de sensores avançados, processamento local e conectividade sem fio para proporcionar uma experiência completa de wearable <sup><a href="#ref:samsung-specs">2</a></sup>.

Fisicamente, o dispositivo está disponível em duas versões: 40mm e 44mm de diâmetro, com espessuras de 9,0mm e 10,5mm respectivamente, pesando 28,7g (40mm) e 33,3g (44mm). Sua estrutura é composta por uma caixa em alumínio Armor com tela Super AMOLED Always On protegida por vidro Sapphire Crystal, como mostra a Figura 1, conferindo resistência e durabilidade excepcionais <sup><a href="#ref:samsung-specs">2</a></sup>. O Galaxy Watch 6 possui certificação de resistência à água 5ATM e classificação IP68, permitindo submersão até 50 metros e uso durante atividades aquáticas.

Em relação ao compromisso da Samsung com sustentabilidade, o Galaxy Watch 6 foi desenvolvido seguindo os princípios da "Galaxy for the Planet", incluindo:

- Utilização de 15% de material reciclado na caixa de alumínio
- Embalagem 100% livre de plástico, feita com papel certificado FSC
- Redução de 30% no consumo energético em comparação ao modelo anterior
- Programa de reciclagem e trade-in disponível globalmente
- Certificação EPEAT Gold para produtos eletrônicos sustentáveis

Além disso, o dispositivo foi projetado para oferecer até 40 horas de uso típico com uma única carga, reduzindo a frequência de carregamento e aumentando a longevidade do produto <sup><a href="#ref:samsung-specs">2</a></sup>. O uso típico considera: Always On Display ativado, rastreamento de exercícios por 1 hora/dia, 90 notificações, 200 verificações de tela e 5 minutos de chamadas por dia.

![Galaxy Watch 6](https://images.samsung.com/pt/galaxy-watch6/feature/galaxy-watch6-kv-pc.jpg)

**Figura 1:** Samsung Galaxy Watch 6 44mm <sup><a href="#ref:samsung-specs">2</a></sup>.

A configuração inicial é intuitiva e conecta o Galaxy Watch 6 a smartphones Android (preferencialmente Samsung Galaxy) através do aplicativo Galaxy Wearable, oferecendo sincronização automática de dados, configurações personalizáveis e acesso ao ecossistema de aplicativos Wear OS.

![Galaxy Watch 6 Setup](https://images.samsung.com/ie/galaxy-watch6/feature/galaxy-watch6-safety-pc.jpg)

**Figura 2:** Processo de configuração do Galaxy Watch 6 <sup><a href="#ref:samsung-specs">2</a></sup>.

A principal inovação do Galaxy Watch 6 está na integração de sensores de saúde de nova geração, incluindo o sensor BioActive 3-em-1 que oferece monitoramento contínuo de frequência cardíaca, SpO₂ e composição corporal através do primeiro sensor de análise de impedância bioelétrica (BIA) em um smartwatch. O dispositivo também introduz o Sleep Coaching personalizado com IA e rastreamento avançado de ciclos do sono.

![Galaxy Watch 6 Health Features](https://images.samsung.com/ie/galaxy-watch6/feature/galaxy-watch6-progress-endframe-pc.jpg)

**Figura 3:** Funcionalidades de monitoramento de saúde do Galaxy Watch 6 <sup><a href="#ref:samsung-specs">2</a></sup>.

O sistema de personalização permite criar mostradores customizados usando fotos pessoais, com milhares de opções disponíveis na Galaxy Store. O Galaxy Watch 6 também oferece funcionalidades avançadas como controle de câmera remoto, localização do smartphone, pagamentos via Samsung Pay NFC e integração com SmartThings para controle de dispositivos domésticos inteligentes.

![Galaxy Watch 6 Customization](https://images.samsung.com/ie/galaxy-watch6/feature/galaxy-watch6-customize-pc.jpg)

**Figura 4:** Opções de personalização e mostradores do Galaxy Watch 6 <sup><a href="#ref:samsung-specs">2</a></sup>.

No que diz respeito à segurança e privacidade, o Galaxy Watch 6 conta com o Samsung Knox Vault, que protege dados biométricos em hardware dedicado, criptografia de ponta a ponta para sincronização de dados de saúde e controles granulares de privacidade que permitem ao usuário definir quais dados compartilhar e com quais aplicativos.

No Brasil, o produto está disponível nas lojas oficiais Samsung e principais varejistas pelo valor de **1.899 reais (40mm)** e **2.199 reais (44mm)** (_Visto em: 8 de novembro de 2025_), podendo variar conforme promoções. A Samsung também oferece uma ampla gama de pulseiras oficiais em diversos materiais: silicone, couro, tecido e aço inoxidável.

Por fim, o Galaxy Watch 6 é compatível com recursos de acessibilidade como TalkBack, ampliador de tela, alto contraste, legendas automáticas e controle por gestos, garantindo uma experiência inclusiva para usuários com diferentes necessidades.

## **Listagem de características:**

Visão geral da arquitetura interna do Samsung Galaxy Watch 6:

![Galaxy Watch 6 Internal Architecture](img/gw6_internal.png)

**Figura 6:** Arquitetura interna e componentes principais do Galaxy Watch 6 <sup><a href="#ref:samsung-teardown">4</a></sup>.

## **3.1. Unidade de Processamento:**

### **3.1.1 Introdução ao SoC**

O Samsung Galaxy Watch 6 é equipado com o processador **Exynos W930**, um SoC (System on a Chip) de 5nm desenvolvido especificamente pela Samsung para dispositivos wearables de alto desempenho.

![Exynos W930](https://www.edivaldobrito.com.br/wp-content/uploads/2023/07/samsung-revelou-detalhes-do-processador-exynos-w930.webp)

**Figura 7:** Samsung Exynos W930 - Processador especializado para wearables <sup><a href="#ref:exynos-w930">5</a></sup>.

O SoC Exynos W930 integra, em um único encapsulamento, a CPU dual-core, GPU Mali-G68 MP1, NPU para processamento de IA, interfaces de comunicação (I2C, SPI, UART), controladores de memória LPDDR4 e eUFS, e módulos especializados para sensores biométricos. Esta integração reduz significativamente o consumo energético, melhora a eficiência térmica e permite o processamento local de algoritmos complexos de saúde e fitness.

O Exynos W930 é otimizado para aplicações de ultra-baixo-consumo (ULP - Ultra Low Power) em wearables, oferecendo até 20% mais eficiência energética comparado à geração anterior, permitindo maior duração da bateria sem comprometer o desempenho.

### **3.1.2 Arquitetura e Performance:**

- **CPU:** Dual-core Cortex-A55 baseado em ARMv8.2, otimizado para eficiência energética
- **GPU:** Mali-G68 MP1 com suporte a Vulkan API para renderização eficiente de interfaces
- **NPU:** Unidade de processamento neural dedicada para IA e machine learning local
- **Processo de fabricação:** 5nm FinFET para máxima eficiência energética
- **Frequência:** Até 1,4 GHz com dynamic frequency scaling

### **3.1.3 Componentes-chave integrados no Exynos W930:**

- **Processador de sinais digitais (DSP):** Para processamento de áudio e sensores em tempo real
- **Controlador de display:** Suporte nativo para Super AMOLED com Always On Display
- **Secure Element:** Samsung Knox Vault para proteção de dados biométricos
- **Conectividade integrada:** Bluetooth 5.3, Wi-Fi 802.11 a/b/g/n, NFC
- **Controladores de sensores:** Interfaces dedicadas para sensores biométricos e IMU
- **Power Management Unit (PMU):** Gerenciamento inteligente de energia com múltiplos domínios

## **3.2. Memória:**

O Galaxy Watch 6 utiliza uma combinação otimizada de memórias para garantir performance e eficiência energética:

**Memória RAM:** 2GB LPDDR4X de baixo consumo, operando a 1866 MHz, proporcionando multitasking fluido entre aplicativos e watchfaces complexos.

**Armazenamento interno:** 16GB eUFS 3.0 (embedded Universal Flash Storage), oferecendo velocidades de leitura superiores a 1000 MB/s e escrita de até 400 MB/s, essencial para carregamento rápido de aplicativos e sincronização de dados.

![Memory Architecture](https://img.global.news.samsung.com/global/wp-content/uploads/2019/03/Samsung-12GB-LPDDR4X_main.jpg)

**Figura 8:** Arquitetura de memória LPDDR4X utilizada no Galaxy Watch 6 <sup><a href="#ref:samsung-memory">6</a></sup>.

A memória eUFS 3.0 incorpora tecnologias de wear leveling e error correction code (ECC) para garantir longevidade e confiabilidade dos dados armazenados, crucial em dispositivos que operam continuamente.

## **3.3. Sistema Operacional:**

O Galaxy Watch 6 executa o **Wear OS 4.0** (baseado no Android 13) com a interface personalizada **One UI Watch 5.0** da Samsung.

### **3.3.1 Wear OS 4.0:**

- Kernel Linux otimizado para wearables
- Runtime otimizado para aplicações Android em dispositivos de recursos limitados
- Suporte nativo a Kotlin e Java para desenvolvimento de aplicativos
- Google Play Services para wearables integrado

### **3.3.2 One UI Watch 5.0:**

- Interface redesenhada com foco em usabilidade com uma mão
- Integração profunda com aplicativos Samsung (Samsung Health, Samsung Pay, Galaxy Store)
- Mostradores personalizáveis com complications inteligentes
- Otimizações específicas para hardware Samsung

## **3.4. Sensores e Atuadores:**

### **3.4.1 Sensor BioActive (3-em-1):**

O sensor proprietário da Samsung combina três tecnologias de monitoramento em um único módulo:

![BioActive Sensor](https://img.global.news.samsung.com/global/wp-content/uploads/2024/01/Galaxy-Watch-Advanced-Sensor-Tech_Thumb1000.jpg)

**Figura 9:** Sensor BioActive 3-em-1 do Galaxy Watch 6 <sup><a href="#ref:bioactive-sensor">7</a></sup>.

- **Sensor óptico de frequência cardíaca:** 8 LEDs verdes + 4 fotodiodos para maior precisão
- **Sensor de SpO₂:** LEDs vermelhos e infravermelhos para oximetria de pulso
- **Sensor BIA (Bioelectrical Impedance Analysis):** Primeiro em smartwatch, mede composição corporal

### **3.4.2 IMU (Unidade de Medição Inercial):**

- **Acelerômetro 3-eixos:** ±16g, detecção de movimento e gestos
- **Giroscópio 3-eixos:** ±2000 dps, detecção de rotação precisa
- **Magnetômetro 3-eixos:** Bússola digital e calibração de orientação

### **3.4.3 Sensores Ambientais:**

- **Sensor de luz ambiente:** Ajuste automático de brilho da tela
- **Sensor de temperatura:** Monitoramento térmico do dispositivo
- **Barômetro:** Medição de altitude e pressão atmosférica para fitness

### **3.4.4 Atuadores:**

- **Motor haptic linear:** Feedback tátil preciso e de baixo consumo
- **Alto-falante:** Driver de 15mm para chamadas e notificações
- **Microfone:** Array de 2 microfones com cancelamento de ruído

## **3.5. Interfaces de Comunicação com Fio:**

Não foram encontradas documentações específicas sobre interfaces de comunicação com fio no Galaxy Watch 6. Entretanto, acredita-se que internamente o dispositivo utilize protocolos padrão para comunicação entre o SoC e os sensores, como I2C, SPI e UART, conforme é comum em dispositivos embarcados dessa categoria.

Para nossa implementação usaremos os protocolos UART e I2C para comunicação com os sensores e displays conectados à ESP32.

## **3.6. Interfaces de Comunicação Sem Fio:**

O Galaxy Watch 6 possui múltiplas antenas integradas para diferentes protocolos:

### **3.6.1 Bluetooth 5.3:**

- Alcance: até 10 metros
- Low Energy (LE) para eficiência energética
- Codec SBC, AAC e Samsung Scalable para áudio
- Múltiplas conexões simultâneas

### **3.6.2 Wi-Fi 802.11 a/b/g/n:**

- Frequências: 2.4GHz e 5GHz
- Suporte a WPA3 para segurança
- Funcionalidade standalone (sem smartphone)

### **3.6.3 NFC (Near Field Communication):**

- Frequência: 13.56 MHz
- Alcance: até 4cm
- Samsung Pay para pagamentos contactless
- Emulação de cartão (HCE - Host Card Emulation)

### **3.6.4 GPS Multi-GNSS:**

- GPS, GLONASS, Galileo, BeiDou
- Assistência A-GPS para localização rápida
- Precisão: ~3 metros em condições ideais

## **3.7. Unidades de Entrada/Saída (I/O):**

### **3.7.1 Interface do Usuário:**

- **Display:** Super AMOLED 1.3" (40mm) / 1.5" (44mm), 432x432 pixels
- **Touch:** Capacitivo multi-touch com palm rejection
- **Botões físicos:** 2 botões (Home/Back + função customizável)
- **Bezel rotativo:** Navegação intuitiva (apenas versão Classic)

### **3.7.2 Conectores Físicos:**

- **Pogo pins:** 4 contatos magnéticos para carregamento
- **Porta de debug:** Interface oculta para desenvolvimento

## **3.8. Fonte de Energia e Sistema de Alimentação:**

### **3.8.1 Bateria:**

- **40mm:** 300 mAh Li-ion
- **44mm:** 425 mAh Li-ion
- **Ciclos de carga:** >500 ciclos mantendo 80% da capacidade
- **Tempo de vida útil:** 2-3 anos de uso típico

![Battery Technology](img/gw6_battery.png)

**Figura 12:** Bateria do Galaxy Watch 6 <sup><a href="#ref:samsung-battery-tech">8</a></sup>.

### **3.8.2 Sistema de Carregamento:**

- **Carregamento sem fio:** Qi 5W
- **Tempo de carga:** 0-100% em ~80 minutos
- **Carregamento rápido:** 0-45% em 30 minutos

### **3.8.3 Gerenciamento de Energia:**

- **PMIC (Power Management IC):** Múltiplos rails de tensão (1.8V, 3.3V, 5V)
- **Adaptive Battery:** IA para otimização de consumo baseada em padrões de uso
- **Ultra Power Saving Mode:** Até 4 dias de autonomia básica

## **3.9. Firmware e Atualizações:**

O firmware do Galaxy Watch 6 é baseado em uma arquitetura multicamadas:

### **3.9.1 Bootloader:**

- **Samsung Secure Boot:** Verificação criptográfica de integridade
- **TrustZone:** Execução segura de código crítico
- **Recovery Mode:** Sistema de recuperação para atualizações

### **3.9.2 Sistema de Atualizações:**

- **OTA (Over-The-Air):** Atualizações automáticas via Wi-Fi
- **Incremental Updates:** Patches de segurança mensais
- **Knox Vault Updates:** Atualizações de segurança isoladas

## **3.10. Unidade de Proteção e Segurança:**

### **3.10.1 Samsung Knox Vault:**

- **Hardware Security Module (HSM):** Processador dedicado para criptografia
- **Secure Storage:** Armazenamento isolado para dados biométricos
- **Tamper Resistance:** Proteção contra ataques físicos

### **3.10.2 Certificações de Segurança:**

- **Common Criteria EAL4+:** Avaliação internacional de segurança
- **FIPS 140-2 Level 3:** Padrão americano para módulos criptográficos
- **Samsung Knox Platform:** Plataforma de segurança empresarial

## **3.11. Interface com o Usuário (UI):**

O Galaxy Watch 6 oferece múltiplas formas de interação:

### **3.11.1 Aplicativo Galaxy Wearable:**

- Configuração inicial e pareamento
- Customização de notificações e configurações
- Gerenciamento de aplicativos e watchfaces
- Análise de dados de fitness e saúde

![Galaxy Wearable App](https://play-lh.googleusercontent.com/5ejRkFudTwReFHZtAQCGwr3BMNrFV6QrSCR0Jw1J68yGE9eCyLonYhqngfagC5WW40lV=w2560-h1440-rw)

**Figura 13:** Interface do aplicativo Galaxy Wearable <sup><a href="#ref:galaxy-wearable">9</a></sup>.

### **3.11.2 Samsung Health:**

- Monitoramento contínuo de saúde
- Análise avançada de sono com IA
- Planos de treino personalizados
- Compartilhamento de dados com profissionais de saúde

## **3.12 Análise técnica do funcionamento**

O Galaxy Watch 6 pode ser compreendido como a integração dos seguintes blocos funcionais:

- **Sensores:** IMU, cardíaco, termômetro e SpO₂ — responsáveis pela captura de dados físicos e fisiológicos;
- **Processamento:** SoC Exynos W930 — executa o sistema operacional e os cálculos de análise;
- **Conectividade:** Bluetooth, Wi-Fi, NFC e GPS — comunicação e integração com dispositivos externos;
- **Interface:** tela AMOLED sensível ao toque e botões físicos;
- **Energia:** bateria interna recarregável com gerenciamento inteligente de consumo.

Tecnologias fundamentais ao funcionamento:

- Sistema operacional **Wear OS/One UI Watch**;
- Protocolos sem fio para sincronização e pagamentos;
- Estratégias de economia de energia;
- Sensores ópticos e térmicos de alta precisão para medições biométricas.

## **4. Proposta de reprodução com ESP32**

Como parte experimental do trabalho, o grupo propõe a reprodução simplificada das funcionalidades de monitoramento ambiental do **Galaxy Watch 6** utilizando um **microcontrolador ESP32-WROOM-32**, um **sensor DHT11** (para temperatura e umidade) e um **sensor de toque KY-31** para alternar o conteúdo exibido na tela.
Além da exibição local, os dados também são enviados por **MQTT** para dois brokers distintos, incluindo integração com o **ThingsBoard**.

### **4.1. Sistema de Temperatura com ESP32 e Sensor DHT11**

#### **Descrição Geral**

O sistema foi desenvolvido para realizar a leitura de **temperatura e umidade** usando o sensor **DHT11**, exibir essas informações em uma **tela OLED 0.98" (I2C)** e publicar os dados via **MQTT** em dois brokers distintos.  
Inclui também um **sensor de toque KY-31** para simular a interação do usuário: cada toque alterna uma variável _flag_ que determina se o display mostrará **temperatura** ou **umidade**.

A atualização do display é feita de forma **reativa** por uma função _callback_ acionada sempre que o ESP32 recebe mensagens no tópico `sensores/temperatura` do broker MQTT interno. Assim, a interface reage a eventos em vez de ficar fazendo leituras contínuas sem necessidade.

### Componentes Utilizados

|          Componente          | Descrição                                                                                                          |
| :--------------------------: | ------------------------------------------------------------------------------------------------------------------ |
|      **ESP32-WROOM-32**      | Microcontrolador com Wi-Fi integrado, responsável pela leitura dos sensores, lógica do sistema e comunicação MQTT. |
|  **Modulo do Sensor DHT11**  | Sensor digital de temperatura e umidade; simples de integrar e dispensa conversão ADC e calibração complexa.       |
|  **Sensor de Toque KY-31**   | Simula o toque do relógio; altera uma variável _flag_ para alternar entre exibir temperatura ou umidade.           |
| **Display OLED 0.98" (I2C)** | Tela compacta para exibir dinamicamente a leitura selecionada (temperatura ou umidade).                            |
|  **Protoboards e jumpers**   | Para montagem e conexões durante a fase experimental.                                                              |

![Montagem do Circuito](img/circuito.png)
**Figura 14 –** Montagem do circuito na protoboard (representação prática).

### Observações sobre a integração MQTT

- **Brokers utilizados**:
  - `mqtt://test.mosquitto.org` — broker público usado como broker interno para lógica e callbacks locais.
  - `mqtt://tb.fse.lappis.rocks` — broker do laboratório (ThingsBoard) para postagem e visualização em dashboards.
- O ESP32 publica leituras periódicas e também reage a mensagens recebidas no tópico `sensores/temperatura` por meio da _callback_ que atualiza o OLED.
- Os dados enviados ao ThingsBoard incluem, no mínimo: `temperatura`, `umidade`, `timestamp` e `status` (ex.: conexão, flag atual).

### Fluxo básico de operação

1. O **DHT11** fornece leitura digital de temperatura e umidade.
2. O **ESP32** publica as leituras via MQTT para os dois brokers (interno e ThingsBoard).
3. Quando uma mensagem chega ao tópico `sensores/temperatura` no broker interno, a **callback** do ESP32 atualiza o display automaticamente.
4. O **Display OLED** mostra a leitura atual (temperatura ou umidade) conforme o estado da _flag_.
5. O broker do ThingsBoard exibe as leituras em tempo real através de dashboards configurados em https://tb.fse.lappis.rocks/dashboards/d283ee20-cbeb-11f0-a863-ebaa4eafc61f.
6. O **KY-31** alterna a variável _flag_ (0 = temperatura / 1 = umidade), controlando o que será mostrado no OLED.

### **4.2. Funcionamento do Sistema**

O funcionamento do sistema foi projetado para ser simples, responsivo e próximo do comportamento de um dispositivo vestível real. A comunicação entre os módulos ocorre de forma dinâmica por meio de leituras periódicas do sensor DHT11, interações por toque e callbacks MQTT.

O fluxo geral pode ser descrito da seguinte forma:

1. **Leitura dos sensores**  
   O ESP32 realiza leituras periódicas de **temperatura** e **umidade** por meio do DHT11.  
   Essas leituras são validadas (checagem de erro, timeouts e re-tentativas) antes de serem usadas ou enviadas.

2. **Publicação dos dados em dois brokers MQTT**  
   As leituras são enviadas simultaneamente para:

   - `mqtt://test.mosquitto.org` — broker interno usado para testes e callbacks locais;
   - `mqtt://tb.fse.lappis.rocks` — broker do laboratório LAPPIS, integrado ao **ThingsBoard**, onde os dados ficam disponíveis em dashboards em tempo real.

3. **Atualização dinâmica via callback MQTT**  
   O ESP32 permanece inscrito no tópico `sensores/temperatura` do broker interno.  
   Sempre que uma nova mensagem chega, a **callback MQTT** é disparada, atualizando automaticamente a tela OLED.  
   Essa abordagem reduz processamento desnecessário e torna o sistema mais reativo.

4. **Interação por toque com o sensor KY-31**  
   O sensor KY-31 altera uma variável _flag_ (`0` = temperatura, `1` = umidade).  
   A cada toque detectado:

   - o valor da _flag_ muda,
   - o display atualiza para mostrar a métrica correspondente.

5. **Exibição no display OLED**  
   A tela apresenta dinamicamente **temperatura** ou **umidade**, dependendo do estado da _flag_.  
   O conteúdo mostrado reflete tanto:
   - novas leituras de sensores, quanto
   - mensagens recebidas via MQTT.

Esse fluxo combina monitoramento local, resposta a eventos e integração IoT, oferecendo uma reprodução simplificada, porém fiel, da ideia de sensores, interação e conectividade no Galaxy Watch 6.

### **4.3. Limitações e Desafios**

Apesar do sistema atender aos objetivos propostos, algumas limitações surgem em comparação com soluções embarcadas reais, como as presentes no Galaxy Watch 6:

- **Precisão limitada do DHT11**  
  O DHT11 possui baixa resolução e faixa de operação restrita, entregando leituras menos precisas que sensores profissionais e muito inferiores aos utilizados pela Samsung.

- **Baixa fidelidade do toque do KY-31**  
  O sensor KY-31 é apenas um botão capacitativo simples, longe da experiência real de toque contínuo, gestos e multipontos presentes em smartwatches modernos.

- **Uso de dois brokers MQTT**  
  Embora aumente a funcionalidade, a comunicação simultânea pode gerar:

  - reconexões frequentes,
  - inconsistências de entrega,
  - maior carga de processamento no ESP32.

- **Miniaturização inexistente**  
  A montagem em protoboard impossibilita replicar a ergonomia e compacidade de um relógio, limitando o experimento a uma reprodução funcional e não física.

- **Dependência de Wi-Fi**  
  A comunicação depende de rede Wi-Fi estável. Quedas afetam diretamente:

  - callbacks,
  - publicação dos dados,
  - atualização do display.

- **Consumo energético**  
  A publicação MQTT periódica, o Wi-Fi ativo e a atualização da tela aumentam o consumo significativamente.

Mesmo com essas limitações, o sistema cumpre o propósito educacional de explorar sensores, interação e IoT, oferecendo uma visão prática e acessível de como tecnologias semelhantes operam em dispositivos vestíveis reais.

### **4.4. Diagrama Conceitual do Sistema**

![Galaxy Watch 6 Diagram](img/GW6_diag2.png)
**Figura 15 –** Diagrama conceitual do sistema.

### **4.5. Demonstração do sistema em funcionamento**

Um vídeo demonstrativo do sistema em funcionamento pode ser acessado no link abaixo:

- [Vídeo de demonstração](./demonstracao_gw6.mp4)

## **5. Artigos acadêmicos relacionados**

Nesta seção, apresentamos artigos científicos que abordam as tecnologias empregadas no Samsung Galaxy Watch 6, como sensores biométricos, processamento embarcado de baixo consumo, conectividade sem fio e aplicações de monitoramento de saúde, bem como estudos sobre segurança e privacidade em dispositivos wearables.

### **5.1 Tecnologias-chave que viabilizam o produto**

#### **5.1.1 Wearable Sensors for Human Activity Monitoring: A Review**

- **Autor**: S. C. Mukhopadhyay
- **Publicado em**: _IEEE Sensors Journal_, v. 15, n. 3, mar. 2015
- **Link**: [DOI: 10.1109/JSEN.2014.2370945](https://doi.org/10.1109/JSEN.2014.2370945)
- **Tecnologia relacionada**: Sensores biométricos e monitoramento de saúde
- **Resumo:** Este artigo de revisão examina as principais tecnologias de sensores vestíveis para monitoramento fisiológico e de atividades humanas, incluindo sensores ópticos, elétricos e mecânicos. O estudo aborda modalidades como fotopletismografia (PPG), eletrocardiografia (ECG) e acelerometria, que são fundamentais em dispositivos como o Galaxy Watch 6. São discutidos desafios de precisão, consumo de energia e integração de múltiplos sensores em plataformas compactas.
- **Aplicação em sistemas embarcados:** O artigo oferece base conceitual sobre como integrar múltiplos sensores em sistemas embarcados de recursos limitados, otimizando desempenho e consumo de energia em dispositivos wearables.

#### **5.1.2 Ultra-Low Power Design of Wearable Cardiac Monitoring Systems**

- **Autores**: R. Braojos, H. Mamaghanian, A. Dias Junior, G. Ansaloni, D. Atienza, F. J. Rincón, S. Murali
- **Publicado em**: _Proceedings of the 51st ACM/EDAC/IEEE Design Automation Conference (DAC)_, 2014
- **Link**: [DOI: 10.1145/2593069.2596691](https://doi.org/10.1145/2593069.2596691)
- **Tecnologia relacionada**: Processamento de baixo consumo e otimização energética
- **Resumo:** O artigo apresenta metodologias de projeto para sistemas de monitoramento cardíaco vestíveis com consumo ultrabaixo. São exploradas técnicas como _Dynamic Voltage and Frequency Scaling_ (DVFS), _power gating_ e hierarquias de memória otimizadas, com o objetivo de reduzir significativamente o gasto energético. Essas abordagens são relevantes para processadores modernos, como o Exynos W930, que priorizam alta eficiência em dispositivos alimentados por bateria.
- **Aplicação em sistemas embarcados:** O estudo demonstra estratégias de gerenciamento energético aplicáveis a sistemas embarcados, possibilitando operação contínua de sensores e processamento local com baixo consumo.

#### **5.1.3 Photoplethysmography: Signal Processing and Synthesis**

- **Autores**: E. Mejía-Mejía, J. Allen, K. Budidha, C. El-Hajj, P. A. Kyriacou, P. H. Charlton
- **Publicado em**: _Photoplethysmography_, Elsevier, 2021, p. 69-146
- **Link**: [DOI: 10.1016/B978-0-12-823374-0.00015-3](https://doi.org/10.1016/B978-0-12-823374-0.00015-3)
- **Tecnologia relacionada**: Sensores ópticos de fotopletismografia (PPG)
- **Resumo:** O capítulo apresenta uma análise abrangente sobre o processamento e a síntese de sinais de PPG, abordando desde os princípios ópticos de funcionamento até desafios práticos como artefatos de movimento e variações de perfusão. Também são descritas técnicas avançadas de filtragem e modelagem de sinais fisiológicos. Esses conceitos sustentam o funcionamento de sensores ópticos modernos, como o BioActive Sensor 3-em-1 presente no Galaxy Watch 6.
- **Aplicação em sistemas embarcados:** O estudo demonstra como algoritmos de processamento de sinais PPG podem ser implementados em plataformas embarcadas com recursos limitados, garantindo medições cardiovasculares confiáveis em tempo real.

#### **5.1.4 Privacy and Security in Internet of Things and Wearable Devices**

- **Autores**: O. Arias, J. Wurm, K. Hoang, Y. Jin
- **Publicado em**: _IEEE Transactions on Multi-Scale Computing Systems_, v. 1, n. 2, abr.–jun. 2015
- **Link**: [DOI: 10.1109/TMSCS.2015.2498605](https://doi.org/10.1109/TMSCS.2015.2498605)
- **Tecnologia relacionada**: Segurança e privacidade em dispositivos IoT vestíveis
- **Resumo:** O artigo analisa vulnerabilidades em dispositivos IoT e wearables, como interceptação de dados e ataques de negação de serviço. Propõe um modelo de segurança multicamadas que combina criptografia, autenticação e controle de acesso, equilibrando desempenho e proteção. Tais práticas são adotadas em soluções como o Samsung Knox Vault, voltadas à proteção de dados pessoais.
- **Aplicação em sistemas embarcados:** A pesquisa apresenta diretrizes práticas para implementar protocolos de segurança em sistemas embarcados de baixa potência, assegurando confidencialidade e integridade dos dados transmitidos.

### **5.2 Aplicações ou estudos sobre o uso do produto**

#### **5.2.1 Accuracy of Consumer Wearable Heart Rate Measurement During an Ecologically Valid 24-Hour Period: Intraindividual Validation Study**

- **Autores**: B. W. Nelson, N. B. Allen
- **Publicado em**: 2019 - _JMIR Mhealth Uhealth_, Volume 7, Issue 3, e10828.
- **Link**: [DOI 10.2196/10828](https://doi.org/10.2196/10828)
- **Estudo sobre o uso do produto**: Validação clínica de monitoramento cardíaco.
- **Resumo:** Este estudo avalia a precisão de dispositivos wearables comerciais para medição de frequência cardíaca durante um período ecologicamente válido de 24 horas. A pesquisa compara medições de smartwatches com monitores de referência em 50 participantes durante atividades da vida diária. Os resultados mostram alta correlação (r=0.91) durante repouso, mas precisão reduzida durante atividade física intensa. O estudo fornece insights sobre limitações e potenciais de dispositivos como o Galaxy Watch 6.
- **Aplicação em sistemas embarcados**: A pesquisa demonstra como sistemas embarcados wearables podem alcançar precisão clínica em condições controladas, destacando desafios de implementação para medições contínuas em tempo real.

#### **5.2.2 A Survey of Privacy Concerns in Wearable Devices**

- **Autores**: P. Datta, A. S. Namin, M. Chatterjee.
- **Publicado em**: 2018 - IEEE International Conference on Big Data (Big Data), Seattle, WA, USA, 2018, pp. 4549-4553.
- **Link**: [DOI 10.1109/BigData.2018.8622110](https://doi.org/10.1109/BigData.2018.8622110)
- **Estudo sobre o uso do produto**: Privacidade em dispositivos vestíveis.
- **Resumo:** Este artigo apresenta uma pesquisa abrangente sobre preocupações de privacidade associadas ao uso de dispositivos vestíveis, incluindo smartwatches. A análise baseia-se em entrevistas com 200 usuários e destaca questões como coleta de dados sensíveis, compartilhamento com terceiros e vulnerabilidades de segurança. O estudo propõe diretrizes para mitigar riscos de privacidade, enfatizando a necessidade de transparência e controle do usuário sobre seus dados pessoais.
- **Aplicação em sistemas embarcados**: O artigo fornece insights valiosos para o desenvolvimento de sistemas embarcados seguros, destacando a importância de implementar mecanismos robustos de proteção de dados em dispositivos vestíveis.

#### **5.2.3 Wearable Technology and Physical Activity in Chronic Disease: Opportunities and Challenges**

- **Autores**: S. M. Phillips, L. Cadmus-Bertram, D. Rosenberg, M. P. Buman, B. M. Lynch.
- **Publicado em**: 2018 - American Journal of Preventive Medicine, Volume 54, Issue 1, January 2018, Pages 144-150
- **Link**: [DOI 10.1016/j.amepre.2017.08.015](https://doi.org/10.1016/j.amepre.2017.08.015)
- **Estudo sobre o uso do produto**: Impacto de wearables na atividade física e sono em pessoas com doenças crônicas.
- **Resumo:** Este artigo revisa o papel da tecnologia vestível no monitoramento e promoção da atividade física em indivíduos com doenças crônicas, como diabetes e doenças cardiovasculares. A pesquisa destaca evidências de que o uso de smartwatches e rastreadores de atividade pode melhorar a adesão a programas de exercícios e monitoramento do sono. O estudo também discute desafios, como engajamento do usuário e precisão dos dados coletados por dispositivos como o Galaxy Watch 6.
- **Aplicação em sistemas embarcados**: O artigo enfatiza a importância de sistemas embarcados confiáveis e precisos para apoiar intervenções de saúde, destacando o potencial dos wearables na gestão de doenças crônicas.

#### **5.2.4 Anomaly detection in IoHT using deep learning: Enhancing wearable medical device security**

- **Autores**: A. Arif, F. Shah, M. I. Khan, A. R. A. Khan, A. H. Tabasam, A. Latif.
- **Publicado em**: 2023 - _Migration Letters_, Volume 20, Special Issue 12, Pages 1992-2006.
- **Link**: [DOI 10.59670/ml.v21iS12.12024](https://www.researchgate.net/profile/Muhammad-Ismaeel-Khan/publication/394980576_Anomaly_Detection_In_Ioht_Using_Deep_Learning_Enhancing_Wearable_Medical_Device_Security/links/68aea1512c7d3e0029b3cf25/Anomaly-Detection-In-Ioht-Using-Deep-Learning-Enhancing-Wearable-Medical-Device-Security.pdf)
- **Estudo sobre o uso do produto**: Detecção de anomalias usando machine learning.
- **Resumo:** Este artigo desenvolve algoritmos de machine learning para detecção de anomalias em dados de saúde coletados por dispositivos wearables. A pesquisa implementa técnicas de deep learning para identificação de padrões anômalos em frequência cardíaca, atividade física e padrões de sono. Os algoritmos alcançaram 92% de precisão na detecção de eventos cardiovasculares anômalos e 87% para distúrbios do sono. O estudo demonstra o potencial de processamento inteligente em dispositivos como o Galaxy Watch 6.
- **Aplicação em sistemas embarcados**: O artigo mostra como algoritmos de IA podem ser otimizados para execução em sistemas embarcados com recursos limitados, incluindo técnicas de quantização e otimização de modelos para implementação em wearables.

### **5.3 Tecnologias emergentes e validação clínica**

#### **5.3.1 The Value of Smartwatches in the Health Care Sector for Monitoring, Nudging, and Predicting: Viewpoint on 25 Years of Research**

- **Autores**: C. Köhler, A. Bartschke, D. Fürstenau, T. Schaaf, E. Salgado-Baez
- **Publicado em**: _JMIR mHealth and uHealth_, v. 26, e58936, outubro 2024
- **Link**: [DOI: 10.2196/58936](https://doi.org/10.2196/58936)
- **Tecnologia relacionada**: Review abrangente de tecnologias de smartwatch em contextos clínicos
- **Resumo:** Este artigo apresenta uma revisão sistemática cobrindo 25 anos de pesquisa sobre smartwatches em contextos de saúde, analisando três dimensões principais: monitoramento contínuo, intervenção comportamental (nudging) e predição de eventos de saúde. O estudo examina a evolução tecnológica desde os primeiros dispositivos até os atuais smartwatches como o Galaxy Watch 6, destacando melhorias em precisão de sensores, algoritmos de IA e integração clínica.
- **Aplicação em sistemas embarcados:** A pesquisa demonstra como sistemas embarcados modernos podem integrar múltiplas modalidades de sensoriamento com processamento local de IA para aplicações clínicas, fornecendo diretrizes para implementação de algoritmos de saúde em plataformas de recursos limitados.

#### **5.3.2 Accuracy of Wearable Photoplethysmography Sensors for Continuous Heart Rate Monitoring in Telehealth Applications**

- **Autores**: H. Vinatzer, A. Rzepka, D. Hayn, A. Ziegl, K. Edegger, S. Prescher, G. Schreier.
- **Publicado em**: In dHealth 2022 (pp. 205-211). IOS Press.
- **Link**: [DOI: 10.3233/SHTI220370](https://doi.org/10.3233/SHTI220370)
- **Tecnologia relacionada**: Sensores de fotopletismografia (PPG) em wearables
- **Resumo:** Este estudo avalia a precisão de sensores PPG em smartwatches para monitoramento contínuo de frequência cardíaca em aplicações de telemedicina. Utilizando um conjunto de dados com 150 participantes, o artigo compara leituras de PPG com eletrocardiogramas (ECG) de referência, alcançando uma correlação média de 0.92 durante atividades diárias. A pesquisa destaca desafios como artefatos de movimento e variações fisiológicas, propondo soluções para melhorar a robustez dos algoritmos de processamento de sinal.
- **Aplicação em sistemas embarcados:** O artigo fornece insights sobre a implementação de algoritmos de filtragem e calibração de sinais PPG em sistemas embarcados, otimizando o desempenho em dispositivos com restrições de energia e processamento.

#### **5.3.3 Next-generation smart watches to estimate whole-body composition using bioimpedance analysis: accuracy and precision in a diverse, multiethnic sample**

- **Autores**: J.P. Bennett, Y.E. Liu, N.N. Kelly, B.K. Quon, M.C. Wong, C. McCarthy, S.B. Heymsfield, J.A. Shepherd
- **Publicado em**: _The American Journal of Clinical Nutrition_, v. 116, n. 5, p. 1418–1429, novembro 2022
- **Link**: [DOI: 10.1093/ajcn/nqac200](https://doi.org/10.1093/ajcn/nqac200)
- **Tecnologia relacionada**: Análise de impedância bioelétrica (BIA) em smartwatches
- **Resumo:** Este estudo valida especificamente a tecnologia de análise de impedância bioelétrica (BIA) em smartwatches com 109 participantes de diversas etnias, confirmando concordância de 97% com DXA (Dual-energy X-ray Absorptiometry) para medição de massa livre de gordura (FFM). A pesquisa é fundamental para documentar a precisão do Galaxy Watch 6 nesta função exclusiva de análise de composição corporal, sendo o primeiro smartwatch comercial a implementar BIA.
- **Aplicação em sistemas embarcados:** O estudo demonstra implementação prática de algoritmos de BIA em sistemas embarcados compactos, incluindo calibração para diferentes tipos corporais e otimização de corrente elétrica para segurança e precisão.

#### **5.3.4 Wearable Sensor Technology to Predict Core Body Temperature: A Systematic Review**

- **Autores**: C.M. Dolson, E.R. Harlow, D.M. Phelan, T.J. Gabbett, B. Gaal, C. McMellen, et al.
- **Publicado em**: _Sensors_, v. 22, n. 19, p. 7639, outubro 2022
- **Link**: [DOI: 10.3390/s22197639](https://doi.org/10.3390/s22197639)
- **Tecnologia relacionada**: Sensores de temperatura corporal em dispositivos wearables
- **Resumo:** Revisão sistemática de 20 estudos analisando 25 algoritmos distintos para predição de temperatura corporal central usando sensores wearables. O estudo mostra que 17 de 18 algoritmos atingiram padrões de validade clínica com erro médio absoluto menor que 0.5°C. Esta pesquisa fundamenta cientificamente o sensor de temperatura do Galaxy Watch 6 e sua aplicação em monitoramento contínuo de saúde.
- **Aplicação em sistemas embarcados:** A revisão fornece framework completo para implementação de algoritmos de predição térmica em sistemas embarcados, incluindo fusão de dados de múltiplos sensores (temperatura cutânea, acelerômetro, frequência cardíaca) para estimativa precisa da temperatura central.

#### **5.3.5 Sleep Staging Algorithm Based on Wearable Smartwatch for Sleep Monitoring**

- **Autores**: F.B. Silva, L.F. Uribe, F.X. Cepeda, V.F. Alquati, J.P. Guimarães, Y.G. Silva, O.L. Dos Santos, A.A. de Oliveira, G.H. de Aguiar, M.L. Andersen, S. Tufik.
- **Publicado em**: Sleep Medicine, 119, pp.535-548., 2024
- **Link**: [DOI: 10.1016/j.sleep.2024.05.033](https://doi.org/10.1016/j.sleep.2024.05.033)
- **Tecnologia relacionada**: Algoritmos de machine learning para análise de sono em smartwatches
- **Resumo:** Este estudo desenvolve e valida algoritmo de rede neural recorrente (RNN) para classificação automática de estágios de sono baseado em dados de smartwatches Samsung. O algoritmo foi validado em 1.522 gravações noturnas, alcançando 71.6% de balanced accuracy na classificação de 4 estágios (vigília, sono leve, sono profundo, REM). A pesquisa demonstra viabilidade de algoritmos de ML complexos em wearables comerciais.
- **Aplicação em sistemas embarcados:** O artigo mostra implementação prática de redes neurais otimizadas para execução local em smartwatches, incluindo técnicas de quantização de modelos e otimização de consumo energético para processamento contínuo durante o sono.

#### **5.3.6 Multi-sensor information fusion based on machine learning for real applications in human activity recognition: State-of-the-art and research challenges**

- **Autores**: S. Qiu, H. Zhao, N. Jiang, Z. Wang, L. Liu, Y. Tan, et al.
- **Publicado em**: _Sensors and Actuators A: Physical_, v. 341, junho 2022
- **Link**: [DOI: 10.1016/j.inffus.2021.11.006](https://doi.org/10.1016/j.inffus.2021.11.006)
- **Tecnologia relacionada**: Fusão de informações multi-sensores usando deep learning
- **Resumo:** O estudo apresenta métodos avançados de fusão de informações de sensores wearables usando deep learning e arquiteturas multi-modais, incluindo transformers adaptativos. A pesquisa explica tecnicamente como dispositivos como o Galaxy Watch 6 processam simultaneamente dados de múltiplos sensores para reconhecimento de atividades, detecção de anomalias de saúde e otimização de consumo energético.
- **Aplicação em sistemas embarcados:** O artigo demonstra implementação de arquiteturas de deep learning otimizadas para wearables, incluindo técnicas de compressão de modelos, processamento distribuído entre sensores e estratégias de sincronização temporal para múltiplos fluxos de dados.

#### **5.3.7 Clinical Validation of 5 Direct-to-Consumer Wearable Smart Devices to Detect Atrial Fibrillation**

- **Autores**: D. Mannhart, M. Lischer, S. Knecht, M. Kühne, B. Schaer, A.S. Müller-Burri
- **Publicado em**: _JACC: Clinical Electrophysiology_, v. 9, n. 2, p. 232-242, fevereiro 2023
- **Link**: [DOI: 10.1016/j.jacep.2022.09.011](https://doi.org/10.1016/j.jacep.2022.09.011)
- **Tecnologia relacionada**: Validação clínica de detecção de fibrilação atrial em wearables
- **Resumo:** Estudo prospectivo (BASEL Wearable Study) que avaliou 5 dispositivos wearables, incluindo Samsung Galaxy Watch 3, para detecção de fibrilação atrial em 508 participantes. Os resultados mostram sensibilidade de 93-97% e especificidade de 97-100% comparado com ECG de referência. O estudo valida clinicamente a capacidade de smartwatches Samsung para detecção de arritmias cardíacas.
- **Aplicação em sistemas embarcados:** A pesquisa demonstra implementação de algoritmos de detecção de arritmias em sistemas embarcados wearables, incluindo processamento de sinais PPG em tempo real e técnicas de redução de falsos positivos.

#### **5.3.8 Comparative Evaluation of Consumer Wearable Devices for Atrial Fibrillation Detection Using Electrocardiography and Photoplethysmography**

- **Autores**: F. Wouters, H. Gruwez, S. Evens, V. Thijs, T. Vanassche, H. Hermans
- **Publicado em**: _JMIR Cardio_, v. 9, janeiro 2025
- **Link**: [DOI: 10.2196/65139](https://doi.org/10.2196/65139)
- **Tecnologia relacionada**: Comparação de tecnologias ECG e PPG para detecção de fibrilação atrial
- **Resumo:** Estudo mais recente (2025) comparando 4 plataformas wearables (KardiaMobile 6L, Apple Watch, FibriCheck, Preventicus) para detecção de fibrilação atrial. Todos os dispositivos atingiram 100% de sensibilidade e 96.4-98.9% de especificidade. O estudo valida contemporaneamente a eficácia de tecnologias PPG avançadas como as implementadas no Galaxy Watch 6 para detecção de arritmias.
- **Aplicação em sistemas embarcados:** O artigo fornece insights sobre otimização de algoritmos de detecção cardíaca em plataformas embarcadas, comparando eficiência de diferentes abordagens tecnológicas (ECG vs PPG) em termos de precisão e consumo energético.

## **6. Produtos relacionados**

Nesta seção apresentamos uma análise comparativa detalhada dos principais smartwatches concorrentes do Samsung Galaxy Watch 6, abordando diferentes segmentos de mercado e ecossistemas. Cada produto oferece abordagens distintas para monitoramento de saúde, conectividade e integração com smartphones.

### **Apple Watch Series 9**

O Apple Watch Series 9 é o principal concorrente direto do Galaxy Watch 6 no segmento premium, oferecendo integração profunda com o ecossistema Apple e recursos avançados de saúde.

<div style="text-align: center;">
    <img src="https://cdsassets.apple.com/live/7WUAS350/images/tech-specs/apple-watch-series-9.png" style="width: 400px;" />
    <figcaption><p align="center"><strong>Figura 15:</strong> Apple Watch Series 9 <sup><a href="#ref:apple-watch-s9">11</a></sup>.</p></figcaption>
</div>

**Principais diferenciais:**

- Chip S9 SiP com Neural Engine de 4 núcleos para processamento local de IA
- Display Retina Always-On até 2000 nits de brilho
- Detecção de acidentes automática e SOS de emergência via satélite
- Controle por gestos Double Tap para interação sem toque
- Siri totalmente offline para privacidade

### **Garmin Venu 3**

O Garmin Venu 3 foca no segmento fitness premium, oferecendo autonomia superior e recursos especializados para atletas e entusiastas de atividades ao ar livre.

<div style="text-align: center;">
    <img src="https://garmin.vtexassets.com/arquivos/ids/159944-1200-auto?v=638358387175430000&width=1200&height=auto&aspect=true" style="width: 400px;" />
    <figcaption><p align="center"><strong>Figura 16:</strong> Garmin Venu 3 <sup><a href="#ref:garmin-venu3">12</a></sup>.</p></figcaption>
</div>

**Principais diferenciais:**

- Autonomia de até 14 dias no modo smartwatch
- GPS multi-band com precisão superior para atividades outdoor
- Mais de 30 aplicativos esportivos pré-instalados
- Análise avançada de recovery e carga de treino
- Resistência à água 5ATM com natação em águas abertas

### **Huawei Watch GT 4**

O Huawei Watch GT 4 oferece excelente custo-benefício com foco em autonomia extrema e design premium, executando o HarmonyOS otimizado.

<div style="text-align: center;">
    <img src="https://consumer.huawei.com/dam/content/dam/huawei-cbg-site/common/mkt/pdp/wearables/watch-gt4/watch-gt4/list/46mm-black.png" style="width: 400px;" />
    <figcaption><p align="center"><strong>Figura 17:</strong> Huawei Watch GT 4 <sup><a href="#ref:huawei-gt4">13</a></sup>.</p></figcaption>
</div>

**Principais diferenciais:**

- Até 14 dias de autonomia com uso típico
- Sistema operacional HarmonyOS 4.0 otimizado
- Design premium com moldura em aço inoxidável
- TruSleep monitoring científico com análise de fases do sono
- Preço competitivo no segmento premium

### **Fitbit Sense 2**

O Fitbit Sense 2 é focado especificamente em saúde e bem-estar, oferecendo recursos únicos como medição de estresse via EDA e temperatura corporal.

<div style="text-align: center;">
    <img src="https://lh3.googleusercontent.com/94XHEBzIv0WvwK1EYmMUyQloynu5JGlt1dsh2VctdMZaHflHSewnC9s-VfvEUnuodWuwv0xy51PqHjOTSXxv78Z7mQWDDvli_NI=s3000-w3000-e365-rw-v0-nu" style="width: 400px;" />
    <figcaption><p align="center"><strong>Figura 18:</strong> Fitbit Sense 2 <sup><a href="#ref:fitbit-sense2">14</a></sup>.</p></figcaption>
</div>

**Principais diferenciais:**

- Sensor EDA para medição de estresse fisiológico
- Temperatura corporal contínua durante o sono
- Fitbit Premium com insights personalizados de IA
- ECG on-demand para detecção de fibrilação atrial
- Compatibilidade universal (Android e iOS)

### **Amazfit GTR 4**

O Amazfit GTR 4 oferece excelente custo-benefício com recursos premium, autonomia superior e ampla compatibilidade de aplicativos.

<div style="text-align: center;">
    <img src="https://m.media-amazon.com/images/I/71nC2b-+UDL._AC_SL1500_.jpg" style="width: 400px;" />
    <figcaption><p align="center"><strong>Figura 19:</strong> Amazfit GTR 4 <sup><a href="#ref:amazfit-gtr4">15</a></sup>.</p></figcaption>
</div>

**Principais diferenciais:**

- Autonomia de até 14 dias no modo typical
- Suporte a mais de 150 modos esportivos
- Zepp OS com suporte a aplicativos de terceiros
- GPS dual-band para precisão superior
- Preço acessível para recursos premium

### **Tabela Comparativa Detalhada**

| **Especificação**         | **Galaxy Watch 6** | **Apple Watch S9** | **Garmin Venu 3**  | **Huawei GT 4** | **Fitbit Sense 2** | **Amazfit GTR 4** |
| ------------------------- | ------------------ | ------------------ | ------------------ | --------------- | ------------------ | ----------------- |
| **Processador**           | Exynos W930 5nm    | Apple S9 SiP       | Garmin proprietary | Kirin A1        | Fitbit proprietary | Zepp OS chip      |
| **Memória RAM**           | 2GB                | 1GB                | N/A                | N/A             | N/A                | N/A               |
| **Armazenamento**         | 16GB               | 64GB               | N/A                | 32GB            | N/A                | 4GB               |
| **Display**               | 1.3"/1.5" AMOLED   | 1.9" Retina LTPO   | 1.4" AMOLED        | 1.43" AMOLED    | 1.58" AMOLED       | 1.43" AMOLED      |
| **Resolução**             | 432x432            | 484x396            | 454x454            | 466x466         | 336x336            | 466x466           |
| **Brilho máximo**         | 2000 nits          | 2000 nits          | 1000 nits          | 1000 nits       | 1000 nits          | 1000 nits         |
| **Bateria (40mm/44mm)**   | 300/425 mAh        | 308 mAh            | 454 mAh            | 410 mAh         | 336 mAh            | 475 mAh           |
| **Autonomia típica**      | ~40h               | ~36h               | ~14 dias           | ~14 dias        | ~6 dias            | ~14 dias          |
| **Carregamento**          | Qi 5W              | Qi 7.5W            | Proprietary        | Wireless 5W     | Magnetic           | Magnetic 5W       |
| **Resistência à água**    | 5ATM + IP68        | WR50               | 5ATM               | 5ATM            | WR50               | 5ATM              |
| **GPS**                   | Multi-GNSS         | Dual-frequency     | Multi-band         | Dual-band       | Built-in           | Dual-band         |
| **Conectividade**         | BT 5.3, Wi-Fi, NFC | BT 5.3, Wi-Fi, LTE | BT, Wi-Fi          | BT, Wi-Fi       | BT, Wi-Fi          | BT, Wi-Fi         |
| **Sensores de saúde**     | BioActive 3-em-1   | Electrical/Optical | Pulse Ox, HR       | TruSense        | EDA, ECG, HR       | BioTracker 4.0    |
| **ECG**                   | ✅                 | ✅                 | ❌                 | ❌              | ✅                 | ❌                |
| **Temperatura corporal**  | ✅                 | ✅                 | ❌                 | ❌              | ✅                 | ❌                |
| **SpO₂**                  | ✅                 | ✅                 | ✅                 | ✅              | ✅                 | ✅                |
| **Análise de composição** | ✅ (BIA)           | ❌                 | ❌                 | ❌              | ❌                 | ❌                |
| **Sistema Operacional**   | Wear OS 4          | watchOS 10         | Garmin proprietary | HarmonyOS 4     | Fitbit OS          | Zepp OS 2.0       |
| **Compatibilidade**       | Android (melhor)   | iOS apenas         | Android/iOS        | Android/iOS     | Android/iOS        | Android/iOS       |
| **Aplicativos**           | Google Play Store  | App Store          | Connect IQ         | AppGallery      | Fitbit Store       | Zepp App Store    |
| **Assistente de voz**     | Google Assistant   | Siri               | ✗                  | Celia           | Amazon Alexa       | Amazon Alexa      |
| **Pagamentos**            | Samsung Pay, GPay  | Apple Pay          | Garmin Pay         | ✗               | Fitbit Pay         | ✗                 |
| **Preço Brasil (R$)**     | 1.899/2.199        | 4.299              | 2.499              | 1.799           | 2.299              | 1.399             |

<p style="text-align: center;"><em><strong>Tabela 1:</strong> Comparação detalhada de especificações técnicas dos principais smartwatches. Fonte: Elaborado pelo autor com base em especificações oficiais dos fabricantes (2024).</em>
<sup><a href="#ref:samsung-gw6shop">3</a></sup> 
<sup><a href="#ref:apple-watch-s9">11</a></sup> 
<sup><a href="#ref:garmin-venu3">12</a></sup> 
<sup><a href="#ref:huawei-gt4">13</a></sup> 
<sup><a href="#ref:fitbit-sense2">14</a></sup> 
<sup><a href="#ref:amazfit-gtr4">15</a></sup> </p>

### **Análise Comparativa por Segmento**

#### **Segmento Premium (R$ 2.000+)**

- **Líder técnico:** Apple Watch Series 9 (melhor integração, processamento)
- **Melhor Android:** Samsung Galaxy Watch 6 (recursos completos, BIA exclusivo)
- **Melhor fitness:** Garmin Venu 3 (autonomia, GPS precisão)

#### **Segmento Intermediário (R$ 1.500-2.000)**

- **Melhor custo-benefício:** Huawei Watch GT 4 (design premium, autonomia)
- **Melhor saúde:** Fitbit Sense 2 (EDA, temperatura, insights IA)

#### **Segmento Acessível (R$ 1.000-1.500)**

- **Melhor valor:** Amazfit GTR 4 (recursos premium, preço baixo)

### **Vantagens Competitivas do Galaxy Watch 6**

1. **Único com análise de composição corporal (BIA)** em smartwatch
2. **Melhor integração Android** após Apple Watch + iPhone
3. **Sensor 3-em-1 mais avançado** com 8 LEDs para precisão
4. **Wear OS com Samsung Health** - melhor de dois mundos
5. **Carregamento sem fio Qi universal**
6. **Design premium com certificações médicas**

---

## **7. Conclusão**

O desenvolvimento deste projeto permitiu compreender, na prática, como conceitos de sensoriamento, interação e comunicação IoT presentes em dispositivos vestíveis — como o Samsung Galaxy Watch 6 — podem ser reproduzidos de maneira simplificada utilizando um microcontrolador ESP32.

A substituição do sensor analógico KY-013 pelo **DHT11** trouxe maior simplicidade ao sistema, eliminando a necessidade de conversão ADC e calibração manual, enquanto a inclusão do **sensor de toque KY-31** possibilitou explorar formas básicas de interação, aproximando o experimento da experiência de toque de um smartwatch. Além disso, a implementação de uma **função callback MQTT** para atualização dinâmica da tela destacou a importância de arquiteturas orientadas a eventos em sistemas embarcados conectados.

Outro ponto relevante foi a adoção de **dois brokers MQTT**, permitindo tanto a comunicação interna para testes quanto a integração com o **ThingsBoard**, onde os dados são visualizados em tempo real. Essa integração reforça a importância de plataformas IoT na análise e monitoramento contínuos de informações coletadas por sensores.

Apesar das limitações naturais dos componentes utilizados — como a precisão reduzida do DHT11 e a simplicidade do KY-31 — o protótipo cumpriu seu papel de demonstrar os princípios fundamentais de coleta de dados ambientais, interação física e comunicação em nuvem. O resultado final oferece uma visão clara e acessível de como dispositivos vestíveis realizam essas tarefas de maneira muito mais avançada e miniaturizada.

Assim, o projeto se mostra relevante tanto do ponto de vista acadêmico quanto prático, servindo como base para estudos mais aprofundados em áreas como sistemas embarcados, design de dispositivos vestíveis, comunicação IoT e engenharia de interação.

## **8. Referências Bibliográficas**

> <a id="ref:samsung-launch" name="ref:samsung-launch">1 Samsung. O que tem de novo no Galaxy Watch 6. 2023. Disponível em: https://www.samsung.com/br/support/mobile-devices/o-que-tem-de-novo-no-galaxy-watch-6/. Acesso em: 8 de nov. de 2025.

> <a id="ref:samsung-specs" name="ref:samsung-specs">2 Samsung. Galaxy Watch6 - Especificações técnicas. 2023. Disponível em: https://www.samsung.com/br/business/watches/galaxy-watch/galaxy-watch6-bluetooth-44mm-sm-r940nzspzto/. Acesso em: 8 de nov. de 2025.

> <a id="ref:samsung-gw6shop" name="ref:samsung-gw6shop">3 Samsung. Galaxy Watch6. 2023. Disponível em: https://www.kabum.com.br/produto/480325. Acesso em: 9 de nov. de 2025.

> <a id="ref:samsung-teardown" name="ref:samsung-teardown">4 iFixit. Samsung Galaxy Watch6 Teardown. 2023. Disponível em: https://www.ifixit.com/Teardown/Samsung+Galaxy+Watch+Teardown/117519 Acesso em: 8 de nov. de 2025.

> <a id="ref:exynos-w930" name="ref:exynos-w930">5 Samsung Semiconductor. Exynos W930 Processor for Wearables. 2023. Disponível em: https://semiconductor.samsung.com/processor/wearable-processor/exynos-w930/. Acesso em: 8 de nov. de 2025.

> <a id="ref:samsung-memory" name="ref:samsung-memory">6 Samsung Semiconductor. LPDDR4X Memory Solutions. 2023. Disponível em: https://semiconductor.samsung.com/dram/lpddr/lpddr4x/. Acesso em: 8 de nov. de 2025.

> <a id="ref:bioactive-sensor" name="ref:bioactive-sensor">7 Samsung. Unlocking New Possibilities for Preventative Wellness With New Galaxy Watch and BioActive Sensor. 2024. Disponível em: https://news.samsung.com/global/unlocking-new-possibilities-for-preventative-wellness-with-new-galaxy-watch-and-bioactive-sensor. Acesso em: 8 de nov. de 2025.

> <a id="ref:samsung-battery-tech" name="ref:samsung-battery-tech">8 iFixit. Samsung Galaxy Watch Battery Replacement. 2023. Disponível em: https://www.ifixit.com/Guide/Samsung+Galaxy+Watch+Battery+Replacement/125276. Acesso em: 8 de nov. de 2025.

> <a id="ref:galaxy-wearable" name="ref:galaxy-wearable">9 Samsung. Galaxy Wearable App - Google Play Store. Disponível em: https://play.google.com/store/apps/details?id=com.samsung.android.app.watchmanager. Acesso em: 8 de nov. de 2025.

> 10 Wikipedia contributors. "Samsung Galaxy Watch 6." Wikipedia, The Free Encyclopedia. Wikipedia, The Free Encyclopedia, 4 Oct. 2025. Disponível em: https://en.wikipedia.org/wiki/Samsung_Galaxy_Watch_6. Acesso em: 9 de nov. de 2025.

> <a id="ref:apple-watch-s9" name="ref:apple-watch-s9">11 Apple. Apple Watch Series 9. 2023. Disponível em: https://support.apple.com/pt-br/111833. Acesso em: 8 de nov. de 2025.

> <a id="ref:garmin-venu3" name="ref:garmin-venu3">12 Garmin. Venu 3 Series GPS Smartwatch. 2023. Disponível em: https://www.garminstore.com.br/relogio-smartwatch-garmin-venu3/p?skuId=56880&srsltid=AfmBOopqpuxvdOLNfyGmS2-jR7Muyx-yV6ROsxmUWeoVnaGO6HQM3t0s. Acesso em: 8 de nov. de 2025.

> <a id="ref:huawei-gt4" name="ref:huawei-gt4">13 Huawei. HUAWEI WATCH GT 4. 2023. Disponível em: https://consumer.huawei.com/pt/wearables/watch-gt4/specs/. Acesso em: 8 de nov. de 2025.

> <a id="ref:fitbit-sense2" name="ref:fitbit-sense2">14 Fitbit. Fitbit Sense 2 Health & Fitness Smartwatch. 2023. Disponível em: https://store.google.com/us/product/fitbit_sense_2?hl=en-US. Acesso em: 8 de nov. de 2025.

> <a id="ref:amazfit-gtr4" name="ref:amazfit-gtr4">15 Amazfit. Amazfit GTR 4 Smart Watch. 2023. Disponível em: https://www.amazon.com.br/Rel%C3%B3gio-Inteligente-Smartwatch-Amazfit-Brown/dp/B0DGXGL4K1?th=1. Acesso em: 8 de nov. de 2025.

**Artigos Acadêmicos:**

> 16 MUKHOPADHYAY, S. C. Wearable sensors for human activity monitoring: a review. IEEE Sensors Journal, v. 15, n. 3, p. 1321-1330, Mar. 2015. DOI: 10.1109/JSEN.2014.2370945.

> 17 BRAOJOS LOPEZ, R.; MAMAGHANIAN, H.; DIAS JUNIOR, A.; ANSALONI, G.; ATIENZA, D.; RINCÓN, F. J.; MURALI, S. Ultra-low power design of wearable cardiac monitoring systems. In: Proceedings of the 51st ACM/EDAC/IEEE Design Automation Conference (DAC), San Francisco, CA, USA, June 2014. p. 17:1-17:6. DOI: 10.1145/2593069.2596691.

> 18 MEJÍA-MEJÍA, E.; ALLEN, J.; BUDIDHA, K.; EL-HAJJ, C.; KYRIACOU, P. A.; CHARLTON, P. H. Photoplethysmography: signal processing and synthesis. In: KYRIACOU, P. A.; ALLEN, J. (Eds.). Photoplethysmography. Elsevier, 2021. p. 69-146. DOI: 10.1016/B978-0-12-823374-0.00015-3.

> 19 ARIAS, O.; WURM, J.; HOANG, K.; JIN, Y. Privacy and security in Internet of Things and wearable devices. IEEE Transactions on Multi-Scale Computing Systems, v. 1, n. 2, Apr.–Jun. 2015. DOI: 10.1109/TMSCS.2015.2498605.

> 20 J. Nelson BW, Allen NB. Accuracy of Consumer Wearable Heart Rate Measurement During an Ecologically Valid 24-Hour Period: Intraindividual Validation Study. JMIR Mhealth Uhealth. 2019 Mar 11;7(3):e10828. doi: 10.2196/10828. PMID: 30855232; PMCID: PMC6431828.

> 21 P. Datta, A. S. Namin and M. Chatterjee, "A Survey of Privacy Concerns in Wearable Devices," 2018 IEEE International Conference on Big Data (Big Data), Seattle, WA, USA, 2018, pp. 4549-4553, doi: 10.1109/BigData.2018.8622110.

> 22 S. M. Phillips, L. Cadmus-Bertram, D. Rosenberg, M. P. Buman, B. M. Lynch. Wearable Technology and Physical Activity in Chronic Disease: Opportunities and Challenges. 2018 - American Journal of Preventive Medicine, Volume 54, Issue 1, January 2018, Pages 144-150

> 23 Arif, A., Shah, F., Khan, M.I., Khan, A.R.A., Tabasam, A.H. and Latif, A., 2023. Anomaly detection in IoHT using deep learning: Enhancing wearable medical device security. Migration Letters, 20(S12), pp.1992-2006.

> 24 KÖHLER, C.; BARTSCHKE, A.; FÜRSTENAU, D.; SCHAAF, T.; SALGADO-BAEZ, E. The Value of Smartwatches in the Health Care Sector for Monitoring, Nudging, and Predicting: Viewpoint on 25 Years of Research. JMIR mHealth and uHealth, v. 26, e58936, October 2024. DOI: 10.2196/58936.

> 25 H. Vinatzer, A. Rzepka, D. Hayn, A. Ziegl, K. Edegger, S. Prescher, G. Schreier. Accuracy of Wearable Photoplethysmography Sensors for Continuous Heart Rate Monitoring in Telehealth Applications. In dHealth 2022 (pp. 205-211). IOS Press. DOI: 10.3233/SHTI220370.

> 26 BENNETT, J.P.; LIU, Y.E.; KELLY, N.N.; QUON, B.K.; WONG, M.C.; MCCARTHY, C.; HEYMSFIELD, S.B.; SHEPHERD, J.A. Next-generation smart watches to estimate whole-body composition using bioimpedance analysis: accuracy and precision in a diverse, multiethnic sample. The American Journal of Clinical Nutrition, v. 116, n. 5, p. 1418–1429, November 2022. DOI: 10.1093/ajcn/nqac200.

> 27 DOLSON, C.M.; HARLOW, E.R.; PHELAN, D.M.; GABBETT, T.J.; GAAL, B.; MCMELLEN, C.; et al. Wearable Sensor Technology to Predict Core Body Temperature: A Systematic Review. Sensors, v. 22, n. 19, p. 7639, October 2022. DOI: 10.3390/s22197639.

> 28 F.B. Silva, L.F. Uribe, F.X. Cepeda, V.F. Alquati, J.P. Guimarães, Y.G. Silva, O.L. Dos Santos, A.A. de Oliveira, G.H. de Aguiar, M.L. Andersen, S. Tufik. Sleep Staging Algorithm Based on Wearable Smartwatch for Sleep Monitoring. Sleep Medicine, 119, pp.535-548., 2024. DOI: 10.1016/j.sleep.2024.05.033.

> 29 QIU, S.; ZHAO, H.; JIANG, N.; WANG, Z.; LIU, L.; TAN, Y.; et al. Multi-sensor information fusion based on machine learning for wearable devices. Sensors and Actuators A: Physical, v. 341, June 2022. DOI: 10.1016/j.inffus.2021.11.006.

> 30 MANNHART, D.; LISCHER, M.; KNECHT, S.; KÜHNE, M.; SCHAER, B.; MÜLLER-BURRI, A.S. Clinical Validation of 5 Direct-to-Consumer Wearable Smart Devices to Detect Atrial Fibrillation. JACC: Clinical Electrophysiology, v. 9, n. 2, p. 232-242, February 2023. DOI: 10.1016/j.jacep.2022.09.011.

> 31 WOUTERS, F.; GRUWEZ, H.; EVENS, S.; THIJS, V.; VANASSCHE, T.; HERMANS, H. Comparative Evaluation of Consumer Wearable Devices for Atrial Fibrillation Detection Using Electrocardiography and Photoplethysmography. JMIR Cardio, v. 9, January 2025. DOI: 10.2196/65139.
