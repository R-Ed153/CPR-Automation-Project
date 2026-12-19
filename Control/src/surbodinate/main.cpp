// external-libraries
#include <Arduino.h>
#include <Wire.h>
#include <NimBLEDevice.h>
// user-defined libraries
// #include <BLE_manager.h>

#define DEVICE_NAME "vitals_monitor"

void setup()
{
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Initializing BLE on monitoring device");

  // initialize the BLE protocol
  /*NimBLEDevice::init(DEVICE_NAME);
  NimBLEDevice::setPower(ESP_PWR_LVL_N3);

  // start the server
  NimBLEServer *pServer = NimBLEDevice::createServer();
  pServer->setCallbacks(new Server_Callbacks);*/

  // create the server and services
  // NimBLEService *pbody_vitals_service = pServer->createService(BODY_VITALS_SERVICE_UUID);

  // NimBLECharacteristic *pheart_rate_characteristic = create_characteristic(pbody_vitals_service, battery_level);
}

void loop()
{
  // put your main code here, to run repeatedly:
  Serial.println("Recieving messages from surbodinate");
  delay(500);
}

// put function definitions here:
int myFunction(int x, int y)
{
  return x + y;
}