#include <BLEDevice.h>
#include <BLEAdvertising.h>
#include <BLEUtils.h>
#include <esp_system.h>
#include <esp_mac.h>

#define DEVICE_NAME     "Flock AI Cam"
#define MAC_PREFIX_0    0x80
#define MAC_PREFIX_1    0x30
#define MAC_PREFIX_2    0x49

BLEAdvertising *pAdvertising = nullptr;

void buildMac(uint8_t mac[6]) {
    mac[0] = MAC_PREFIX_0;
    mac[1] = MAC_PREFIX_1;
    mac[2] = MAC_PREFIX_2;
    uint32_t rnd = esp_random();
    mac[3] = (rnd >> 16) & 0xFF;
    mac[4] = (rnd >>  8) & 0xFF;
    mac[5] =  rnd        & 0xFF;
}

void printMac(const uint8_t mac[6]) {
    for (int i = 0; i < 6; i++) {
        if (i) Serial.print(":");
        if (mac[i] < 0x10) Serial.print("0");
        Serial.print(mac[i], HEX);
    }
}

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("\n=== BLE Spoofer starting ===");

    uint8_t targetMac[6];
    buildMac(targetMac);

    Serial.print("Spoofed MAC: ");
    printMac(targetMac);
    Serial.println();

    esp_base_mac_addr_set(targetMac);

    BLEDevice::init(DEVICE_NAME);

    const BLEAddress addr = BLEDevice::getAddress();
    Serial.print("BLE stack reports: ");
    Serial.println(addr.toString().c_str());

    pAdvertising = BLEDevice::getAdvertising();

    BLEAdvertisementData advData;
    advData.setFlags(0x06);
    advData.setName(DEVICE_NAME);

    BLEAdvertisementData scanRespData;
    scanRespData.setName(DEVICE_NAME);

    pAdvertising->setAdvertisementData(advData);
    pAdvertising->setScanResponseData(scanRespData);
    // pAdvertising->setAdvertisementType(ADV_TYPE_IND);
    pAdvertising->setMinInterval(0x20);
    pAdvertising->setMaxInterval(0x40);

    pAdvertising->start();
    Serial.println("Advertising started.");
}

void loop() {
    delay(1000);
}