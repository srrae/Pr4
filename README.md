# Informe Pràctica 3A (Millora): Servidor Web amb HTML Extern

**Autors:** Joel Serrano i Ana Jimenez

**Data:** 17 de Març de 2026

**Microcontrolador:** ESP32-S3-DevKitC-1

---

## 1. Objectiu de la pràctica

L’objectiu d’aquesta pràctica és millorar el servidor web desenvolupat a la pràctica 3A separant el contingut HTML del codi principal.

Per aconseguir-ho, hem emmagatzemat la pàgina web en un fitxer independent, facilitant l’organització del projecte i el manteniment del codi.

## 2. Desenvolupament de la pràctica

Per realitzar aquesta pràctica hem utilitzat les llibreries `WiFi.h` i `WebServer.h` per gestionar la connexió a la xarxa i la creació del servidor HTTP.

A diferència de la pràctica anterior, el contingut HTML es troba definit dins del fitxer `web_index.h`, que és carregat des del programa principal.

Aquesta estructura permet separar la lògica del servidor del contingut de la pàgina web, fent el projecte més ordenat i fàcil de modificar.

## 3. Codi principal (`main.cpp`)

El següent codi implementa la connexió WiFi i la creació d’un servidor web utilitzant una pàgina HTML emmagatzemada en un fitxer extern.

```cpp
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "web_index.h"

const char* ssid = "Nautilus";
const char* password = "20000Leguas";

WebServer server(80);

void handle_root() {
  server.send(200, "text/html", INDEX_HTML);
}

void setup() {

  Serial.begin(115200);

  while(!Serial);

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

  server.handleClient();
}
```

## 4. Funcionament del codi

Primer carreguem el fitxer `web_index.h`, que conté el contingut HTML de la pàgina web que es mostrarà als usuaris.

A continuació, inicialitzem la comunicació sèrie i iniciem la connexió WiFi utilitzant les credencials configurades al programa. El sistema espera fins que la connexió es realitza correctament.

Una vegada connectada la placa a la xarxa, es mostra pel monitor sèrie l’adreça IP assignada.

Posteriorment, configurem el servidor web perquè qualsevol accés a la ruta principal (`/`) executi la funció `handle_root()`, encarregada d’enviar la pàgina HTML al navegador.

Finalment, la funció `server.handleClient()` permet gestionar contínuament les peticions HTTP rebudes pels clients connectats.

## 5. Sortida pel monitor sèrie

Quan executem el programa, el monitor sèrie mostra el procés de connexió a la xarxa WiFi i la informació del servidor web.

```text
Connectant a Nautilus
....

WiFi connectat!
IP: 192.168.1.35

HTTP server started
```

Una vegada introduïm aquesta adreça IP en un navegador connectat a la mateixa xarxa, es mostra la pàgina web definida al fitxer `web_index.h`.

## 6. Diagrama de flux del programa

```mermaid
flowchart TD

    A[Inici programa] --> B[Inicialitzar monitor sèrie]

    B --> C[Connectar a la xarxa WiFi]

    C --> D{Connexió establerta?}

    D -- No --> C

    D -- Sí --> E[Mostrar adreça IP]

    E --> F[Iniciar servidor web]

    F --> G[Esperar peticions HTTP]

    G --> H[Enviar pàgina HTML des de web_index.h]

    H --> G
```

## 7. Conclusions

Amb aquesta pràctica hem après a millorar l’organització d’un servidor web desenvolupat amb l’ESP32-S3 separant el contingut HTML del codi principal.

També hem comprovat que aquesta estructura facilita el manteniment del projecte i permet modificar la interfície web de manera independent.

Finalment, aquesta pràctica ens ha ajudat a entendre millor el desenvolupament d’aplicacions web senzilles basades en microcontroladors i comunicacions WiFi.



