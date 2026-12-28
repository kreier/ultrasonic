#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <NewPing.h>

// Define pins and maximum distance for the ultrasonic sensor
#define TRIGGER_PIN  11
#define ECHO_PIN     10
#define MAX_DISTANCE 200 // Maximum distance we want to ping for (in centimeters).
                         // Maximum sensor distance is rated at 400-500cm.

LiquidCrystal_I2C lcd(0x27, 20, 4); // set the LCD address to 0x27 for a 20 chars and 4 line display

// Declare sensor object
NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

// Variables for measured values
unsigned int DistanceIn;
unsigned int DistanceCm;

void setup()
{
  lcd.init();
  lcd.backlight();
  lcd.setCursor(1, 0);
  lcd.print("Ultraschall Meter");
  lcd.setCursor(0, 1);
  lcd.print("Die Entfernung ist:");
}

void loop()
{
  delay(100); // Wait 100 ms between pings (min. 29 ms for NewPing)
  unsigned int uS = sonar.ping();
  DistanceIn = sonar.convert_in(uS);
  DistanceCm = sonar.convert_cm(uS);

  lcd.setCursor(0, 2);
  lcd.print("Ping: ");
  lcd.print(DistanceIn);
  lcd.print(" in     ");

  lcd.setCursor(0, 3);
  lcd.print("Ping: ");
  lcd.print(DistanceCm);
  lcd.print(" cm     ");
}
