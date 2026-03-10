#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "web_index.h" // Això carregarà l'HTML des del fitxer separat

// Dades de la pissarra
const char* ssid = "Nautilus"; 
const char* password = "20000Leguas";

WebServer server(80); 

void handle_root() {
  // Enviem la variable INDEX_HTML que està definida a web_index.h
  server.send(200, "text/html", INDEX_HTML); 
}

void setup() {
  Serial.begin(115200);
  while(!Serial); // Espera que el monitor sèrie estigui llest
  
  WiFi.begin(ssid, password);
  Serial.print("Connectant a ");
  Serial.println(ssid);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println("\nWiFi connectat!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handle_root);
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient(); // Atén les peticions del navegador
}