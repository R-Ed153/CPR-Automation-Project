#include <Arduino.h>
#include <NimBLEDevice.h>
#include "BLE_manager.h"

// Server_Callbacks functions
void Server_Callbacks::onConnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo)
{
    device_connected = true;
    Serial.println("BLE Client Connected");
}

void Server_Callbacks::onDisconnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo, int reason)
{
    device_connected = false;
    Serial.println("BLE Client Disconnected");
    NimBLEDevice::startAdvertising();
}

// BLE_Manager functions
void BLE_Manager::initBLE_device(char *device_name, esp_power_level_t power_level)
{
    NimBLEDevice::init(device_name);
    NimBLEDevice::setPower(power_level);
}

void BLE_Manager::create_server()
{
    // make sure only one pointer is made per device
    if (pserver == nullptr)
    {
        pserver = NimBLEDevice::createServer();
        pserver->setCallbacks(server_callbacks);
    }
}

void BLE_Manager::register_characteristic(NimBLEService *pService, const std::array<struct BLE_characteristic, no_of_characteristics> &characteristics)
{
    /*for (int i = 0; i < no_of_characteristics; i++)
    {
        const BLE_characteristic &characteristic = characteristics[i];
        pCharacteristics[i] = pService->createCharacteristic(
            characteristic.UUID, characteristic.NIMBLE_PROPERTY);
    }*/
}
