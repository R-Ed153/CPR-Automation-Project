#include <Arduino.h>
#include <NimBLEDevice.h>

#define SERVICE_UUID "1809"
#define CHARACTERISTIC_UUID "2A1C"

NimBLECharacteristic *pTempCharacteristic = nullptr;
bool deviceConnected = false;

class ServerCallbacks : public NimBLEServerCallbacks
{
    void onConnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo) override
    {
        deviceConnected = true;
        Serial.println("BLE Client Connected");
    }

    void onDisconnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo, int reason) override
    {
        deviceConnected = false;
        Serial.println("BLE Client Disconnected - Restarting advertising...");
        NimBLEDevice::startAdvertising();
    }
};

// Encodes float Celsius into standard IEEE-11073 32-bit float (BLE 0x2A1C)
void sendTemperature(float tempCelsius)
{
    uint8_t tempData[5];
    tempData[0] = 0x00; // Flags: Celsius, no timestamp, no temperature type

    int32_t mantissa = (int32_t)round(tempCelsius * 100.0f);
    tempData[1] = mantissa & 0xFF;
    tempData[2] = (mantissa >> 8) & 0xFF;
    tempData[3] = (mantissa >> 16) & 0xFF;
    tempData[4] = 0xFE; // Exponent = -2

    pTempCharacteristic->setValue(tempData, 5);
    pTempCharacteristic->indicate();
}

void setup()
{
    Serial.begin(115200);
    delay(1000);
    Serial.println("Starting ESP32-S3 NimBLE Server...");

    // 1. Initialize NimBLE Device
    NimBLEDevice::init("ESP32S3-Sensor");

    // Optional: Lower TX power to save battery (e.g., ESP_PWR_LVL_N0 = 0 dBm)
    NimBLEDevice::setPower(ESP_PWR_LVL_N0);

    // 2. Create Server & Assign Callbacks
    NimBLEServer *pServer = NimBLEDevice::createServer();
    pServer->setCallbacks(new ServerCallbacks());

    // 3. Create Service
    NimBLEService *pService = pServer->createService(SERVICE_UUID);

    // 4. Create Characteristic (NimBLE handles the 0x2902 descriptor automatically)
    pTempCharacteristic = pService->createCharacteristic(
        CHARACTERISTIC_UUID,
        NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::INDICATE);

    // 5. Start Service & Advertising
    pService->start();
    NimBLEAdvertising *pAdvertising = NimBLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->enableScanResponse(true);
    pAdvertising->start();

    Serial.println("Waiting for a BLE client connection...");
}

void loop()
{
    if (deviceConnected)
    {
        // Replace with actual sensor reading (e.g., MAX30205)
        float currentTemp = 36.65f;

        sendTemperature(currentTemp);
        Serial.printf("Sent temperature: %.2f °C\n", currentTemp);
    }
    delay(2000);
}
