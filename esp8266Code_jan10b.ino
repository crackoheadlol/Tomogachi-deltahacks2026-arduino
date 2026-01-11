#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// WiFi credentials
const char* ssid = "Nah id win";
const char* password = "waguriwaguri";

ESP8266WebServer server(80);

int currentValue = 0;

void setup() {
  Serial.begin(9600);
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());
  
  // Define server routes
  server.on("/data", HTTP_GET, handleData);
  server.on("/", HTTP_GET, handleRoot);
  
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}

void handleRoot() {
  String html = "<html><body>";
  html += "<h1>ESP8266 Controller</h1>";
  html += "<p>Send value using: /data?value=123</p>";
  html += "<p>Current value: " + String(currentValue) + "</p>";
  html += "</body></html>";
  
  server.send(200, "text/html", html);
}

void handleData() {
  if (server.hasArg("value")) {
    String valueStr = server.arg("value");
    currentValue = valueStr.toInt();
    
    Serial.print("Received value: ");
    Serial.println(currentValue);
    
    // Send value to Arduino
    sendToArduino(currentValue);
    
    server.send(200, "text/plain", "OK");
  } else {
    server.send(400, "text/plain", "Missing value parameter");
  }
}

void sendToArduino(int value) {
  // Send value to Arduino in simple format
  Serial.print("<");
  Serial.print(value);
  Serial.println(">");
}