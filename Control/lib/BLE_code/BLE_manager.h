#include <Arduino.h>
#include <NimBLEDevice.h>

const int no_of_characteristics = 6;

struct Characteristic_Struct
{
    NimBLECharacteristic *pCharacteristic;
    uint16_t subscription_level;
};

class Slave_Server_Callbacks : public NimBLEServerCallbacks
{
public:
    void onConnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo) override;
    void onDisconnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo, int reason) override;
};

class Slave_Characteristic_Callbacks : public NimBLECharacteristicCallbacks
{
public:
    void onRead(NimBLECharacteristic *pCharacteristic, NimBLEConnInfo &connInfo) override;
    void onWrite(NimBLECharacteristic *pCharacteristic, NimBLEConnInfo &connInfo) override;
    void onSubscribe(NimBLECharacteristic *pCharacteristic, NimBLEConnInfo &connInfo, uint16_t subValue) override;
    void onStatus(NimBLECharacteristic *pCharacteristic, int code) override;
};

class Slave_BLE_Manager
{
private:
    Slave_Server_Callbacks *server_callbacks;
    char *device_name;

    esp_power_level_t power_level;

    NimBLEServer *pServer;
    NimBLEService *pService;

    NimBLEAdvertising *pAdvertising;
    std::array<Characteristic_Struct, no_of_characteristics> pCharacteristics;

public:
    // constructors and destructors
    Slave_BLE_Manager(char *device_name, esp_power_level_t power_level = ESP_PWR_LVL_N0);
    ~Slave_BLE_Manager();

    // initilalization functions
    void init_BLEDevice();
    NimBLEServer *create_BLEServer();
    NimBLEService *create_BLEService(NimBLEServer *pServer, const char *service_UUID);
    void create_characteristics(NimBLEService *pService, const std::array<struct BLE_characteristic, no_of_characteristics> &characteristics);
    void start_server();
    void start_advertising();

    // service initialization and connection

    // updating characteristic variables
    void update_values();
    void handle_notify_update(NimBLECharacteristic *pCharacteritic);
};
