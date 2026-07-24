#include <Wire.h>

#define SLAVE_ADDRESS 0x12

char rxBuffer[50];
volatile bool dataReceived = false;

void receiveEvent(int howMany)
{
  int i = 0;

  while (Wire.available() && i < sizeof(rxBuffer) - 1)
  {
    rxBuffer[i++] = Wire.read();
  }

  rxBuffer[i] = '\0';

  dataReceived = true;
}

void setup()
{
  Serial.begin(115200);
  delay(1000);

  Serial.println("ESP32 I2C Slave Started");

  Wire.begin(SLAVE_ADDRESS);

  Wire.onReceive(receiveEvent);

  Serial.println("Waiting for STM32...");
}

void loop()
{
  if(dataReceived)
  {
    dataReceived = false;

    Serial.print("Received : ");
    Serial.println(rxBuffer);
  }
}
