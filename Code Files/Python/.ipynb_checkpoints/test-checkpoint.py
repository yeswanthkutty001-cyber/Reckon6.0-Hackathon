import serial

port = "COM6"  # Replace with your Bluetooth COM port
baud_rate = 9600

ser = serial.Serial(port, baud_rate)
ser.write(b'Hello ESP32')
response = ser.readline()
print(response.decode())
