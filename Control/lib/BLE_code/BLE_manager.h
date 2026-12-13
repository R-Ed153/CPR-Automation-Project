// service uuids
#define BODY_VITALS_SERVICE_UUID "6484c5d9-3a4e-4843-bb7c-6d09bb5574ee"
#define DEVICE_STATS_SERVICE "78d62774-175b-4e8c-a88d-2f3c2b9276fe"

struct BLE_characteristics
{
    uint16_t UUID;
    uint32_t NIMBLE_PROPERTY;
};

class Server_Callbacks : public NimBLEServerCallbacks
{
    void onConnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo) override;
    void onDisconnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo, int reason) override;
};

NimBLECharacteristic *create_characteristic(NimBLEService *p_service, const BLE_characteristics &p_characteristic_struct);