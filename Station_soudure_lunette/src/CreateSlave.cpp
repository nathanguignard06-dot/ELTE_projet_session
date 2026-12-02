#include "CreateSlave.hpp"

CreateSlave::CreateSlave(int pinTouch, int baud) : PIN_TOUCH(pinTouch), SERIAL_BAUD(baud) {}

void CreateSlave::begin()
{
    initSerial(SERIAL_BAUD);
    
    pinMode(PIN_TOUCH, INPUT);
}

bool CreateSlave::readTouch()
{
    if(digitalRead(PIN_TOUCH) == HIGH)
    {
        touchValue = 1;
        return touchValue;
    }
    else
    {
        touchValue = 0;
        return touchValue;
    }
}

void CreateSlave::initSerial(int baud)
{
    Serial.begin(baud);
    while(!Serial) {}
    Serial.println("Serial monitor ready for debug");
}