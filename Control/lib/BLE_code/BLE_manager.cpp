#include <Arduino.h>
#include <NimBLEDevice.h>
#include "BLE_manager.h"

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
    uint32_t NIMBLE_PROPERTY;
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
    : device_name{device_name}, power_level{power_level}, pServer{nullptr}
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
    create_BLEServer();
}

void BLE_Manager::create_BLEServer()
{
    pServer = NimBLEDevice::createServer();
    pServer->setCallbacks(new Server_Callbacks());
}