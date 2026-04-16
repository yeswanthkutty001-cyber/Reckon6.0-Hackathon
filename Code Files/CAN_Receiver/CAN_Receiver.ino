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

    Serial.println("Receiver ready...");
}

void loop() {
    if (mcp2515.readMessage(&canMsg) == MCP2515::ERROR_OK) {
        Serial.print("Received: ");

        for (int i = 0; i < canMsg.can_dlc; i++) {
            Serial.print((char)canMsg.data[i]);  // Print as characters
        }
        Serial.println();

        // Debugging: Print raw HEX values
        Serial.print("HEX Data: ");
        for (int i = 0; i < canMsg.can_dlc; i++) {
            Serial.print(canMsg.data[i], HEX);
            Serial.print(" ");
        }
        Serial.println();
    }
}
