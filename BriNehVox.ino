#include <SoftwareSerial.h>

// Bluetooth module connections
#define BT_TX 10  // Connect to Bluetooth RX
#define BT_RX 11  // Connect to Bluetooth TX

// Flex sensor connections
#define FLEX_THUMB A0
#define FLEX_INDEX A1
#define FLEX_MIDDLE A2
#define FLEX_RING A3

// LED indicator
#define LED_PIN 13

SoftwareSerial bluetooth(BT_TX, BT_RX); // RX, TX

int thumbValue = 0;
int indexValue = 0;
int middleValue = 0;
int ringValue = 0;

// Individual threshold values for each sensor
#define THUMB_THRESHOLD 137   // If thumb < 160 = BENT
#define INDEX_THRESHOLD 170   // If index < 220 = BENT  
#define MIDDLE_THRESHOLD 186  // If middle < 230 = BENT
#define RING_THRESHOLD 185    // If ring < 250 = BENT

void setup() 
{
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  // Initialize serial communication
  Serial.begin(9600);
  bluetooth.begin(9600); // Bluetooth module default baud rate
  
  Serial.println("Individual Flex Sensor System");
  Serial.println("Bluetooth Voice Output Ready");
  Serial.println("-------------------------------------");
  Serial.println("Individual threshold values:");
  Serial.println("Thumb:  < 175 = FOOD");
  Serial.println("Index:  < 208 = WATER");
  Serial.println("Middle: < 210 = LIGHT");
  Serial.println("Ring:   < 195 = MEDICINE");
  Serial.println("-------------------------------------");
}

void loop()
{
  // Read flex sensor values
  thumbValue = analogRead(FLEX_THUMB);
  indexValue = analogRead(FLEX_INDEX);
  middleValue = analogRead(FLEX_MIDDLE);
  ringValue = analogRead(FLEX_RING);
  
  // Print sensor values to Serial Monitor
  Serial.print("Thumb: ");
  Serial.print(thumbValue);
  Serial.print(thumbValue < THUMB_THRESHOLD ? "(FOOD) " : " ");
  
  Serial.print("| Index: ");
  Serial.print(indexValue);
  Serial.print(indexValue < INDEX_THRESHOLD ? "(WATER) " : " ");
  
  Serial.print("| Middle: ");
  Serial.print(middleValue);
  Serial.print(middleValue < MIDDLE_THRESHOLD ? "(LIGHT) " : " ");
  
  Serial.print("| Ring: ");
  Serial.print(ringValue);
  Serial.print(ringValue < RING_THRESHOLD ? "(MEDICINE) " : " ");
  
  Serial.print("| ");
  
  // Check each sensor independently - NO COMPARISON with other sensors
  if (thumbValue < THUMB_THRESHOLD) {
    sendCommand("FOOD", "I need food");
  }
  
  if (indexValue < INDEX_THRESHOLD) {
    sendCommand("WATER", "I need water");
  }
  
  if (middleValue < MIDDLE_THRESHOLD) {
    sendCommand("LIGHT", "Turn on the light");
  }
  
  if (ringValue < RING_THRESHOLD) {
    sendCommand("MEDICINE", "I need medicine");
  }
  
  // If no sensor is activated
  if (thumbValue >= THUMB_THRESHOLD && 
      indexValue >= INDEX_THRESHOLD && 
      middleValue >= MIDDLE_THRESHOLD && 
      ringValue >= RING_THRESHOLD) {
    Serial.println("No gesture detected");
    digitalWrite(LED_PIN, LOW);
  }
  
  delay(500); // Short delay between readings
}

void sendCommand(String gestureName, String voiceCommand) {
  Serial.println("Command: " + gestureName);
  bluetooth.println(voiceCommand);
  digitalWrite(LED_PIN, HIGH);
  delay(2000); // Keep LED on for 2 seconds
  digitalWrite(LED_PIN, LOW);
}

// Simple calibration function
void showValues() {
  Serial.println("=== CURRENT SENSOR VALUES ===");
  Serial.print("Thumb: ");
  Serial.println(analogRead(FLEX_THUMB));
  Serial.print("Index: ");
  Serial.println(analogRead(FLEX_INDEX));
  Serial.print("Middle: ");
  Serial.println(analogRead(FLEX_MIDDLE));
  Serial.print("Ring: ");
  Serial.println(analogRead(FLEX_RING));
  Serial.println("========================");


}