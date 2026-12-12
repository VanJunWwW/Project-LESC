from PySide6.QtWidgets import (
    QWidget,
    QLabel,
    QPushButton,
    QComboBox,
    QVBoxLayout,
    QHBoxLayout,
)

from communication.serial_manager import SerialManager
from PySide6.QtCore import Qt
from PySide6.QtCore import QTimer


class Page_communication(QWidget):
    def __init__(self):
        super().__init__()

        self.serial_manager = SerialManager()
        self.Page_communication_ui()
        
        self.timer = QTimer()
        self.timer.timeout.connect(self.refresh_ports)
        self.timer.start(500)

    # UI setup
    def Page_communication_ui(self):
        layout = QVBoxLayout(self)

        port_label = QLabel("COM Port:")
        layout.addWidget(port_label)

        self.port_combo = QComboBox()
        layout.addWidget(self.port_combo)

        button_layout = QHBoxLayout()
        self.connect_button = QPushButton("Connect")
        self.connect_button.clicked.connect(self.port_connect_ui)

        self.disconnect_button = QPushButton("Disconnect")
        self.disconnect_button.clicked.connect(self.port_disconnect_ui)
        button_layout.addWidget(self.connect_button)
        button_layout.addWidget(self.disconnect_button)
        layout.addLayout(button_layout)

        status_title = QLabel("Status")
        layout.addWidget(status_title)

        self.status_label = QLabel("Disconnected")
        layout.addWidget(self.status_label)

        layout.addStretch()
        self.disconnect_button.setEnabled(False)

    # Other functions
    def port_connect_ui(self):
        port = self.port_combo.currentText()
        if port == "":
            self.status_label.setText("未选择串口")
            return
        connected = self.serial_manager.port_connect(port)
        if connected:
            self.status_label.setText(f"Connected to {port}")
            self.connect_button.setEnabled(False)
            self.disconnect_button.setEnabled(True)
        else:
            self.status_label.setText(f"Failed to connect to {port}")

    def port_disconnect_ui(self):
        self.serial_manager.port_disconnect()
        self.status_label.setText("已断开连接")
        self.connect_button.setEnabled(True)
        self.disconnect_button.setEnabled(False)

    def refresh_ports(self):
        ports = self.serial_manager.port_scan()

        current_ports = [
            self.port_combo.itemText(i)
            for i in range(self.port_combo.count())
        ]

        if ports != current_ports:
            current = self.port_combo.currentText()

            self.port_combo.clear()
            self.port_combo.addItems(ports)

            index = self.port_combo.findText(current)
            if index != -1:
                self.port_combo.setCurrentIndex(index)