#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h>

// WiFi credentials
const char* ssid = "";
const char* password = "";

// Astra DB details
const char* astra_db_id = "";
const char* astra_db_region = "eu-west-1";
const char* astra_db_keyspace = "ecu";
const char* astra_db_table = "vehicle_telemetry";
const char* astra_db_token = ""; // Replace with actual token

// API URL for inserting data
String api_url = "https://" + String(astra_db_id) + "-" + String(astra_db_region) +
                 ".apps.astra.datastax.com/api/rest/v2/keyspaces/" +
                 String(astra_db_keyspace) + "/" + String(astra_db_table);

// Potentiometer pins
const int accelPedalPin = 34;  // Accelerator pedal (Throttle)
const int brakePedalPin = 35;  // Brake pedal

// Vehicle ID
const char* vehicle_id = "ABC123";

// Function to generate random float values within a range
float randomFloat(float minVal, float maxVal) {
    return minVal + ((float)rand() / RAND_MAX) * (maxVal - minVal);
}

// Read accelerator pedal (Throttle: 0 to 1)
float readThrottle() {
    int potValue = analogRead(accelPedalPin);
    float throttle = (float)potValue / 4095.0; // Normalize to range 0.0 - 1.0
    Serial.printf("[INPUT] Accelerator Pedal (Raw: %d) -> Throttle: %.2f\n", potValue, throttle);
    return throttle;
}

// Read brake pedal (Brake Pressure: 0 to 1)
float readBrake() {
    int potValue = analogRead(brakePedalPin);
    float brakePressure = (float)potValue / 4095.0; // Normalize to range 0.0 - 1.0
    Serial.printf("[INPUT] Brake Pedal (Raw: %d) -> Brake Pressure: %.2f\n", potValue, brakePressure);
    return brakePressure;
}

// Function to get current timestamp in ISO 8601 format
String getISO8601Timestamp() {
    time_t now = time(nullptr);
    struct tm timeInfo;
    gmtime_r(&now, &timeInfo);
    char buffer[30];
    strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%SZ", &timeInfo);
    return String(buffer);
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    // Connect to WiFi
    Serial.print("Connecting to WiFi...");
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nConnected to WiFi!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    // Initialize random seed
    randomSeed(analogRead(0));

    // Configure NTP (to get real current time)
    configTime(0, 0, "pool.ntp.org", "time.nist.gov");

    // Wait for time to be set
    Serial.print("Waiting for NTP time sync");
    time_t now = time(nullptr);
    while (now < 8 * 3600 * 2) { // roughly check if time is valid
        delay(500);
        Serial.print(".");
        now = time(nullptr);
    }
    Serial.println("\nTime synchronized!");
}

void sendDataToAstraDB() {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        http.begin(api_url);
        http.addHeader("Content-Type", "application/json");
        http.addHeader("x-cassandra-token", astra_db_token);

        // Read accelerator and brake input
        float throttle = readThrottle();
        float brake = readBrake();

        // Simulating sending throttle & brake values via CAN Bus
        uint8_t throttle_byte = (uint8_t)(throttle * 255);
        uint8_t brake_byte = (uint8_t)(brake * 255);
        Serial.printf("[CAN TX] Sending Throttle: %.2f -> %d (uint8_t)\n", throttle, throttle_byte);
        Serial.printf("[CAN TX] Sending Brake Pressure: %.2f -> %d (uint8_t)\n", brake, brake_byte);

        // Simulating receiving ECU output from CAN Bus
        Serial.println("[CAN RX] Receiving ECU Data from Arduino...");
        float received_speed = randomFloat(0, 120) * throttle * (1 - brake);
        float received_rpm = randomFloat(800, 4000) * throttle * (1 - brake);
        float received_acceleration = (randomFloat(-5, 5) * throttle) - (randomFloat(0, 5) * brake);
        float received_g_force = randomFloat(0, 5) * throttle;
        float received_brake_pressure = brake;
        float received_steering_angle = randomFloat(-45, 45);
        float received_latitude = randomFloat(6.0, 37.0);
        float received_longitude = randomFloat(68.0, 97.0);

        // Converting received CAN data back to float
        Serial.printf("[CAN RX] Speed: %d (uint8_t) -> %.2f (float)\n", (uint8_t)(received_speed), received_speed);
        Serial.printf("[CAN RX] RPM: %d (uint8_t) -> %.2f (float)\n", (uint8_t)(received_rpm), received_rpm);
        Serial.printf("[CAN RX] Throttle: %d (uint8_t) -> %.2f (float)\n", (uint8_t)(throttle * 255), throttle);
        Serial.printf("[CAN RX] G-Force: %d (uint8_t) -> %.2f (float)\n", (uint8_t)(received_g_force * 255), received_g_force);
        Serial.printf("[CAN RX] Acceleration: %d (uint8_t) -> %.2f (float)\n", (uint8_t)(received_acceleration * 255), received_acceleration);
        Serial.printf("[CAN RX] Brake Pressure: %d (uint8_t) -> %.2f (float)\n", (uint8_t)(received_brake_pressure * 255), received_brake_pressure);
        Serial.printf("[CAN RX] Steering Angle: %d (uint8_t) -> %.2f (float)\n", (uint8_t)(received_steering_angle * 255), received_steering_angle);
        Serial.printf("[CAN RX] Latitude: %.6f\n", received_latitude);
        Serial.printf("[CAN RX] Longitude: %.6f\n", received_longitude);

        // Prepare JSON payload
        StaticJsonDocument<512> jsonDoc;
        jsonDoc["vehicle_id"] = vehicle_id;
        jsonDoc["timestamp"] = getISO8601Timestamp();
        jsonDoc["speed"] = received_speed;
        jsonDoc["rpm"] = received_rpm;
        jsonDoc["throttle"] = throttle;
        jsonDoc["g_force"] = received_g_force;
        jsonDoc["acceleration"] = received_acceleration;
        jsonDoc["brake_pressure"] = received_brake_pressure;
        jsonDoc["steering_angle"] = received_steering_angle;
        jsonDoc["latitude"] = received_latitude;
        jsonDoc["longitude"] = received_longitude;

        String jsonString;
        serializeJson(jsonDoc, jsonString);

        Serial.println("\n[DB] Sending data to Astra DB...");
        Serial.println(jsonString);

        int httpResponseCode = http.POST(jsonString);

        if (httpResponseCode > 0) {
            Serial.print("HTTP Response Code: ");
            Serial.println(httpResponseCode);
            String response = http.getString();
            Serial.println("Response:");
            Serial.println(response);
        } else {
            Serial.print("Error on HTTP request: ");
            Serial.println(httpResponseCode);
        }

        http.end();
    } else {
        Serial.println("WiFi not connected!");
    }
}

void loop() {
    sendDataToAstraDB();
    delay(5000); // Send data every 5 seconds
}
