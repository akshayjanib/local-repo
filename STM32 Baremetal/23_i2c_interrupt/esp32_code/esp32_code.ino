#include <Wire.h>

const uint8_t SLAVE_ADDRESS = 0x28;

volatile int rxCount = 0;

void receiveEvent(int numBytes)
{
    rxCount = numBytes;

    Serial.print("Callback fired. Bytes = ");
    Serial.println(numBytes);

    while (Wire.available())
    {
        char c = Wire.read();
        Serial.print(c);
    }

    Serial.println();
}

void setup()
{
    Serial.begin(115200);
    delay(1000);

    bool ok = Wire.begin((uint8_t)SLAVE_ADDRESS, 21, 22, 100000);

    Serial.print("Wire.begin = ");
    Serial.println(ok);

    Wire.onReceive(receiveEvent);

    Serial.println("Ready");
}

void loop()
{
    Serial.print("rxCount = ");
    Serial.println(rxCount);
    delay(1000);
}