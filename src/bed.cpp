#include "bed.hpp"

NimBLEClient* client = nullptr;                    // our connection to the bed
NimBLERemoteCharacteristic* commandChar = nullptr; // the FFE1 "mailbox" we write into

NimBLEAddress bedAddress;
bool knowBedAddress = false;

char pendingCommand = 0;

void setupBed(void) {
  NimBLEDevice::init("");
  client = NimBLEDevice::createClient();
  connectToBed();
}

bool findBed(void) {
  Serial.println("Scanning for 5 seconds...");

  NimBLEScan* scan = NimBLEDevice::getScan();
  scan->setActiveScan(true);                          // ask devices for their full name
  NimBLEScanResults results = scan->getResults(5000); // blocks for 5 s, returns everything seen

  for (int i = 0; i < results.getCount(); i++) {
    const NimBLEAdvertisedDevice* device = results.getDevice(i);
    String name = device->getName().c_str();

    if (name.startsWith(BED_NAME_PREFIX)) {
      Serial.print("Found bed: ");
      Serial.println(name);
      bedAddress = device->getAddress();
      knowBedAddress = true;
      return true;
    }
  }

  Serial.println("Bed not found. Close the MotoSleep app and try again.");
  return false;
}

bool connectToBed(void) {
  commandChar = nullptr;

  if (!knowBedAddress && !findBed()) {
    return false;
  }

  if (!client->connect(bedAddress)) {
    Serial.println("Could not connect (is the phone app still connected?)");
    knowBedAddress = false;
    return false;
  }

  NimBLERemoteService* service = client->getService(SERVICE_UUID);
  if (service == nullptr) {
    Serial.println("Service FFE0 not found");
    client->disconnect();
    return false;
  }

  commandChar = service->getCharacteristic(COMMAND_UUID);
  if (commandChar == nullptr) {
    Serial.println("Characteristic FFE1 not found");
    client->disconnect();
    return false;
  }

  Serial.println("Connected to bed!");
  return true;
}

void sendCommand(char letter) {
  if (!client->isConnected() || commandChar == nullptr) {
    Serial.println("Not connected, reconnecting...");
    if (!connectToBed()) return;
  }

  uint8_t data[2] = { '$', (uint8_t)letter };
  bool ok = commandChar->writeValue(data, 2, true);

  Serial.print("Sent $");
  Serial.print(letter);
  Serial.println(ok ? "  -> OK" : "  -> FAILED");
}

void queueCommand(char letter) {
  pendingCommand = letter;
}

void bedLoop(void) {
  if (pendingCommand != 0) {
    char letter = pendingCommand;
    pendingCommand = 0;
    sendCommand(letter);
  }
}

void moveHeadrest(bool directionUp) {
  sendCommand(directionUp ? BED__HEADREST_UP : BED__HEADREST_DOWN);
}

void moveFootrest(bool directionUp) {
  sendCommand(directionUp ? BED__FOOTREST_UP : BED__FOOTREST_DOWN);
}

void stopMotor(void) {
  for (int i = 0; i < 5; i++) {
    sendCommand(BED__STOP_MOTOR);
    delay(30);
  }
}
