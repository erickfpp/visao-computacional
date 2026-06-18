#include <WiFi.h>
#include <WebServer.h>

// wifi
const char* ssid = "Portilho";
const char* password = "7431Hn565@";

const int pinoAlarme = 2; // pino do LED interno (pode usar outro para o buzzer)
WebServer server(80);

void handleAlerta() {
  if (server.hasArg("status")) {
    String estado = server.arg("status");
    
    if (estado == "on") {
      digitalWrite(pinoAlarme, HIGH);
      Serial.println("ALERTA ATIVADO");
      server.send(200, "text/plain", "Alarme ON");
    } else {
      digitalWrite(pinoAlarme, LOW);
      Serial.println("Alarme desligado.");
      server.send(200, "text/plain", "Alarme OFF");
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(pinoAlarme, OUTPUT);
  
  WiFi.begin(ssid, password);
  Serial.print("Conectando");
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nwiFi conectado");
  Serial.print("IP do ESP32: ");
  Serial.println(WiFi.localIP()); // COPIE ESSE IP PARA O CODIGO PYTHON

  server.on("/alarme", handleAlerta);
  server.begin();
}

void loop() {
  server.handleClient();
}