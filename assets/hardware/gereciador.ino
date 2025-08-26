#include <WiFi.h>
#include <IOXhop_FirebaseESP32.h>
#include <ArduinoJson.h>

// Configurações WiFi e Firebase
#define WIFI_SSID "Edge"
#define WIFI_PASSWORD "1234567890"
#define FIREBASE_HOST "https://gerenciador-de-baia-default-rtdb.firebaseio.com/"
#define FIREBASE_AUTH "NoF5haWHAMFmQn6UHBrhdPtunRpCgncDcKeTx42Z"

// Pinos
#define BUTTON_PIN 4
#define PIR_PIN 21
#define LED_GREEN 2
#define LED_RED 5

// Tempo sem movimento para liberar mesa (ms)
#define TEMPO_SEM_MOVIMENTO 10000

// Variáveis
String statusMesa;
unsigned long ultimaDeteccao = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) { delay(300); }
  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
}

void loop() {
  // ----- BOTÃO -----
  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(200); // debounce
    statusMesa = Firebase.getString("/mesas/mesa_1/status");
    Serial.print("Status atual (botão): ");
    Serial.println(statusMesa);

    if (statusMesa == "livre") {
      statusMesa = "ocupado";
      Firebase.setString("/mesas/mesa_1/status", "ocupado");
      digitalWrite(LED_GREEN, LOW);
      digitalWrite(LED_RED, HIGH);
      Serial.println("Mudou para: ocupado");
    } else {
      statusMesa = "livre";
      Firebase.setString("/mesas/mesa_1/status", "livre");
      digitalWrite(LED_GREEN, HIGH);
      digitalWrite(LED_RED, LOW);
      Serial.println("Mudou para: livre");
    }

    while (digitalRead(BUTTON_PIN) == LOW); // espera soltar
    ultimaDeteccao = millis(); // reseta timer
  }

  // ----- PIR -----
  int pirState = digitalRead(PIR_PIN);

  // Apenas libera mesa se não detectar movimento
  if (pirState == HIGH) { // detectou movimento
    ultimaDeteccao = millis(); // reseta timer
    Serial.println("resetado (PIR)");

  } else { // não detectou movimento
    if (millis() - ultimaDeteccao > TEMPO_SEM_MOVIMENTO) {
      if (statusMesa != "livre") {
        statusMesa = "livre";
        Firebase.setString("/mesas/mesa_1/status", "livre");
        digitalWrite(LED_GREEN, HIGH);
        digitalWrite(LED_RED, LOW);
        Serial.println("Mesa liberada (PIR)");
      }
    }
  }
}
