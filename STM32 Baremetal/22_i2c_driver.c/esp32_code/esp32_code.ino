#include <Wire.h>

#define I2C_SLAVE_ADDR 0x55
#define RX_BUFFER_SIZE 32

volatile bool dataReceived = false;
char rxBuffer[RX_BUFFER_SIZE];

void receiveEvent(int numBytes)
{
    int i = 0;

    while (Wire.available() && i < (RX_BUFFER_SIZE - 1))
    {
        rxBuffer[i++] = Wire.read();
    }

    rxBuffer[i] = '\0';
    dataReceived = true;
}

void requestEvent()
{
    const char *response = "OK";
    Wire.write((const uint8_t *)response, strlen(response));
}

void setup()
{
    Serial.begin(115200);

    // Change GPIO numbers if your board uses different I2C pins.
    Wire.begin(I2C_SLAVE_ADDR);

    Wire.onReceive(receiveEvent);
    Wire.onRequest(requestEvent);

    Serial.println("ESP32 I2C Slave Ready");
    Serial.print("Slave Address: 0x");
    Serial.println(I2C_SLAVE_ADDR, HEX);
}

void loop()
{
    if (dataReceived)
    {
        dataReceived = false;

        Serial.print("Received: ");
        Serial.println(rxBuffer);
    }

    delay(10);
}