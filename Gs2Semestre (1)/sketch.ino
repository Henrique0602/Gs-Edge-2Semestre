#include <WiFi.h>
#include <PubSubClient.h>

// WiFi e MQTT
const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";
const char* mqtt_topic = "henrique/energia";

WiFiClient espClient;
PubSubClient client(espClient);

// Pinos
const int potPin = 34;
const int ledPin = 2;
const int buzzerPin = 27;
const int btnPin = 14;

bool modoEco = false;
bool btnAnterior = HIGH;

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println("\n\n=================================");
  Serial.println("  SISTEMA DE ENERGIA - INICIANDO");
  Serial.println("=================================\n");

  // Configura pinos
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(btnPin, INPUT_PULLUP);
  pinMode(potPin, INPUT);
  
  digitalWrite(ledPin, LOW);
  digitalWrite(buzzerPin, LOW);
  
  Serial.println("[OK] Pinos configurados");

  // WiFi
  Serial.print("[...] Conectando WiFi");
  WiFi.begin(ssid, password);
  
  int count = 0;
  while (WiFi.status() != WL_CONNECTED && count < 15) {
    delay(500);
    Serial.print(".");
    count++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println(" OK!");
    Serial.print("      IP: ");
    Serial.println(WiFi.localIP());
    
    client.setServer(mqtt_server, 1883);
    Serial.println("[OK] MQTT configurado");
  } else {
    Serial.println(" FALHOU");
    Serial.println("[AVISO] Continuando sem WiFi/MQTT");
  }

  Serial.println("\n=================================");
  Serial.println("  SISTEMA PRONTO!");
  Serial.println("=================================\n");
  Serial.println("Gire o potenciômetro para testar...\n");
}

void loop() {
  // Mantém MQTT conectado
  if (WiFi.status() == WL_CONNECTED) {
    if (!client.connected()) {
      String id = "ESP32_" + String(random(10000));
      if (client.connect(id.c_str())) {
        Serial.println("[OK] MQTT conectado");
      }
    }
    client.loop();
  }

  // Leitura do consumo
  int consumo = analogRead(potPin);

  // Botão modo ECO
  bool btnAtual = digitalRead(btnPin);
  if (btnAtual == LOW && btnAnterior == HIGH) {
    modoEco = !modoEco;
    Serial.println("\n╔════════════════════════════════╗");
    Serial.print("║  MODO ECO: ");
    Serial.print(modoEco ? "ATIVADO  ✓" : "DESATIVADO ✗");
    Serial.println("        ║");
    Serial.println("╚════════════════════════════════╝\n");
    delay(300);
  }
  btnAnterior = btnAtual;

  // Lógica de alerta
  bool alertaAtivo = (consumo > 3000) && !modoEco;
  
  if (alertaAtivo) {
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }

  // Define status
  String status;
  String emoji;
  
  if (alertaAtivo) {
    status = "ALERTA ALTO";
    emoji = "⚠️ ";
  } else if (modoEco) {
    status = "ECO ATIVO";
    emoji = "🌱";
  } else if (consumo < 1200) {
    status = "NORMAL";
    emoji = "✓";
  } else if (consumo < 3000) {
    status = "MÉDIO";
    emoji = "→";
  } else {
    status = "OK";
    emoji = "✓";
  }

  // Exibe no Serial
  Serial.print(emoji);
  Serial.print(" Consumo: ");
  Serial.print(consumo);
  Serial.print("  | Eco: ");
  Serial.print(modoEco ? "SIM" : "NÃO");
  Serial.print("  | Status: ");
  Serial.print(status);

  // Envia MQTT
  if (client.connected()) {
    String payload = "{";
    payload += "\"consumo\":" + String(consumo) + ",";
    payload += "\"modoEco\":" + String(modoEco ? 1 : 0) + ",";
    payload += "\"alerta\":" + String(alertaAtivo ? 1 : 0);
    payload += "}";
    
    if (client.publish(mqtt_topic, payload.c_str())) {
      Serial.print("  | MQTT: ✓");
    } else {
      Serial.print("  | MQTT: ✗");
    }
  }
  
  Serial.println();
  
  delay(1000);
}