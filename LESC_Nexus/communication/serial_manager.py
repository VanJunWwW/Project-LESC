import serial
import serial.tools.list_ports
from PySide6.QtCore import(
    QTimer,
    QThread,
    Signal,
)

class SerialManager:
    def __init__(self):
        self.serial_port = None
        self.port_name = None

    def port_scan(self):
        ports = serial.tools.list_ports.comports()
        result = []
        for port in ports:
            if port.device.startswith("/dev/ttyACM") or port.device.startswith("/dev/ttyUSB") or port.device.startswith("COM"):
                result.append(port.device)
        return result
    
    def is_connected(self):
        return self.serial_port is not None and self.serial_port.is_open

    def port_connect(self, port_name):
        if self.is_connected():
            return True  # Already connected to a port
        try:
            self.serial_port = serial.Serial(
                port = port_name,
                baudrate = 115200,
                timeout = 0.02
            )
            self.port_name = port_name
            return True
        except serial.SerialException as e:
            print(e)
            return False
        
    def port_disconnect(self):
        if self.is_connected():
            self.serial_port.close()
            self.serial_port = None
            self.port_name = None
            return True
        return False