import bluetooth
import time

# Bluetooth server settings
server_name = "ESP32_OBD_Client"  # The ESP32 device name will match this
obd_commands = {
    "ATZ": "OK",  # Restart the ELM327
    "ATE0": "OK",  # Turn off echo
    "ATL1": "OK",  # Enable line feed
    "ATS0": "OK",  # Remove spaces in messages
    "ATSP0": "OK",  # Auto-detect protocol
    "0100": "4100",  # Get all supported PIDs
    "ATDP": "OBD-II",  # Print protocol name
    "010C": "410C0000",  # RPM response (example)
    "010D": "410D007F",  # Vehicle Speed response (example)
    "0111": "41110000",  # Throttle Position response (example)
    "0104": "41040000",  # Engine Load response (example)
    "015E": "415E0000",  # Fuel Consumption response (example)
}

# Function to handle incoming requests
def handle_request(client_sock, data):
    command = data.strip().decode('utf-8')
    print(f"Received command: {command}")

    # Respond according to the command
    if command in obd_commands:
        response = obd_commands[command]
        print(f"Responding with: {response}")
        client_sock.send(response.encode())
    else:
        print("Unknown command.")
        client_sock.send("ERROR".encode())

# Main Bluetooth server function
def start_bluetooth_server():
    # Create a Bluetooth socket
    server_sock = bluetooth.BluetoothSocket(bluetooth.RFCOMM)

    # Bind the socket to the specified port
    server_sock.bind(("", bluetooth.PORT_ANY))
    server_sock.listen(1)
    print("Waiting for connection...")

    # Accept an incoming connection from the ESP32
    client_sock, client_info = server_sock.accept()
    print(f"Accepted connection from {client_info}")

    try:
        while True:
            data = client_sock.recv(1024)
            if data:
                handle_request(client_sock, data)
            time.sleep(0.1)
    except KeyboardInterrupt:
        print("Server is shutting down.")
    finally:
        client_sock.close()
        server_sock.close()

if __name__ == "__main__":
    start_bluetooth_server()
