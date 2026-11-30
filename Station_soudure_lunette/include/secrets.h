#ifndef SECRETS
#define SECRETS

#include <Arduino.h>

uint8_t broadcastAddress[] = {0xB0, 0xA7, 0x32, 0x29, 0x62, 0x14};
constexpr char ssid[] = "UNIFI_IDO2";

const char broker[]    = "192.168.20.182";
const int port         = 1883;

#endif