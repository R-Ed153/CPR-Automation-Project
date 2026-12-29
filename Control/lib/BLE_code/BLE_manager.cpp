#include <Arduino.h>
#include <NimBLEDevice.h>
#include "BLE_manager.h"

// service uuids
#define DEVICE_SERVICE_UUID "6484c5d9-3a4e-4843-bb7c-6d09bb5574ee"

bool device_connected = false;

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

struct BLE_characteristic
{
    uint16_t UUID;
    uint32_t nimble_property;
};

extern const int no_of_characteristics;
std::array<struct BLE_characteristic, no_of_characteristics> characteristics{{
    {0x2A37, NIMBLE_PROPERTY::NOTIFY},                            // heart_rate_measurement
    {0x2A38, NIMBLE_PROPERTY::READ},                              // body_sensor_location
    {0x2A1C, NIMBLE_PROPERTY::INDICATE},                          // temp_measurement
    {0x2A1D, NIMBLE_PROPERTY::READ},                              // temp_type
    {0x2A21, NIMBLE_PROPERTY::INDICATE | NIMBLE_PROPERTY::WRITE}, // measure_interval
    {0x2A19, NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY},    // battery_level
}};

// BLE device functions
BLE_Manager::BLE_Manager(char *device_name, esp_power_level_t power_level)
    : device_name{device_name}, power_level{power_level}, pServer{nullptr}, pService{nullptr}, pAdvertising{nullptr}
{
    server_callbacks = new Server_Callbacks;
};

BLE_Manager::~BLE_Manager()
{
    delete server_callbacks;
}

// BLE_Manager functions
void BLE_Manager::init_BLEDevice()
{
    NimBLEDevice::init(device_name);
    NimBLEDevice::setPower(power_level);
    pServer = create_BLEServer();
    pService = create_BLEService(pServer, DEVICE_SERVICE_UUID);
    create_characteristics(pService, characteristics);
}

NimBLEServer *BLE_Manager::create_BLEServer()
{
    NimBLEServer *resultServer = NimBLEDevice::createServer();
    resultServer->setCallbacks(new Server_Callbacks());
    return resultServer;
}

NimBLEService *BLE_Manager::create_BLEService(NimBLEServer *pServer, const char *service_UUID)
{
    if (pServer == nullptr)
    {
        return nullptr;
    }
    else
    {
        return pServer->createService(service_UUID);
    }
}

void BLE_Manager::create_characteristics(NimBLEService *pService, const std::array<struct BLE_characteristic, no_of_characteristics> &characteristics)
{
    for (int i = 0; i < characteristics.size(); i++)
    {

        NimBLECharacteristic *resultCharacteristic = pService->createCharacteristic((characteristics[i]).UUID, (characteristics[i]).nimble_property);
        pCharacteristics[i] = resultCharacteristic;
    }
};

void BLE_Manager::start_server()
{
    if (pServer == nullptr)
    {
        throw("Initialize the server first");
    }
    else
    {
        pServer->start();
        start_advertising();
    }
}

void BLE_Manager::start_advertising()
{
    pAdvertising = NimBLEDevice::getAdvertising();
    pAdvertising->setName("vitals_monitor");
    pAdvertising->addServiceUUID(DEVICE_SERVICE_UUID);
    pAdvertising->enableScanResponse(true); // optional
    pAdvertising->start();
}