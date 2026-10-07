#include <Wire.h>

#define SLAVE_ADDRESS 0x55

void receiveEvent(int howMany)
{
    Serial.print("Received : ");

    while(Wire.available())
    {
        char c = Wire.read();
        Serial.print(c);
    }

    Serial.println();
}

void setup()
{
    Serial.begin(115200);

    Wire.begin(SLAVE_ADDRESS);

    Wire.onReceive(receiveEvent);

    Serial.println("ESP32 I2C Slave Ready");
}

void loop()
{
}
