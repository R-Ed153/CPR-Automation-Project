#include <Arduino.h>
#include <NimBLEDevice.h>

// service uuids
#define BODY_VITALS_SERVICE_UUID "6484c5d9-3a4e-4843-bb7c-6d09bb5574ee"
#define DEVICE_STATS_SERVICE "78d62774-175b-4e8c-a88d-2f3c2b9276fe"

struct BLE_characteristic
{
    uint16_t UUID;
    uint32_t NIMBLE_PROPERTY;
};

bool device_connected = false;
constexpr int no_of_characteristics = 6;

std::array<struct BLE_characteristic, no_of_characteristics> characteristics{{
    {0x2A37, NIMBLE_PROPERTY::NOTIFY},                            // heart_rate_measurement
    {0x2A38, NIMBLE_PROPERTY::READ},                              // body_sensor_location
    {0x2A1C, NIMBLE_PROPERTY::INDICATE},                          // temp_measurement
    {0x2A1D, NIMBLE_PROPERTY::READ},                              // temp_type
    {0x2A21, NIMBLE_PROPERTY::INDICATE | NIMBLE_PROPERTY::WRITE}, // measure_interval
    {0x2A19, NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY},    // battery_level
}};

class Server_Callbacks : public NimBLEServerCallbacks
{
public:
    void onConnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo) override;
    void onDisconnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo, int reason) override;
};

class BLE_Manager
{
private:
    Server_Callbacks *server_callbacks;
    NimBLEServer *pserver;
    NimBLEService *pService;

    int characteristics_count;
    std::array<NimBLECharacteristic *, no_of_characteristics> pCharacteristics;

public:
    BLE_Manager(char *device_name, esp_power_level_t power_level = ESP_PWR_LVL_N0) : pserver{nullptr}, characteristics_count{0}
    {
        server_callbacks = new Server_Callbacks;
        initBLE_device(device_name, power_level);
    };

    void initBLE_device(char *device_name, esp_power_level_t power_level);
    void create_server();
    void register_characteristic(NimBLEService *pService, const std::array<struct BLE_characteristic, no_of_characteristics> &characteristics);

    ~BLE_Manager()
    {
        delete server_callbacks;
    }
};
