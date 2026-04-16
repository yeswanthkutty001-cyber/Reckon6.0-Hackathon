#include <SPI.h>
#include <mcp2515.h>

struct can_frame read_can_msg;
struct can_frame write_can_msg;
MCP2515 mcp2515(10);

void setup() {
  Serial.begin(9600);

  mcp2515.reset();
  mcp2515.setBitrate(CAN_500KBPS, MCP_8MHZ);
  mcp2515.setNormalMode();

  Serial.println("CAN Bus Demo Started...");
}

void loop() {
  // Simulate reading potentiometer value
  int potent_rpm = analogRead(A0) / 10;  
  Serial.print("Potentiometer RPM Value: ");
  Serial.println(potent_rpm);

  // Simulate receiving a CAN message (workaround for demo)
  read_can_msg.can_id = 1000;  // Simulated CAN ID
  read_can_msg.can_dlc = 8;
  read_can_msg.data[0] = 1;
  read_can_msg.data[1] = 2;
  read_can_msg.data[2] = random(0, 15);  // Randomized parameter ID (0 or 12)

  unsigned char p_id = read_can_msg.data[2];  // Extract simulated ID
  Serial.print("Received Simulated CAN Message with p_id: ");
  Serial.println(p_id);

  switch (p_id) {
    case 0:
      Serial.println("Sending Response for p_id = 0...");
      write_can_msg.can_id  = 2024;
      write_can_msg.can_dlc = 8;
      write_can_msg.data[0] = 6;
      write_can_msg.data[1] = 65;
      write_can_msg.data[2] = 0;            
      write_can_msg.data[3] = 255;
      write_can_msg.data[4] = 255;
      write_can_msg.data[5] = 255;
      write_can_msg.data[6] = 255;
      write_can_msg.data[7] = 170;
      break;

    case 12:
      Serial.println("Sending Response for p_id = 12...");
      write_can_msg.can_id  = 2024;
      write_can_msg.can_dlc = 8;
      write_can_msg.data[0] = 4;
      write_can_msg.data[1] = 65;
      write_can_msg.data[2] = 12;
      write_can_msg.data[3] = potent_rpm;
      write_can_msg.data[4] = 0;
      write_can_msg.data[5] = 170;
      write_can_msg.data[6] = 170;
      write_can_msg.data[7] = 170;
      break;

    default:
      Serial.println("No action required for this p_id.");
      return;
  }

  // Simulated CAN message send
  Serial.print("Sending CAN Message with ID: ");
  Serial.println(write_can_msg.can_id);
  Serial.print("Data: ");
  for (int i = 0; i < write_can_msg.can_dlc; i++) {
    Serial.print(write_can_msg.data[i]);
    Serial.print(" ");
  }
  Serial.println("\n");

  delay(5000);  // Simulate periodic CAN message processing
}
