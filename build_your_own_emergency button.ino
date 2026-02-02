#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

// Replace with your network credentials
const char* ssid = "your_SSID";
const char* password = "your_PASSWORD";

// IFTTT Webhook URL (replace with your actual key and event name)
const String IFTTT_URL = "https://maker.ifttt.com/trigger/emergency_button_pressed/with/key/YOUR_IFTTT_KEY";

// Pin connected to the button
const int buttonPin = D1;
bool lastButtonState = LOW;  // Previous button state
bool currentButtonState = LOW; // Current button state
unsigned long lastDebounceTime = 0;  // Last debounce time
unsigned long debounceDelay = 50;  // Debounce time in milliseconds

void setup() {
  Serial.begin(115200);
  pinMode(buttonPin, INPUT);  // Set the button pin as input

  // Connect to WiFi
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting...");
  }

  Serial.println("Connected to WiFi!");
}

void loop() {
  // Read the button state
  int reading = digitalRead(buttonPin);

  // Check if the button state has changed
  if (reading != lastButtonState) {
    lastDebounceTime = millis();  // Reset the debounce timer
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    // If the button state has changed and is now pressed
    if (reading != currentButtonState) {
      currentButtonState = reading;

      // Only trigger the emergency if the button is pressed (HIGH state)
      if (currentButtonState == HIGH) {
        Serial.println("Emergency Button Pressed! Sending alert...");
        
        // Send HTTP request to IFTTT
        sendEmergencyAlert();
      }
    }
  }

  lastButtonState = reading;  // Update the button state for next loop
}

// Function to send HTTP request to IFTTT
void sendEmergencyAlert() {
  HTTPClient http;

  // Start HTTP request
  http.begin(IFTTT_URL); // Specify the URL to send the request to
  http.addHeader("Content-Type", "application/json");

  // Send HTTP GET request to IFTTT
  int httpCode = http.GET(); // You can also use http.POST() if required by the service

  // Check the response code
  if (httpCode > 0) {
    Serial.println("Alert sent successfully!");
  } else {
    Serial.println("Error sending alert");
  }

  // End the HTTP request
  http.end();
}
