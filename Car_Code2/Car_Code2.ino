#include <ArduinoBLE.h>


const char* deviceServiceUuid = "19b10000-e8f2-537e-4f6c-d104768a1214";
const char* deviceServiceCharacteristicUuid = "19b10001-e8f2-537e-4f6c-d104768a1214";
BLEService carService(deviceServiceUuid); // BLE LED Service


// BLE LED Switch Characteristic - custom 128-bit UUID, read and writable by central
BLEByteCharacteristic goCharacteristic(deviceServiceCharacteristicUuid, BLERead | BLEWrite);
const int LED = LED_BUILTIN; //onboard LED
const int out1 =D12; // goes to in 1 on the driver board will be sent high to turn the wheels
const int out2 =D11; // goes to in 2 on the driver board Will be kept low

const int waitTime=100; //ms to wait before assuming button has died
unsigned long lastTime=0; // the time, in miliseconds, when we last heard from the button
void setup() {
  Serial.begin(9600);
  //while (!Serial); 
  //this makes it  wait for a serial connection. (serial is the IO system that allows us to print text to the serial monotier)
  //this is so we dont try to print before we will be heard
  //comment this out when not connected to a computer with the arduino IDE running as it will stall forever, trying to connect to it


  // set LED's pin to output mode
  pinMode(LED, OUTPUT);
  pinMode(out1, OUTPUT);
  pinMode(out2, OUTPUT);


  digitalWrite(LED, LOW);
  digitalWrite(out1, LOW);
  digitalWrite(out2, LOW);

  // begin initialization
  if (!BLE.begin()) {
    Serial.println("starting Bluetooth® Low Energy failed!");


    while (1);
  }


  // set advertised local name and service UUID:
  BLE.setLocalName("MADE mini car - car");
  BLE.setAdvertisedService(carService);


  // add the characteristic to the service
  carService.addCharacteristic(goCharacteristic);


  // add service
  BLE.addService(carService);


  // set the initial value for the characteristic:
  goCharacteristic.writeValue(0);


  // start advertising
  BLE.advertise();


  Serial.println("MADE mini car");
}


void loop() {
  // listen for BLE peripherals to connect:
  BLEDevice central = BLE.central();


  // if a central is connected to peripheral:
  if (central) {
    Serial.print("Connected to central: ");
    // print the central's MAC address:
    Serial.println(central.address());
    

    // while the central is still connected to peripheral:
    while (central.connected()) {
      // if the remote device wrote to the characteristic,
      // use the value to control the LED:
      if (goCharacteristic.written()) {
        lastTime=millis();
        Serial.println(goCharacteristic.value());
        digitalWrite(LED, goCharacteristic.value());    
        digitalWrite(out1, goCharacteristic.value());    
      }
      if(millis()-lastTime>=waitTime && goCharacteristic.value()){
        goCharacteristic.setValue(0x00);
        digitalWrite(LED,LOW);
        digitalWrite(out1, LOW);
        Serial.println("No signal for too long. guessing off.");
      }
    }
    // when the button disconnects, stop and print:
    digitalWrite(LED,LOW);
    digitalWrite(out1, LOW);
    Serial.print(F("Disconnected from central: "));
    Serial.println(central.address());

  }
}

