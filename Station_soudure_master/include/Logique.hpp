#ifndef DEF_LOGIQUE
#define DEF_LOGIQUE

#include "CreateMaster.hpp"
#include "msgPayload.hpp"

enum class TypeSortie
{
    Enter, Exit, InOut, NoEntryExit
};

class Logique
{
    public:

        /**
         * @brief Logique class constructor
         * 
         * @param struct_message payload : Payload containing all data received
         */
        Logique(struct_message payload);


        /**
         * @brief Function used to count number of people currently in the area
         * 
         * @returns int
         */
        int peopleCounter();
        
    private:
        
        struct_message dataPayload;
        
        bool readingLaser1;
        bool readingLaser2;
        TypeSortie entryExitType;
        
        /**
         * @brief Function that defines if someone entered or exited the area
         * 
         * @returns TypeSortie
         */
        TypeSortie entryExitDef();
};
#endif