#include "RF24.h"
#include "esp_bt.h"
#include "esp_wifi.h"

SPIClass *spiBus = nullptr;

RF24 rfModule(22, 21, 10000000);  // SPI speed can be increased to 16000000 if module can sustain

byte currentChannel = 45;

unsigned int hopDirection = 0;

void configRF() {
  spiBus = new SPIClass(VSPI);
  spiBus->begin();
  if (rfModule.begin(spiBus)) {
    delay(200);
    rfModule.setAutoAck(false);
    rfModule.stopListening();
    rfModule.setRetries(0, 0);
    rfModule.setPayloadSize(5);
    rfModule.setAddressWidth(3);
    rfModule.setPALevel(RF24_PA_MAX, true);
    rfModule.setDataRate(RF24_2MBPS);
    rfModule.setCRCLength(RF24_CRC_DISABLED);
    rfModule.printPrettyDetails();
    rfModule.startConstCarrier(RF24_PA_MAX, currentChannel);



  } else {
    Serial.println("Failed to initialize RF24 module");
  }
}
void channelHop() {

  if (hopDirection == 0) {
    currentChannel += 2;
  } else {
    currentChannel -= 2;
  }

  if ((currentChannel > 79) && (hopDirection == 0)) {
    hopDirection = 1;
  } else if ((currentChannel < 2) && (hopDirection == 1)) {
    hopDirection = 0;
  }

  rfModule.setChannel(currentChannel);
}


void setup(void) {
  esp_bt_controller_deinit();
  esp_wifi_stop();
  esp_wifi_deinit();
  Serial.begin(115200);
  delay(600);
  configRF();
}


void loop(void) {
  channelHop();
}