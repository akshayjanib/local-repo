#include <Wire.h>

void setup()
{
  Serial.begin(115200);
  delay(1000);

  Serial.println("Starting...");

  Wire.begin(0x12);

  Serial.println("Wire.begin Done");

  Wire.onReceive(receiveEvent);

  Serial.println("ESP32 I2C Slave Ready");
}

void loop()
{
}

void receiveEvent(int howMany)
{
  Serial.print("Received Bytes = ");
  Serial.println(howMany);

  while (Wire.available())
  {
    char c = Wire.read();
    Serial.print(c);
  }

  Serial.println();
}
