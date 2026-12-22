// external-libraries
#include <Arduino.h>
#include <BLE_manager.h>
// user-defined libraries

#define DEVICE_NAME "vitals_monitor"
BLE_Manager slave_manager{DEVICE_NAME};
void setup()
{
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Initializing BLE on monitoring device");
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