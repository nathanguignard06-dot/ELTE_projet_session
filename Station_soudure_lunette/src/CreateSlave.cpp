#include "CreateSlave.hpp"

CreateSlave::CreateSlave(int pinTouch, int baud) : PIN_TOUCH(pinTouch), SERIAL_BAUD(baud) {}

void CreateSlave::begin()
{
    initSerial(SERIAL_BAUD);
    
    pinMode(PIN_TOUCH, INPUT);
}

bool CreateSlave::readTouch()
{
    touchValue = digitalRead(PIN_TOUCH);
    return touchValue;
}

void CreateSlave::initSerial(int baud)
{
    Serial.begin(baud);
    while(!Serial) {}
    Serial.println("Serial monitor ready for debug");
}