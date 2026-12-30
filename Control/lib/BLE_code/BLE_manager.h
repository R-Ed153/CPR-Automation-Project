#include <Arduino.h>
#include <NimBLEDevice.h>

const int no_of_characteristics = 6;

class Server_Callbacks : public NimBLEServerCallbacks
{
public:
    void onConnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo) override;
    void onDisconnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo, int reason) override;
};

class Characteristic_Callbacks : public NimBLECharacteristicCallbacks
{
public:
    void onRead(NimBLECharacteristic *pCharacteristic, NimBLEConnInfo &connInfo) override;
    void onWrite(NimBLECharacteristic *pCharacteristic, NimBLEConnInfo &connInfo) override;
    void onStatus(NimBLECharacteristic *pCharacteristic, NimBLEConnInfo &connInfo, int code) override;
};

class BLE_Manager
{
private:
    Server_Callbacks *server_callbacks;
    char *device_name;

    esp_power_level_t power_level;

    NimBLEServer *pServer;
    NimBLEService *pService;

    NimBLEAdvertising *pAdvertising;
    std::array<NimBLECharacteristic *, no_of_characteristics> pCharacteristics;

public:
    // constructors and destructors
    BLE_Manager(char *device_name, esp_power_level_t power_level = ESP_PWR_LVL_N0);
    ~BLE_Manager();

    // initilalization functions
    void init_BLEDevice();
    NimBLEServer *create_BLEServer();
    NimBLEService *create_BLEService(NimBLEServer *pServer, const char *service_UUID);
    void create_characteristics(NimBLEService *pService, const std::array<struct BLE_characteristic, no_of_characteristics> &characteristics);
    void start_server();
    void start_advertising();

    // service initialization and connection

    // updating characteristic variables
};
