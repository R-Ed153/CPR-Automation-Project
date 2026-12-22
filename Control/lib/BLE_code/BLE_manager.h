#include <Arduino.h>
#include <NimBLEDevice.h>

// service uuids
#define BODY_VITALS_SERVICE_UUID "6484c5d9-3a4e-4843-bb7c-6d09bb5574ee"
#define DEVICE_STATS_SERVICE "78d62774-175b-4e8c-a88d-2f3c2b9276fe"

const int no_of_characteristics = 6;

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
    char *device_name;
    esp_power_level_t power_level;

    NimBLEServer *pServer;
    NimBLEService *pService;

    int characteristics_count;
    std::array<NimBLECharacteristic *, no_of_characteristics> pCharacteristics;

public:
    BLE_Manager(char *device_name, esp_power_level_t power_level = ESP_PWR_LVL_N0);
    ~BLE_Manager();

    void init_BLEDevice();
    void create_BLEServer();
    // void register_characteristic(NimBLEService *pService, const std::array<struct BLE_characteristic, no_of_characteristics> &characteristics);
};
