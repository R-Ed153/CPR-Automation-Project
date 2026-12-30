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
}

void loop()
{
  // put your main code here, to run repeatedly:
  // Serial.println("Recieving messages from master controller");
  // delay(500);
}

// put function definitions here:
int myFunction(int x, int y)
{
  return x + y;
}