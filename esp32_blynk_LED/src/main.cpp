#define BLYNK_TEMPLATE_ID "TMPD3243r3t43we"
#define BLYNK_TEMPLATE_NAME "DSKHOT ESP32 IoT Controller"
#define BLYNK_AUTH_TOKEN "3ru32r98ryoou9034rurpwqer834tr8ruoqweul"

#include <Arduino.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

#define BLYNK_PRINT Serial


// ---------------- WIFI CONFIGURATION ----------------
const char * WIFI_SSID = "DONOTTRYTOCONNECTTHISVIRUS";
const char * WIFI_PASSWORD = "yourpassword";

#define LED_PIN 2  // Use pin 2 for LED (change it, if your board uses another pin)

// LED state received from Blynk
int ledState = 0;


// V2 is a datastream used to transfer and store LED switch state.
// Evey time you use the LED switch in the app, this function
// will listen and update the state on device == Called whenever Blynk switch on V0 changes
BLYNK_WRITE(V2)
{
  // Local variable `value` stores the incoming LED switch state (1 or 0)
  // Based on this value, the physical LED on the board will be on or off:
  ledState = param.asInt();

  digitalWrite(LED_PIN, ledState);

  Serial.print("LED State: ");
  Serial.println(ledState ? "ON" : "OFF");
 
}

// Synchronize LED state when device reconnects
BLYNK_CONNECTED()
{
    Blynk.syncVirtual(V0);
}

void setup()
{
    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    Serial.println("ESP32 Starting...");

    // Connect ESP32 to Blynk Cloud
    Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASSWORD);

    Serial.println("Connected to Blynk Cloud!");
}

void loop() {
  Blynk.run();
}