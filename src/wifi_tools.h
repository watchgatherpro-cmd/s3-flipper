#pragma once
#include <Arduino.h>
#include <vector>

struct ApInfo {
  String  ssid;
  String  bssid;
  int32_t rssi;
  uint8_t channel;
  uint8_t enc;
};

namespace WifiTools {

void begin(const char* ssid, const char* pass, uint8_t channel);
void loop();

// ---------- Scan ----------
void scanStart();
int  scanState();                       // 0 idle / 1 running / 2 done / 3 failed
const std::vector<ApInfo>& scanResults();

// ---------- Deauth ----------
bool deauthStart(const String& bssid, uint8_t channel, const String& targetMac,
                 uint32_t count, uint16_t delayMs);
void deauthStop();
bool deauthRunning();
uint32_t deauthSent();

// ---------- Deauth All (cycle all APs from scan results) ----------
bool deauthAllStart(uint32_t count, uint16_t delayMs);
void deauthAllStop();
bool deauthAllRunning();
uint32_t deauthAllSent();

// ---------- Beacon Flood ----------
bool beaconStart(const std::vector<String>& ssids, uint16_t delayMs);
void beaconStop();
bool beaconRunning();
uint32_t beaconSent();

// ---------- Sniff (EAPOL / 4-way handshake -> pcap) ----------
bool sniffStart(uint8_t channel);
void sniffStop();
bool sniffRunning();
uint32_t sniffPackets();
uint32_t sniffEapol();
String   sniffFile();

}  // namespace WifiTools
