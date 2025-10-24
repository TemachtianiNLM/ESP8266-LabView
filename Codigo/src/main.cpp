#include <Arduino.h>
#include "defines.h"
#include <ESP8266WiFi.h>
#include <DHT.h>

#define DHTPIN D2     // Pin donde está conectado el sensor DHT11
#define DHTTYPE DHT11   // Tipo de sensor DHT11
DHT dht(DHTPIN, DHTTYPE);

// Parámetros de la red WiFi a la que se conectará el NodeMCU
const char* ssid = "B403-lab";      
const char* password = "Lab403UACM"; 

// Parámetros del servidor TCP
#define SERVER_PORT 8000  // Definimos el puerto del servidor

WiFiServer server(SERVER_PORT);     
WiFiClient client;

void setup() 
{
  Serial.begin(115200);
  WiFi.begin(ssid, password); // Iniciar la conexión WiFi   
  DEBUGLN("");  
  while (WiFi.status() != WL_CONNECTED) // Bucle hasta que se conecte
  { 
    DEBUG(".");
    delay(200);
  }
  DEBUGLN("");
  DEBUGLN("Conexión WiFi Establecida...");   
  DEBUG("NodeMCU IP address: ");  
  DEBUGLN(WiFi.localIP());

  server.begin();
  DEBUGLN("NodeMCU en modo Servidor");

  dht.begin();

}

void loop() 
{
  WiFiClient client = server.available(); // Escuchar si hay clientes conectados
  if(client) 
  {
    DEBUGLN("Nuevo cliente conectado");
    while(client.connected()) 
    {
      // Leer temperatura y humedad
      float humidity = dht.readHumidity();
      float temperature = dht.readTemperature();

      // Verificar si la lectura es válida
      if (isnan(humidity) || isnan(temperature)) 
      {
        Serial.println("Error leyendo el sensor DHT11");
        return;
      }

      // Imprimir los valores en el monitor serial
      Serial.print("Humedad: ");
      Serial.print(humidity);
      Serial.print(" %\t");
      Serial.print("Temperatura: ");
      Serial.print(temperature);
      Serial.println(" *C");
        
      String data = "TEMP:" + String(temperature, 1) + ",HUM:" + String(humidity, 1);
      
      client.println(data);
      DEBUGLN("Datos formateados para envío: " + data);
      delay(1000); // Esperar 1 segundos entre lecturas
    }
      
    client.stop();
    DEBUGLN("Cliente desconectado");}
}


