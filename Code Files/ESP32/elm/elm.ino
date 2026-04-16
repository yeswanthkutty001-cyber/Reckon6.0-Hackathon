#include <BluetoothSerial.h>

BluetoothSerial SerialBT;
char incomingByte;                     // To store incoming Bluetooth byte
char received_string[20];              // To store received OBD-II response
int received_string_pos;               // Current position in the response string
int jump_to_next_section;              // Flag to indicate end of response

void setup() {
  Serial.begin(9600);                  // Initialize Serial Monitor
  SerialBT.begin("ESP32_OBD_Client");  // Initialize ESP32 Bluetooth name
  Serial.println("OBD-II Scanner Initialized");

  // Attempt to connect to OBD-II Scanner
  String obdScannerName = "OnePlus Nord"; // Replace with your scanner's Bluetooth name
  if (SerialBT.connect(obdScannerName)) {
    Serial.println("Connected to OBD-II Scanner: " + obdScannerName);

    // Configure the ELM327 response format
    configureELM327();
  } else {
    Serial.println("Failed to connect to OBD-II Scanner.");
  }
}

void loop() {
  // Call each parameter retrieval function if connected
  if (SerialBT.connected()) {
    getRPM();
    getVehicleSpeed();
    getThrottlePosition();
    getEngineLoad();
    getFuelConsumption();
  } else {
    Serial.println("Lost connection to OBD-II Scanner. Reconnecting...");
    delay(5000);
    reconnectOBD();
  }
  delay(200); // Delay to prevent overwhelming the ELM327 device
}

// Function to configure ELM327 response format
void configureELM327() {
  sendATCommand("ATZ", "Restart the ELM327");       // Restart the ELM327
  sendATCommand("ATE0", "Turn off echo");           // Turn off echo
  sendATCommand("ATL1", "Enable line feed");        // Enable line feed
  sendATCommand("ATS0", "Remove spaces in messages"); // Remove spaces in received messages
  sendATCommand("ATSP0", "Auto-detect protocol");  // Auto-detect protocol
  sendATCommand("0100", "Get all supported PIDs"); // Get supported PIDs
  sendATCommand("ATDP", "Print protocol name");    // Print protocol name
}

// Function to send an AT command and wait for a response
void sendATCommand(const char* command, const char* description) {
  Serial.println(String("SEND: ") + command + " - " + description);
  SerialBT.println(command); // Send AT command to ELM327
  waitForGreaterThanSign();  // Wait for '>' response
}

// Function to wait for '>' character indicating end of ELM327 response
void waitForGreaterThanSign() {
  jump_to_next_section = 0;
  received_string_pos = 0;
  while (jump_to_next_section == 0) {
    if (SerialBT.available() > 0) {
      incomingByte = SerialBT.read();
      if (incomingByte == '>') {
        jump_to_next_section = 1; // End of response detected
      }
    }
  }
}

// Function to reconnect to OBD-II scanner
void reconnectOBD() {
  String obdScannerName = "OBD2"; // Replace with your scanner's Bluetooth name
  if (!SerialBT.connected()) {
    if (SerialBT.connect(obdScannerName)) {
      Serial.println("Reconnected to OBD-II Scanner: " + obdScannerName);
    } else {
      Serial.println("Reconnection failed. Retrying...");
    }
  }
}

// Function to retrieve RPM
void getRPM() {
  SerialBT.println("010C"); // PID for RPM
  retrieveOBDData();

  if (validateResponse("410C")) {
    unsigned long rpm = parseHexValue(4, 4) / 4;
    Serial.print("RPM: ");
    Serial.println(rpm);
  }
}

// Function to retrieve Vehicle Speed
void getVehicleSpeed() {
  SerialBT.println("010D"); // PID for Vehicle Speed
  retrieveOBDData();

  if (validateResponse("410D")) {
    unsigned long speed = parseHexValue(4, 2);
    Serial.print("Vehicle Speed (km/h): ");
    Serial.println(speed);
  }
}

// Function to retrieve Throttle Position
void getThrottlePosition() {
  SerialBT.println("0111"); // PID for Throttle Position
  retrieveOBDData();

  if (validateResponse("4111")) {
    unsigned long throttle = parseHexValue(4, 2) * 100 / 255;
    Serial.print("Throttle Position (%): ");
    Serial.println(throttle);
  }
}

// Function to retrieve Engine Load
void getEngineLoad() {
  SerialBT.println("0104"); // PID for Engine Load
  retrieveOBDData();

  if (validateResponse("4104")) {
    unsigned long load = parseHexValue(4, 2) * 100 / 255;
    Serial.print("Engine Load (%): ");
    Serial.println(load);
  }
}

// Function to retrieve Fuel Consumption
void getFuelConsumption() {
  SerialBT.println("015E"); // PID for Fuel Consumption (if supported)
  retrieveOBDData();

  if (validateResponse("415E")) {
    unsigned long fuelRate = parseHexValue(4, 4) / 20; // Fuel rate in liters/hour
    Serial.print("Fuel Consumption (L/h): ");
    Serial.println(fuelRate);
  }
}

// Helper function to retrieve data from ELM327
void retrieveOBDData() {
  jump_to_next_section = 0;
  received_string_pos = 0;
  while (jump_to_next_section == 0) {
    if (SerialBT.available() > 0) {
      incomingByte = SerialBT.read();
      received_string[received_string_pos] = incomingByte;
      received_string_pos++;

      if (incomingByte == '>') {
        jump_to_next_section = 1;
        received_string[received_string_pos] = 0; // Null-terminate string
      }
    }
  }
}

// Helper function to validate response
bool validateResponse(const char* expectedHeader) {
  return (strncmp(received_string, expectedHeader, strlen(expectedHeader)) == 0);
}

// Helper function to parse hex values
unsigned long parseHexValue(int startIndex, int length) {
  char hexString[9]; // Maximum 8 characters for 32-bit value + null terminator
  strncpy(hexString, &received_string[startIndex], length);
  hexString[length] = '\0';
  return strtoul(hexString, NULL, 16);
}
