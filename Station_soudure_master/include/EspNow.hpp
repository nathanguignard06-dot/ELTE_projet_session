#ifndef ESPNOW
#define ESPNOW

#include "WiFiConnect.hpp"
#include <esp_now.h>
#include <esp_wifi.h>

class EspNow
{
    public:

        /**
         * @brief EspNow class constructor
         * 
         * @param struct_message payload : message payload received via esp-now
         */
        EspNow(struct_message& payload);


        /**
         * @brief Initialize esp-now
         * 
         * @returns bool
         */
        bool init();
        
        private:
        
        struct_message& dataPayload;
        static EspNow* instance;
        
        //functions used to register and receive incoming data through esp-now
        void registerRecvData();
        static void OnDataRecv(const esp_now_recv_info_t* recv_info, const uint8_t *incomingData, int len);
        void handleRecvData(const uint8_t* mac_addr, const uint8_t *incomingData, int len);

};
#endif