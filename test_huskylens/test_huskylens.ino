
#include "HUSKYLENS.h"

// HUSKYLENS kamera
HUSKYLENS huskylens;

void setup()
{
  // Serijski monitor
  Serial.begin(115200);

  // Komunikacija s kamerom
  Serial1.begin(9600);

  Serial.println("Pokretanje HUSKYLENS kamere...");

  // Povezivanje s kamerom
  while (!huskylens.begin(Serial1))
  {
    Serial.println("Kamera nije povezana!");
    Serial.println("Provjeri TX, RX i napajanje.");

    delay(1000);
  }

  Serial.println("========================");
  Serial.println("HUSKYLENS USPJESNO POVEZAN!");
  Serial.println("========================");
}

void loop()
{
  // Provjera komunikacije
  if (!huskylens.request())
  {
    Serial.println("GRESKA KOMUNIKACIJE!");
    delay(1000);
    return;
  }

  Serial.println("Komunikacija radi!");

  // Provjera rezultata kamere
  if (!huskylens.available())
  {
    Serial.println("Nema prepoznatih objekata.");
  }
  else
  {
    while (huskylens.available())
    {
      HUSKYLENSResult result = huskylens.read();

      Serial.println("----------------");

      Serial.print("ID objekta: ");
      Serial.println(result.ID);

      Serial.print("X pozicija: ");
      Serial.println(result.xCenter);

      Serial.print("Y pozicija: ");
      Serial.println(result.yCenter);

      Serial.print("Sirina: ");
      Serial.println(result.width);

      Serial.print("Visina: ");
      Serial.println(result.height);
    }
  }

  delay(1000);
}
