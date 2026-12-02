#include "include_all.h"

/*--- DEFINITIONS ---*/
#define TOUCH_PIN 26
#define SERIAL_BAUD 115200

/*--- DECLARATIONS ---*/
CreateSlave touchSlave(TOUCH_PIN, SERIAL_BAUD);

WiFiConnect wifi(ssid);
EspNow espNow;

struct_message dataPayload;

WiFiClient networkClient;
MqttClient client(networkClient);
MqttCommunication mqtt(broker, port, client);

/*--- GLOBAL VARIABLES ---*/
int touchReading  = 0;
int previousTouch = 0;
String payload    = "";

void setup()
{
  touchSlave.begin();             // initialisation de l'objet et moniteur Serial

  wifi.init();                    // initialisation wifi

  espNow.init();                  // initialisation esp-now

  espNow.receiveCallBack();       // recevoir les donnees du callback (du master)

  espNow.peer(broadcastAddress);  // enregistrer et ajouter peer (le master)

  Serial.println("Slave Ready");  // debug
}

void loop()
{
  mqtt.poll();

  payload = mqtt.messageReceived();

  if(payload == "true")
  {
    
    touchReading = touchSlave.readTouch();    // lecture du capteur touch
    Serial.println("raw data");
    Serial.println(touchReading);

    if(touchReading != previousTouch)   // pour envoyer une fois a chaque changement
    {
      if(touchReading > previousTouch)
      {                
        dataPayload.touchData = touchReading; // stocker la valeur dans le payload
    
        espNow.espSendMessage(broadcastAddress, dataPayload);   //envoie du payload au master
        espNow.verifySending();
    
        Serial.println(dataPayload.touchData); // debug
      }
      previousTouch = touchReading;
    }
    
    JsonDocument doc;

    doc["touchComplete"] = true;

    String json;
    serializeJson(doc, json);
    mqtt.publish(json, MqttTopics::successful);
  }

  delay(1000);
}