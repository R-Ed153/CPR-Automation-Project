// external-libraries
#include <Arduino.h>
#include <BLE_manager.h>
// user-defined libraries

#define DEVICE_NAME "vitals_monitor"

Slave_BLE_Manager slave_manager{DEVICE_NAME};
void setup()
{
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Initializing BLE on monitoring device");
  // initializes the device, creates the server, service and characteristics
  slave_manager.init_BLEDevice();
  // starts the server and advertising
  slave_manager.start_server();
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