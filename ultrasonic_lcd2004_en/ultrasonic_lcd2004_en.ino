// 2019-10-25 https://github.com/kreier/407B/blob/master/ultrasonic/ultrasonic_lcd2004_en.ino
// 2026-10-05 https://github.com/marie-curie-stem/arduino/tree/main/examples/ultrasonic_lcd2004_en

#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h> // include i/o class header
#include <NewPing.h>

#define TRIGGER_PIN   11
#define ECHO_PIN      10
#define MAX_DISTANCE 350 // Maximum distance we want to ping for (in centimeters).
                         // Maximum sensor distance is rated at 400-500cm.
#define PROXIMITY      8 // IR proximity sensor is connected to this pin

unsigned int DistanceIn;
unsigned int DistanceCm;

unsigned long lastMillis = 0; // wraps after 4294967295 ms (~49.71 days)
unsigned long runtime = 0;    // seconds this system has been running
unsigned long rollover = 0;
unsigned long days = 0;
unsigned int hours = 0;
unsigned int minutes = 0;
unsigned int seconds = 0;
char block = 255;

NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

hd44780_I2Cexp lcd; // declare lcd object: auto locate & config display for hd44780 chip

void setup()
{
  Serial.begin(115200); // start serial to PC
  Serial.println("Ultrasonic Distance Measurement");
  pinMode(PROXIMITY, INPUT);
  lastMillis = millis();

  // initialize LCD with number of columns and rows:
  lcd.begin(20, 4);

  // Print a message to the LCD
  lcd.setCursor(0, 0);
  lcd.print("uptime 00d 00:00:00 ");
  lcd.setCursor(0, 1);
  lcd.print("ultrasonic distance:");
}

void uptime()
{
  unsigned long now = millis();
  if (now < lastMillis) { // rollover happened after ~49.71 days
    rollover++;
  }
  lastMillis = now;
  runtime = 4294967UL * rollover + now / 1000UL;

  unsigned long totalSeconds = runtime;
  seconds = totalSeconds % 60;
  totalSeconds /= 60;
  minutes = totalSeconds % 60;
  totalSeconds /= 60;
  hours = totalSeconds % 24;
  days = totalSeconds / 24;

  lcd.setCursor(0, 0);
  lcd.print("uptime ");
  lcd.print(days);
  lcd.print("d ");
  print2dig(hours);
  lcd.print(":");
  print2dig(minutes);
  lcd.print(":");
  print2dig(seconds);
  lcd.print(" ");
}

void distance()
{
  unsigned int uS = sonar.ping();
  DistanceIn = sonar.convert_in(uS);
  DistanceCm = sonar.convert_cm(uS);

  lcd.setCursor(0, 2);
  lcd.print("Ping: ");
  lcd.print(DistanceIn); // 0 = outside set distance range, no ping echo
  lcd.print(" in   ");

  lcd.setCursor(0, 3);
  lcd.print("Ping: ");
  lcd.print(DistanceCm);
  lcd.print(" cm   ");

  Serial.println(DistanceCm);
}

void print2dig(unsigned int number)
{
  if (number < 10) {
    lcd.print("0");
  }
  lcd.print(number);
}

void proximity()
{
  lcd.setCursor(12, 2);
  block = 255;
  if (digitalRead(PROXIMITY) == HIGH) block = 160;
  for (int z = 0; z < 8; z++) lcd.write(block);
}

void loop()
{
  distance();
  proximity();
  uptime();
  delay(100); // wait 100 ms between pings (min. 29 ms for NewPing)
}
