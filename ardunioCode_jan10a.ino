#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

const int rs = 12, en = 11, d4 = 7, d5 = 6, d6 = 5, d7 = 4;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
SoftwareSerial esp(3, 2); // RX=3, TX=2

String input = "";
int receivedValue = 0;
bool dataReceived = false;

void setup() {
  Serial.begin(9600);
  esp.begin(9600);
  
  lcd.begin(16, 2);
  lcd.print("Waiting for");
  lcd.setCursor(0, 1);
  lcd.print("ESP data...");
  
  Serial.println("Arduino ready - waiting for ESP8266");
}

void loop() {
  // Check if data is available from ESP8266
  while (esp.available() > 0) {
    char c = esp.read();
    
    if (c == '\n') {
      // Process the complete message
      if (input.startsWith("<") && input.endsWith(">")) {
        // Extract value between < and >
        String valueStr = input.substring(1, input.length() - 1);
        receivedValue = valueStr.toInt();
        
        Serial.print("Received value from ESP: ");
        Serial.println(receivedValue);
        
        dataReceived = true;
        displayValue();
      }
      
      // Clear input for next message
      input = "";
    } else if (c != '\r') {
      // Add character to input string (ignore carriage return)
      input += c;
    }
  }
}

void displayValue() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Value: ");
  lcd.print(receivedValue);
  
  lcd.setCursor(0, 1);
  if (receivedValue < 50) {
    lcd.print("Good boy");
  } else if (receivedValue < 80) {
    lcd.print("Better Hurry up");
  } else {
    lcd.print("-13k");
  }
  
  Serial.print("Displayed on LCD: ");
  Serial.println(receivedValue);
}
