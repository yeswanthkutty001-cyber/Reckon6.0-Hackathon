#include <SPI.h>
#include <mcp2515.h>

struct can_frame canMsg;
MCP2515 mcp2515(10);  // Change to (9) if using CS on pin 9

void setup() {
    Serial.begin(115200);
    SPI.begin();

    if (mcp2515.reset() != MCP2515::ERROR_OK) {
        Serial.println("MCP2515 Reset Failed!");
        while (1);
    }
    if (mcp2515.setBitrate(CAN_500KBPS, MCP_8MHZ) != MCP2515::ERROR_OK) {
        Serial.println("MCP2515 Bitrate Set Failed!");
        while (1);
    }
    if (mcp2515.setNormalMode() != MCP2515::ERROR_OK) {
        Serial.println("MCP2515 Normal Mode Failed!");
        while (1);
    }

    Serial.println("Sender ready...");
}

void loop() {
    canMsg.can_id  = 0x100;  // Message ID
    canMsg.can_dlc = 5;      // Data length (bytes)
    canMsg.data[0] = 'H';
    canMsg.data[1] = 'e';
    canMsg.data[2] = 'l';
    canMsg.data[3] = 'l';
    canMsg.data[4] = 'o';

    if (mcp2515.sendMessage(&canMsg) == MCP2515::ERROR_OK) {
        Serial.println("Message Sent: Hello");
    } else {
        Serial.println("Error Sending Message");
    }

    delay(1000);  // Send every second
}
