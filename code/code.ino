//blynk config
#define BLYNK_TEMPLATE_ID "TMPL3lCY5Xsh0"
#define BLYNK_TEMPLATE_NAME "Predictive Maintenance"
#define BLYNK_AUTH_TOKEN "_aglMgsXSFcMGRhiCeThHVmRYDePoOs2"
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h> //blynk
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
//wifi credentials
char ssid[] = "Wokwi-GUEST";
char pass[] = "";
#define DHTPIN 15
#define DHTTYPE DHT22

#define CURRENT_PIN 34
#define VIBRATION_PIN 35

#define BUZZER 18
#define RELAY_PIN 23

// RGB LED Pins
#define RED_LED    25
#define GREEN_LED  26
#define BLUE_LED   27



DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27,16,2);

bool eventSent = false;


void setup()
{
  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  dht.begin();

  lcd.init();
  lcd.backlight();

  pinMode(BUZZER, OUTPUT);
  ledcAttach(BUZZER, 1000, 8);  // Attach buzzer to channel 0

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);

  //relay
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);   // Machine ON

  

  // Startup Blue
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BLUE_LED, HIGH);

  lcd.setCursor(0,0);
  lcd.print("Predictive");
  lcd.setCursor(0,1);
  lcd.print("Maintenance");

  Serial.begin(115200);
  Serial.println("Program Started");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("Blynk Connected");

  dht.begin();
  Serial.println("DHT Started");



  delay(2000);

  lcd.clear();
}

void loop()
{
  Blynk.run();
  float temp = dht.readTemperature();

  int currentADC = analogRead(CURRENT_PIN);
  int vibrationADC = analogRead(VIBRATION_PIN);

  float current = map(currentADC,0,4095,0,100);
  float vibration = map(vibrationADC,0,4095,0,100);
  int health = 100;

  health -= max(0, (int)(temp - 30));

  health -= current / 5;

  health -= vibration / 5;

  health = constrain(health, 0, 100);

 // Reset values
String faultType = "NORMAL";
String recommendation = "Machine Healthy";
bool fault = false;
bool warning = false;
faultType = "NORMAL";
recommendation = "Machine Healthy";

// Fault Conditions
if(temp > 45)
{
    fault = true;
    faultType = "HIGH TEMP";
    recommendation = "Check Cooling Fan";
}
else if(current > 70)
{
    fault = true;
    faultType = "HIGH CURRENT";
    recommendation = "Reduce Motor Load";
}
else if(vibration > 65)
{
    fault = true;
    faultType = "HIGH VIBRATION";
    recommendation = "Inspect Bearings";
}

// Warning Conditions
else if(temp > 38)
{
    warning = true;
    faultType = "TEMP WARNING";
    recommendation = "Monitor Temperature";
}
else if(current > 55)
{
    warning = true;
    faultType = "CURRENT WARNING";
    recommendation = "Check Load";
}
else if(vibration > 50)
{
    warning = true;
    faultType = "VIBRATION WARNING";
    recommendation = "Inspect Bearings Soon";
}

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("T:");
  lcd.print(temp,1);
  lcd.print("C");

  lcd.setCursor(9,0);
  lcd.print("I:");
  lcd.print((int)current);

  lcd.setCursor(0,1);
  lcd.print("V:");
  lcd.print((int)vibration);

 if (fault)
{
    digitalWrite(RELAY_PIN, LOW);
    if (!eventSent)
    {
        String msg =
        "⚠ Machine Fault!\n"
        "Reason: " + faultType + "\n"
        "Temp: " + String(temp,1) + " C\n"
        "Current: " + String(current) + " A\n"
        "Vibration: " + String(vibration) + "\n"
        "Action: " + recommendation;

Blynk.logEvent("fault", msg);
        eventSent = true;
    }
    


    ledcWriteTone(BUZZER, 1000);

    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BLUE_LED, LOW);

    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print(faultType);

    lcd.setCursor(0,1);
    lcd.print(recommendation);
}
 else if(warning)
{
    ledcWriteTone(BUZZER, 0);

    // YELLOW = RED + GREEN
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BLUE_LED, LOW);

    lcd.setCursor(9,1);
    lcd.print("WARN ");
}
  else
{
    digitalWrite(RELAY_PIN, HIGH);
    ledcWriteTone(BUZZER, 0);

    // GREEN
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BLUE_LED, LOW);

    lcd.setCursor(9,1);
    lcd.print("OK   ");
    eventSent = false;
}

  Serial.println("--------------------");
  Serial.print("Temperature : ");
  Serial.println(temp);

  Serial.print("Current : ");
  Serial.println(current);

  Serial.print("Vibration : ");
  Serial.println(vibration);

  Blynk.virtualWrite(V0, temp);
  Blynk.virtualWrite(V1, current);
  Blynk.virtualWrite(V2, vibration);
  Blynk.virtualWrite(V3, health);
  Blynk.virtualWrite(V4, faultType);
  Blynk.virtualWrite(V6, recommendation);
  Blynk.virtualWrite(V5, fault ? 255 : 0);
  delay(1000);
} 
