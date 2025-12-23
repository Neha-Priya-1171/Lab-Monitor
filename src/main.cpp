#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h> // The "Waitress" library for ESP8266
#include <DHT.h>
#include "secrets.h" // This pulls  private info

// Use the nicknames we defined in secrets.h
const char* ssid = SECRET_SSID;
const char* password = SECRET_PASS;
String apiKey = SECRET_WRITE_API_KEY; 

// 2. SENSOR SETUP
#define DHTPIN 2     // Pin D4 is GPIO 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
}

void loop() {
  delay(20000); // ThingSpeak free needs 15-20 seconds between updates

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // 3. LOG TO SERIAL (UART)
  Serial.print("Temp: "); Serial.print(t); Serial.print("C | ");
  Serial.print("Humidity: "); Serial.print(h); Serial.println("%");

  // 4. UPLOAD TO CLOUD (HTTP API)
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client; // Needed for ESP8266
    HTTPClient http;
    
    // Constructing the URL (This is the API call)
    String url = "http://api.thingspeak.com/update?api_key=" + apiKey + 
                 "&field1=" + String(t) + "&field2=" + String(h);
    
    http.begin(client, url); 
    int httpCode = http.GET(); // "Visit" the URL to send data
    
    if (httpCode > 0) {
      Serial.println("ThingSpeak Update Sent!");
    }
    http.end();
  }
}