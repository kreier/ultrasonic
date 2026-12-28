#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h> // include i/o class header
#include <NewPing.h>

#define TRIGGER_PIN  11
#define ECHO_PIN     10
#define MAX_DISTANCE 350 // Maximum distance we want to ping for (in centimeters).
                         // Maximum sensor distance is rated at 400-500cm.

NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

unsigned int DistanceIn;
unsigned int DistanceCm;

hd44780_I2Cexp lcd; // declare lcd object: auto locate & config display for hd44780 chip

void setup()
{
  Serial.begin(57600); // start serial to PC
  Serial.println("Ultrasonic Distance Measurement");
  // initialize LCD with number of columns and rows:
  lcd.begin(20, 4);

  // Print a message to the LCD
  lcd.setCursor(1, 0);
  lcd.print("Ultrasonic Distance");
  lcd.setCursor(0, 1);
  lcd.print("The distance is:");
}

void loop()
{
  delay(100); // Wait 100 ms between pings (min. 29 ms for NewPing)
  unsigned int uS = sonar.ping();
  DistanceIn = sonar.convert_in(uS);
  DistanceCm = sonar.convert_cm(uS);

  lcd.setCursor(0, 2);
  lcd.print("Ping: ");
  lcd.print(DistanceIn); // 0 = outside set distance range, no ping echo
  lcd.print(" in     ");

  lcd.setCursor(0, 3);
  lcd.print("Ping: ");
  lcd.print(DistanceCm);
  lcd.print(" cm     ");

  Serial.println(DistanceCm);
}
