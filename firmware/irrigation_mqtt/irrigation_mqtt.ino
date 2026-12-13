// Irrigation intelligente : ESP32-S3, AHT20/AHT30, capteur de sol, relais, MQTT
#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_AHTX0.h>
#include "secrets.h"

#define SCL_PIN   12
#define SDA_PIN   11
#define SOIL_PIN   6   // AOUT du capteur
#define RELAY_PIN  7   // IN du relais (actif à LOW)

const char* BROKER = "broker.emqx.io";
const int BROKER_PORT = 1883;

WiFiClient wifiClient;
PubSubClient client(wifiClient);
Adafruit_AHTX0 aht;

const int SEUIL = 2200;                    // déclenchement (toucher)
const unsigned long DUREE_POMPE = 10000;   // marche : 10 s
const unsigned long DUREE_REPOS = 10000;   // repos : 10 s

bool manuel = false;   // autorisation donnée par le bouton Node-RED
bool pompeOn = false;
bool repos = false;
unsigned long debutPompe = 0, finPompe = 0, dernierControle = 0, lastPublish = 0;
int raw = 0;

void relais(bool on) {
  if (on) { pinMode(RELAY_PIN, OUTPUT); digitalWrite(RELAY_PIN, LOW); }
  else pinMode(RELAY_PIN, INPUT);
  if (on && !pompeOn) debutPompe = millis();
  pompeOn = on;
}

int lireSol() {
  long somme = 0;
  for (int i = 0; i < 20; i++) { somme += analogRead(SOIL_PIN); delay(2); }
  return somme / 20;
}

void controlerPompe() {
  raw = lireSol();
  if (!manuel) { relais(false); repos = false; return; }

  if (pompeOn) {   // capteur ignoré pendant l'arrosage (perturbations)
    if (millis() - debutPompe >= DUREE_POMPE) {
      relais(false);
      repos = true;
      finPompe = millis();
    }
    return;
  }

  if (repos) {
    if (millis() - finPompe < DUREE_REPOS) return;
    repos = false;
  }

  if (raw > SEUIL) relais(true);
}

void onMessage(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (unsigned int i = 0; i < length; i++) message += (char)payload[i];
  message.trim();
  message.toLowerCase();
  Serial.println("Commande recue : [" + message + "]");

  if (message == "on" || message == "true" || message == "1") manuel = true;
  else if (message == "off" || message == "false" || message == "0") manuel = false;
}

void connectWiFi() {
  Serial.print("Connexion Wi-Fi");
  WiFi.begin(SSID, PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println();
  Serial.println(WiFi.localIP());
}

void connectMQTT() {
  String id = "LogicelsLibres" + WiFi.macAddress();
  if (client.connect(id.c_str())) {
    client.subscribe("LogicelsLibres/Sarra/cmd");
    client.publish("LogicelsLibres/Sarra/info", "Starting");
    Serial.println("MQTT connecte");
  } else {
    Serial.printf("Echec MQTT, state=%d\n", client.state());
  }
}

void publier(const char* topic, float valeur, int decimales) {
  char msg[12];
  snprintf(msg, sizeof(msg), "%.*f", decimales, valeur);
  client.publish(topic, msg);
}

void setup() {
  relais(false);
  Serial.begin(115200);
  connectWiFi();
  client.setServer(BROKER, BROKER_PORT);
  client.setCallback(onMessage);
  Wire.begin(SDA_PIN, SCL_PIN);
  if (!aht.begin()) {
    Serial.println("AHT non detecte, verifier le cablage");
    while (1) delay(10);
  }
  connectMQTT();
}

void loop() {
  if (!client.connected()) { relais(false); connectMQTT(); }
  client.loop();

  if (millis() - dernierControle >= 100) {
    dernierControle = millis();
    controlerPompe();
  }

  if (millis() - lastPublish >= 5000) {
    lastPublish = millis();
    sensors_event_t hum, temp;
    aht.getEvent(&hum, &temp);
    publier("LogicelsLibres/Sarra/temp", temp.temperature, 2);
    publier("LogicelsLibres/Sarra/hum", hum.relative_humidity, 2);
    publier("LogicelsLibres/Sarra/soil", raw > SEUIL ? 100 : 0, 0);
    Serial.printf("Temp=%.2f Hum=%.2f raw=%d pompe=%d\n",
                  temp.temperature, hum.relative_humidity, raw, pompeOn);
  }
}
