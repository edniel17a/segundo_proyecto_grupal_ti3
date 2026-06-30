#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// 1. REEMPLAZA AQUÍ CON LOS DATOS DE TU WI-FI (mantén las comillas)
const char* ssid = "Joropotrapeao";
const char* password = "17395663";

ESP8266WebServer server(80);
String datosRecibidos = "Esperando lectura de sensores...";

void handleRoot() {
  String html = "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"; 
  html += "<title>Monitor de Sensores</title></head>";
  html += "<body style='font-family: Arial, sans-serif; text-align: center; margin-top: 50px; background-color: #e9ecef;'>";
  html += "<h1 style='color: #333;'>Monitor de Calidad</h1>";
  html += "<div style='background-color: white; padding: 20px; border-radius: 10px; display: inline-block; box-shadow: 0px 0px 10px rgba(0,0,0,0.1);'>";
  html += "<h3 style='margin-top: 0;'>Últimos datos recibidos:</h3>";
  html += "<p style='font-size: 1.2em; color: #0056b3;'>" + datosRecibidos + "</p>";
  html += "</div>";
  html += "<p style='color: #666; margin-top: 20px;'><i>Actualiza la página para ver los datos más recientes.</i></p>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(9600); 
  delay(1000);
  
  // Imprimimos en el monitor para saber qué está haciendo
  Serial.println();
  Serial.print("Conectando a: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  
  // Espera hasta conectarse
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  // ¡AQUÍ ESTÁ LA LÍNEA QUE FALTABA! Imprime la IP asignada
  Serial.println("");
  Serial.println("¡WiFi conectado exitosamente!");
  Serial.print("Tu dirección IP para entrar a la página es: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient(); 
  
  if (Serial.available()) {
    datosRecibidos = Serial.readStringUntil('\n'); 
  }
}
