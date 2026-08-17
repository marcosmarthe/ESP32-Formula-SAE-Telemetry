/*
 * ESP32 WiFi ↔ UART Formula SAE Telemetry
 *
 * Copyright (C) 2026 Marcos V Marthe
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * See the GNU General Public License for more details.
 * 
 * V1.0
 */



#include <WiFi.h>

const char* ssid = "WiFI NAME"; // 2.4 GHz WIFI Name to be connected
const char* password = "password"; // WIFI password to be connected 


WiFiServer server(5000);
WiFiClient client;

#define UART_RX 17
#define UART_TX 16

void setup() {
  Serial.begin(115200);

  Serial2.begin(115200, SERIAL_8N1, UART_RX, UART_TX);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Conectando ao WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi conectado!");
  Serial.print("IP do ESP32: ");
  Serial.println(WiFi.localIP());

  server.begin();

  Serial.println("Servidor TCP iniciado");
  Serial.println("Porta: 5000");
}

void loop() {

  // Check new client
  if (!client || !client.connected()) {
    WiFiClient novoCliente = server.available();

    if (novoCliente) {
      client = novoCliente;

      Serial.println(">>> CLIENTE TCP CONECTADO");
    }
  }

  // UART -> TCP
  if (client && client.connected()) {
    while (Serial2.available()) {
      uint8_t c = Serial2.read();

      client.write(c);

      // Mostra no Serial Monitor
      Serial.write(c);
    }
  }

  // TCP -> UART
  if (client && client.connected()) {
    while (client.available()) {
      uint8_t c = client.read();

      Serial2.write(c);

      Serial.write(c);
    }
  }
}
