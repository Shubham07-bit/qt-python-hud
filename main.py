import sys
import math
import threading
import time
from PySide6.QtCore import QObject, Slot, Property, Signal, QTimer
from PySide6.QtGui import QGuiApplication
from PySide6.QtQml import QQmlApplicationEngine
from pymavlink import mavutil

class Backend(QObject):
    messageChanged = Signal(str)
    headingChanged = Signal(float)
    pitchChanged = Signal(float)
    rollChanged = Signal(float)
    connectionStatusChanged = Signal(bool)

    def __init__(self):
        super().__init__()
        self._message = "Ready to connect. Choose connection type below."
        self._heading = 0.0
        self._pitch = 0.0
        self._roll = 0.0
        self._connection = None
        self._is_connected = False
        self._demo_mode = False
        
        # Setup timer for periodic heading updates
        self.timer = QTimer()
        self.timer.timeout.connect(self.update_heading)
        self.timer.start(100)  # Update every 100ms

    @Slot(str, int)
    def connectToDrone(self, address, port):
        """Connect to drone using specified address and port"""
        try:
            if self._connection:
                self._connection.close()
                self._connection = None
            
            connection_string = f"udp:{address}:{port}"
            self._message = f"Attempting to connect to {connection_string}..."
            self.messageChanged.emit(self._message)
            
            self._connection = mavutil.mavlink_connection(connection_string)
            self._connection.wait_heartbeat(timeout=5)
            
            self._is_connected = True
            self._demo_mode = False
            self._message = f"✅ Connected to drone via {connection_string}"
            self.messageChanged.emit(self._message)
            self.connectionStatusChanged.emit(self._is_connected)
            
        except Exception as e:
            self._is_connected = False
            self._connection = None
            self._message = f" Connection failed: {str(e)}"
            self.messageChanged.emit(self._message)
            self.connectionStatusChanged.emit(self._is_connected)

    @Slot(str, int)
    def connect_serial(self, port, baudrate):
        """Connect to drone via serial port with specified baudrate"""
        try:
            if self._connection:
                self._connection.close()
                self._connection = None
            
            
            self._message = f"Attempting serial connection to {port} at {baudrate} baud..."
            self.messageChanged.emit(self._message)
            
            self._connection = mavutil.mavlink_connection(port, baud=baudrate)
            self._connection.wait_heartbeat(timeout=10)  # Longer timeout for serial
            
            self._is_connected = True
            self._demo_mode = False
            self._message = f"✅ Serial connection established: {port} @ {baudrate} baud"
            self.messageChanged.emit(self._message)
            self.connectionStatusChanged.emit(self._is_connected)
            
        except Exception as e:
            self._is_connected = False
            self._connection = None
            self._message = f" Serial connection failed: {str(e)}"
            self.messageChanged.emit(self._message)
            self.connectionStatusChanged.emit(self._is_connected)

    @Slot()
    def start_demo_mode(self):
        """Start demo mode with simulated heading"""
        if self._connection:
            self._connection.close()
            self._connection = None
        
        self._is_connected = False
        self._demo_mode = True
        self._message = "🎮 Demo mode active - simulated heading data"
        self.messageChanged.emit(self._message)
        self.connectionStatusChanged.emit(self._is_connected)

    @Slot()
    def disconnect(self):
        """Disconnect from drone"""
        if self._connection:
            self._connection.close()
            self._connection = None
        
        self._is_connected = False
        self._demo_mode = False
        self._heading = 0.0
        self._pitch = 0.0
        self._roll = 0.0
        self._message = "Disconnected from drone"
        self.messageChanged.emit(self._message)
        self.connectionStatusChanged.emit(self._is_connected)
        self.headingChanged.emit(self._heading)
        self.pitchChanged.emit(self._pitch)
        self.rollChanged.emit(self._roll)

    def update_heading(self):
        """Update heading from MAVLink or demo data"""
        try:
            if self._connection and self._is_connected:
                # Try to get ATTITUDE message for yaw (heading), pitch, and roll
                msg = self._connection.recv_match(type='ATTITUDE', blocking=False)
                if msg:
                    # Convert yaw from radians to degrees (0-360)
                    heading_rad = msg.yaw
                    heading_deg = math.degrees(heading_rad)
                    if heading_deg < 0:
                        heading_deg += 360
                    
                    # Convert pitch and roll from radians to degrees
                    pitch_deg = math.degrees(msg.pitch)
                    roll_deg = math.degrees(msg.roll)
                    
                    # Update values if changed
                    if abs(self._heading - heading_deg) > 0.1:
                        self._heading = heading_deg
                        self.headingChanged.emit(self._heading)
                    
                    if abs(self._pitch - pitch_deg) > 0.1:
                        self._pitch = pitch_deg
                        self.pitchChanged.emit(self._pitch)
                    
                    if abs(self._roll - roll_deg) > 0.1:
                        self._roll = roll_deg
                        self.rollChanged.emit(self._roll)
                        
            elif self._demo_mode:
                # Demo mode - simulate rotating heading and oscillating pitch/roll
                self._heading = (self._heading + 1) % 360
                self._pitch = 10 * math.sin(self._heading * math.pi / 180)
                self._roll = 15 * math.cos(self._heading * math.pi / 90)
                
                self.headingChanged.emit(self._heading)
                self.pitchChanged.emit(self._pitch)
                self.rollChanged.emit(self._roll)
                
        except Exception as e:
            if self._demo_mode:
                # Demo mode fallback
                self._heading = (self._heading + 0.5) % 360
                self._pitch = 5 * math.sin(self._heading * math.pi / 180)
                self._roll = 8 * math.cos(self._heading * math.pi / 90)
                
                self.headingChanged.emit(self._heading)
                self.pitchChanged.emit(self._pitch)
                self.rollChanged.emit(self._roll)

    @Property(bool, notify=connectionStatusChanged)
    def isConnected(self):
        return self._is_connected

    @Property(str, notify=messageChanged)
    def message(self):
        return self._message

    @Property(float, notify=headingChanged)
    def heading(self):
        return self._heading

    @Property(float, notify=pitchChanged)
    def pitch(self):
        return self._pitch

    @Property(float, notify=rollChanged)
    def roll(self):
        return self._roll

    @Slot(str)
    def updateMessage(self, new_msg):
        self._message = new_msg
        self.messageChanged.emit(self._message)

if __name__ == "__main__":
    app = QGuiApplication(sys.argv)
    engine = QQmlApplicationEngine()

    backend = Backend()
    engine.rootContext().setContextProperty("backend", backend)

    engine.load("main.qml")
    if not engine.rootObjects():
        sys.exit(-1)
    sys.exit(app.exec())
