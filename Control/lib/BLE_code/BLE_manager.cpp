#include <Arduino.h>
#include <NimBLEDevice.h>
#include <NimBLECharacteristic.h>

#include "BLE_manager.h"
#include "../Helpers.h"

// service uuids
#define DEVICE_SERVICE_UUID "6484c5d9-3a4e-4843-bb7c-6d09bb5574ee"

constexpr uint16_t MIN_MEASUREMENT_INTERVAL = 5; //(seconds)
constexpr uint16_t MAX_MEASUREMENT_INTERVAL = 120;

// characteristic uuids
constexpr uint16_t HEART_RATE_MEASUREMENT_UUID = 0x2A37;
constexpr uint16_t HEART_SENSOR_LOCATION_UUID = 0x2A38;
constexpr uint16_t TEMP_MEASUREMENT_UUID = 0x2A1C;
constexpr uint16_t TEMP_SENSOR_LOCATION_UUID = 0x2A1D;
constexpr uint16_t MEASURE_INTERVAL_UUID = 0x2A21;
constexpr uint16_t BATTERY_LEVEL_UUID = 0x2A19;

extern const int no_of_characteristics;

uint16_t battery_level = 0;
uint16_t measurement_interval = MIN_MEASUREMENT_INTERVAL;

struct BLE_characteristic
{
    uint16_t UUID;
    uint32_t nimble_property;
};

std::array<struct BLE_characteristic, no_of_characteristics> characteristics{{
    {HEART_RATE_MEASUREMENT_UUID, NIMBLE_PROPERTY::NOTIFY},                      // heart_rate_measurement
    {HEART_SENSOR_LOCATION_UUID, NIMBLE_PROPERTY::READ},                         // body_sensor_location
    {TEMP_MEASUREMENT_UUID, NIMBLE_PROPERTY::INDICATE},                          // temp_measurement
    {TEMP_SENSOR_LOCATION_UUID, NIMBLE_PROPERTY::READ},                          // temp_type
    {MEASURE_INTERVAL_UUID, NIMBLE_PROPERTY::INDICATE | NIMBLE_PROPERTY::WRITE}, // measure_interval
    {BATTERY_LEVEL_UUID, NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY},       // BATTERY_LEVEL_UUID
}};

bool device_connected = false;

// Slave_Server_Callbacks functions
void Slave_Server_Callbacks::onConnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo)
{
    device_connected = true;
    Serial.println("BLE Client Connected");
}

void Slave_Server_Callbacks::onDisconnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo, int reason)
{
    device_connected = false;
    Serial.println("BLE Client Disconnected");
    NimBLEDevice::startAdvertising();
}

void Slave_Characteristic_Callbacks::onRead(NimBLECharacteristic *pCharacteristic, NimBLEConnInfo &connInfo)
{
    const NimBLEUUID &UUID = pCharacteristic->getUUID();
    if (UUID.equals(HEART_SENSOR_LOCATION_UUID))
    {
        pCharacteristic->setValue(0x03); // finger sensor(heart-rate)
    }
    else if (UUID.equals(TEMP_SENSOR_LOCATION_UUID))
    {
        pCharacteristic->setValue(0x01); // underarm sensor(thermometer)
    }
    else if (UUID.equals(BATTERY_LEVEL_UUID))
    {
        pCharacteristic->setValue(battery_level);
    }
}

void Slave_Characteristic_Callbacks::onWrite(NimBLECharacteristic *pCharacteristic, NimBLEConnInfo &connInfo)
{
    const NimBLEUUID &UUID = pCharacteristic->getUUID();
    if (UUID.equals(MEASURE_INTERVAL_UUID))
    {
        // set measurement intervals in seconds
        NimBLEAttValue BLEMessage = pCharacteristic->getValue();
        int result = parse_int(BLEMessage.c_str());
        if (result >= MIN_MEASUREMENT_INTERVAL && result <= MAX_MEASUREMENT_INTERVAL)
        {
            measurement_interval = result;
        }
    }
}

// on Notify
void Slave_Characteristic_Callbacks::onSubscribe(NimBLECharacteristic *pCharacteristic, NimBLEConnInfo &connInfo, uint16_t subValue)
{
    // to fully implement
    // subValue: 0 - unsubscribed, 1 - notify, 2 - indicate, 3 - both
}

void Slave_Characteristic_Callbacks::onStatus(NimBLECharacteristic *pCharacteristic, int code)
{
    if (code == BLE_HS_EDONE)
    {
        Serial.println("Indication acknowledged by client!");
    }
    else if (code != 0)
    {
        Serial.printf("Notify/ Indicate error code %d\n", code);
    }
}

// BLE device functions
Slave_BLE_Manager::Slave_BLE_Manager(char *device_name, esp_power_level_t power_level)
    : device_name{device_name}, power_level{power_level}, pServer{nullptr}, pService{nullptr}, pAdvertising{nullptr}
{
    server_callbacks = new Slave_Server_Callbacks;
};

Slave_BLE_Manager::~Slave_BLE_Manager()
{
    delete server_callbacks;
}

// BLE_Manager functions
void Slave_BLE_Manager::init_BLEDevice()
{
    NimBLEDevice::init(device_name);
    NimBLEDevice::setPower(power_level);
    pServer = create_BLEServer();
    pService = create_BLEService(pServer, DEVICE_SERVICE_UUID);
    create_characteristics(pService, characteristics);
}

NimBLEServer *Slave_BLE_Manager::create_BLEServer()
{
    NimBLEServer *resultServer = NimBLEDevice::createServer();
    resultServer->setCallbacks(new Slave_Server_Callbacks());
    return resultServer;
}

NimBLEService *Slave_BLE_Manager::create_BLEService(NimBLEServer *pServer, const char *service_UUID)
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

void Slave_BLE_Manager::create_characteristics(NimBLEService *pService, const std::array<struct BLE_characteristic, no_of_characteristics> &characteristics)
{
    for (int i = 0; i < characteristics.size(); i++)
    {

        NimBLECharacteristic *resultCharacteristic = pService->createCharacteristic((characteristics[i]).UUID, (characteristics[i]).nimble_property);
        pCharacteristics[i].pCharacteristic = resultCharacteristic;
        pCharacteristics[i].subscription_level = 0;
    }
};

void Slave_BLE_Manager::start_server()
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

void Slave_BLE_Manager::start_advertising()
{
    pAdvertising = NimBLEDevice::getAdvertising();
    pAdvertising->setName("vitals_monitor");
    pAdvertising->addServiceUUID(DEVICE_SERVICE_UUID);
    pAdvertising->enableScanResponse(true); // optional
    pAdvertising->start();
}

void Slave_BLE_Manager::update_values()
{
}

void Slave_BLE_Manager::handle_notify_update(NimBLECharacteristic *pCharacteristic)
{
}