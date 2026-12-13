#include <Arduino.h>
#include <NimBLEDevice.h>
#include "BLE_manager.h"

bool device_connected = false;

// heart-rate
BLE_characteristics heart_rate_measurement{0x2A37, NIMBLE_PROPERTY::NOTIFY};
BLE_characteristics body_sensor_location{0x2A38, NIMBLE_PROPERTY::READ};
// body-temp
BLE_characteristics temp_measurement{0x2A1C, NIMBLE_PROPERTY::INDICATE};
BLE_characteristics temp_type{0x2A1D, NIMBLE_PROPERTY::READ};
BLE_characteristics measure_interval{0x2A21, NIMBLE_PROPERTY::INDICATE | NIMBLE_PROPERTY::WRITE};

BLE_characteristics battery_level(0x2A19, NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY);

class Server_Callbacks : public NimBLEServerCallbacks
{
    void onConnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo) override
    {
        device_connected = true;
        Serial.println("BLE Client Connected");
    }

    void onDisconnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo, int reason) override
    {
        device_connected = false;
        Serial.println("BLE Client Disconnected");
        NimBLEDevice::startAdvertising();
    }
};

NimBLECharacteristic *create_characteristic(NimBLEService *p_service, const BLE_characteristics &p_characteristic_struct)
{
    NimBLECharacteristic *p_result = p_service->createCharacteristic(p_characteristic_struct.UUID, p_characteristic_struct.NIMBLE_PROPERTY);
    return p_result;
}