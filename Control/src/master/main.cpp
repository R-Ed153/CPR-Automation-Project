#include "NimBLEDevice.h"
#include <Arduino.h>

#define DEVICE_NAME "CPR_administrator"
#define SERVICE_UUID "6484c5d9-3a4e-4843-bb7c-6d09bb5574ee"
#define SCAN_TIME 10 * 1000 // 10 seconds (10,000 milliseconds)

// put function declarations here:
int myFunction(int, int);

void setup()
{
  // put your setup code here, to run once:
  Serial.begin(9600);
  NimBLEDevice::init(DEVICE_NAME);
  NimBLEScan *pScan = NimBLEDevice::getScan();
  NimBLEScanResults results = pScan->getResults(SCAN_TIME);

  NimBLEUUID serviceUuid(SERVICE_UUID);
  for (int i = 0; i < results.getCount(); i++)
  {
    const NimBLEAdvertisedDevice *device = results.getDevice(i);
    if (device->isAdvertisingService(serviceUuid))
    {
      // create a client and connect
      NimBLEClient *pClient = NimBLEDevice::createClient();
      if (!pClient)
      {
        break;
      }
      if (pClient->connect(&device))
      {
        Serial.println("Vitals_monitor connected successfully");
        NimBLERemoteService *pService = pClient->getService(serviceUuid);
        if (pService != nullptr)
        {
          NimBLERemoteCharacteristic *pCharacteristic = pService->getCharacteristic(serviceUuid);
          if (pCharacteristic != nullptr)
          {
            std::string value = pCharacteristic->readValue();
          }
        }
      }
      else
      {
        Serial.println("Vitals_monitor did not connect");
      }
      NimBLEDevice::deleteClient(pClient);
    }
  }
}

void loop()
{
  // put your main code here, to run repeatedly:
  Serial.println("Recieving messages from master controller");
  delay(500);
}

// put function definitions here:
int myFunction(int x, int y)
{
  return x + y;
}