#ifndef DEF_CREATEMASTER
#define DEF_CREATEMASTER

#include <Arduino.h>
#include "msgPayload.hpp"
#include "Oled.hpp"

class CreateMaster
{
    public:

        /**
         * @brief CreateMaster class constructor
         * 
         * @param Oled screen : oled object from Oled class
         * @param int baud    : Serial baud rate
         */
        CreateMaster(Oled& screen, int baud);


        /**
         * @brief Initialize the master object and serial monitor
         */
        void begin();
        
    private:
        
        const int SERIAL_BAUD_R8;
        Oled& oled;


        /**
         * @brief Function to setup Serial communication
         */
        void setupSerial(int baud);
};

#endif