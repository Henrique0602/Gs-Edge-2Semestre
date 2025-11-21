# ⚡ Sistema Inteligente de Monitoramento de Energia com IoT

Sistema de monitoramento em tempo real do consumo energético utilizando ESP32, MQTT e Node-RED.

---

## 👥 Integrantes

- **Henrique Brigo** - RM: 15133
- **Piettra Satollo** - RM: 562538
- **Raul Laguna** - RM: 562684


---

## 📋 Sobre o Projeto

### O Problema

A falta de visibilidade em tempo real do consumo energético é um problema comum. Na maioria das residências e estabelecimentos, só descobrimos quanto consumimos quando a conta de luz chega. Além disso, não existe um sistema de alerta imediato quando o consumo está acima do normal, o que pode indicar desperdício ou aparelhos mal funcionando.

### A Solução

Este projeto implementa um sistema IoT que:
- Monitora o consumo de energia em tempo real
- Envia dados para a nuvem via protocolo MQTT
- Exibe informações em dashboard web
- Aciona alertas automáticos (LED e buzzer) quando o consumo é elevado
- Permite ativação de modo econômico via botão físico

---

## 🏗️ Arquitetura do Sistema
```
[ESP32 + Sensores] → [WiFi] → [Broker MQTT] → [Node-RED] → [Dashboard Web]
```

**Fluxo de dados:**
1. ESP32 lê o sensor de consumo (potenciômetro)
2. Dados são enviados via MQTT para o broker HiveMQ
3. Node-RED processa e exibe no dashboard
4. Sistema aciona alertas quando consumo > 3000

---

## 🛠️ Tecnologias Utilizadas

### Hardware
- ESP32 DevKit V1
- Potenciômetro 10kΩ (simula sensor de consumo)
- LED Vermelho (alerta visual)
- Buzzer Passivo (alerta sonoro)
- Push Button (controle modo econômico)
- Resistor 220Ω

### Software
- Arduino IDE (C/C++)
- Node-RED (processamento e dashboard)
- Protocolo MQTT (comunicação)

### Bibliotecas
```cpp
#include <WiFi.h>
#include <PubSubClient.h>
```

---

## 📡 Explicação Técnica - MQTT

### O que é MQTT?

MQTT (Message Queuing Telemetry Transport) é um protocolo de mensageria leve, ideal para IoT devido ao baixo consumo de banda e energia. Funciona no modelo **Publish/Subscribe**.

### Configuração no Projeto

**Broker utilizado:** HiveMQ (público e gratuito)
```cpp
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* mqtt_topic = "henrique/energia";
```

### Tópico MQTT
```
henrique/energia
```

O ESP32 **publica** (publish) dados neste tópico, e o Node-RED **assina** (subscribe) para receber as mensagens.

### Formato da Mensagem (JSON)
```json
{
  "consumo": 2048,
  "modoEco": 0,
  "alerta": 1
}
```

**Campos:**
- `consumo`: Valor de 0 a 4095 (leitura analógica do sensor)
- `modoEco`: 0 (desativado) ou 1 (ativado)
- `alerta`: 0 (normal) ou 1 (consumo alto)

### Publicação no ESP32
```cpp
String payload = "{";
payload += "\"consumo\":" + String(consumo) + ",";
payload += "\"modoEco\":" + String(modoEco ? 1 : 0) + ",";
payload += "\"alerta\":" + String(alertaAtivo ? 1 : 0);
payload += "}";

client.publish(mqtt_topic, payload.c_str());
```

### Assinatura no Node-RED

No Node-RED, o nó `mqtt in` se inscreve no tópico `henrique/energia` com:
- **QoS**: 0 (sem garantia de entrega)
- **Output**: auto-detect (JSON)

### QoS (Quality of Service)

Utilizamos **QoS 0** porque:
- Menor latência
- Adequado para telemetria em tempo real
- Perda ocasional de pacotes não é crítica (próxima leitura em 1s)

---

## 🔌 Componentes e Conexões

### Pinout
```cpp
const int potPin = 34;      // Potenciômetro (sensor)
const int ledPin = 2;       // LED de alerta
const int buzzerPin = 27;   // Buzzer
const int btnPin = 14;      // Botão modo econômico
```

### Diagrama de Conexões
```
ESP32          Componente
━━━━━━━━━━━━━━━━━━━━━━━━━━
GPIO 34  ────→ Potenciômetro (SIG)
GPIO 2   ────→ LED + Resistor 220Ω → GND
GPIO 27  ────→ Buzzer (+)
GPIO 14  ────→ Botão
3V3      ────→ Potenciômetro (VCC)
GND      ────→ GND comum
```

---

## ✨ Funcionalidades

1. **Monitoramento em Tempo Real**
   - Leitura do sensor a cada 1 segundo
   - Envio automático via MQTT

2. **Sistema de Alertas**
   - LED acende quando consumo > 3000
   - Buzzer emite som de alerta
   - Indicação visual no dashboard

3. **Modo Econômico**
   - Ativado via botão físico
   - Desativa alertas sonoros/visuais
   - Indicado no dashboard

4. **Dashboard Web**
   - Gauge (medidor visual)
   - Gráfico de histórico
   - Status do sistema

---

## 🚀 Como Replicar

### Pré-requisitos

- Arduino IDE (https://www.arduino.cc/en/software)
- Node-RED (https://nodered.org/)
- Biblioteca: `PubSubClient` by Nick O'Leary

### Passo 1: Hardware no Wokwi

1. Acesse a simulação: [Link da Simulação Wokwi]([#-links-importantes](https://wokwi.com/projects/448193417240953857))
2. Clique em "Play" para iniciar

### Passo 2: Código ESP32

1. Abra o Arduino IDE
2. Instale a biblioteca `PubSubClient`:
   - Sketch → Include Library → Manage Libraries
   - Procure "PubSubClient" e instale

3. Copie o código do arquivo `sketch.ino` deste repositório

4. Configure WiFi (se necessário):
```cpp
const char* ssid = "Wokwi-GUEST";
const char* password = "";
```

5. Faça upload para o ESP32

### Passo 3: Node-RED

1. Instale Node-RED:
```bash
npm install -g node-red
```

2. Instale o dashboard:
```bash
npm install node-red-dashboard
```

3. Inicie o Node-RED:
```bash
node-red
```

4. Acesse: http://localhost:1880

5. Importe o fluxo do arquivo `flows.json` deste repositório:
   - Menu ☰ → Import → Selecione o arquivo

6. Clique em **Deploy**

7. Acesse o dashboard: http://localhost:1880/ui

### Passo 4: Testar

1. Inicie a simulação no Wokwi
2. O ESP32 conectará ao WiFi e MQTT
3. No dashboard Node-RED, você verá os dados em tempo real
4. Gire o potenciômetro para variar o consumo
5. Quando ultrapassar 3000, LED e buzzer acionam
6. Pressione o botão para ativar modo econômico

---

## 📊 Estrutura de Dados

### Mensagem MQTT (Payload)
```json
{
  "consumo": 2048,
  "modoEco": 0,
  "alerta": 0
}
```

### Lógica de Alertas
```cpp
bool alertaAtivo = (consumo > 3000) && !modoEco;

if (alertaAtivo) {
  digitalWrite(ledPin, HIGH);
  digitalWrite(buzzerPin, HIGH);
} else {
  digitalWrite(ledPin, LOW);
  digitalWrite(buzzerPin, LOW);
}
```

---

## 📁 Estrutura do Repositório
```
.
├── README.md
├── sketch.ino              # Código ESP32 (Arduino)
├── diagram.json            # Diagrama Wokwi
├── flows.json              # Fluxo Node-RED
└── images/
    ├── circuito.png
    ├── dashboard.png
    └── arquitetura.png
```

---

## 🎯 Resultados Obtidos

- ✅ Monitoramento em tempo real funcional
- ✅ Latência média de 1 segundo
- ✅ Alertas automáticos operando corretamente
- ✅ Dashboard responsivo e intuitivo
- ✅ Comunicação MQTT estável

---

## 🔮 Melhorias Futuras

- Adicionar sensores de corrente reais (SCT-013)
- Banco de dados para histórico de longo prazo
- Notificações via Telegram/Email
- Machine Learning para prever padrões de consumo
- Aplicativo mobile
- Múltiplos sensores (monitoramento por cômodo)

---

## 📹 Links Importantes

### 🔗 Simulação Wokwi
[https://wokwi.com/projects/seu-projeto-id]([https://wokwi.com/projects/seu-projeto-id](https://wokwi.com/projects/448193417240953857))

### 🎥 Vídeo Explicativo
[https://www.youtube.com/watch?v=seu-video]([https://www.youtube.com/watch?v=seu-video](https://youtu.be/0kzfvn3xSDY))

### 📦 Repositório GitHub
[https://github.com/seu-usuario/seu-repositorio](https://github.com/seu-usuario/seu-repositorio)



