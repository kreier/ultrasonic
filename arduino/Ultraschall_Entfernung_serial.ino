/* Ultraschall Entfernungsmessung
 Funktioniert mit dem HC-SR04 und SRF-06 sowie anderen Ultraschall-Modulen.
 Öffne eine Serielle Verbindung um das Ergebnis zu sehen.
 Referenz: http://playground.arduino.cc/Code/NewPing
 Für Fragen kannst du dich gerne an unser Forum wenden: www.deskfactory.de/forum */

#include <NewPing.h>

// Pins und maximale Distanz definieren
#define TRIGGER_PIN  11
#define ECHO_PIN     10
#define MAX_DISTANCE 350 // Maximum distance we want to ping for (in centimeters).
                         // Maximum sensor distance is rated at 400-500cm.

NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

unsigned int DistanceIn;
unsigned int DistanceCm;

void setup()
{
  Serial.begin(9600);
  Serial.println("Ultraschall Entfernungsmessung");
  Serial.println("Deskfactory.de - Robert Jänisch");
}

void loop()
{
  delay(100); // Wait 100 ms between pings (min. 29 ms for NewPing)
  unsigned int uS = sonar.ping();
  DistanceIn = sonar.convert_in(uS);
  DistanceCm = sonar.convert_cm(uS);

  Serial.print("Ping: ");
  Serial.print(DistanceIn); // 0 = outside set distance range, no ping echo
  Serial.print(" in     ");

  Serial.print("Ping: ");
  Serial.print(DistanceCm);
  Serial.println(" cm");
}
