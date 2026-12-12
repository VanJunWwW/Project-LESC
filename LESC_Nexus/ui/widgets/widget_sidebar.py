from PySide6.QtWidgets import(
    QWidget,
    QLabel,
    QVBoxLayout,
    QListWidget,
)
from PySide6.QtCore import Qt
from PySide6.QtGui import QPixmap


class widget_sidebar(QWidget):
    def __init__(self):
        super().__init__()
        self.setObjectName("sidebar_Left")
        self.setFixedWidth(280)

        layout = QVBoxLayout(self)
        self.top_widget = QWidget()
        self.top_layout = QVBoxLayout(self.top_widget)
        self.bottom_widget = QWidget()
        self.bottom_layout = QVBoxLayout(self.bottom_widget)

        layout.addWidget(self.top_widget,1)
        layout.addStretch()
        layout.addWidget(self.bottom_widget)
        

        # logo
        self.logo = QLabel()
        self.logo.setAlignment(Qt.AlignCenter)
        pixmap = QPixmap("resources/pictures/sidebar_logo.png")
        pixmap = pixmap.scaled(280, 280, Qt.KeepAspectRatio, Qt.SmoothTransformation)
        self.logo.setPixmap(pixmap)
        self.top_layout.addWidget(self.logo)

        # navigation list
        self.navigation = QListWidget()
        self.navigation.addItems([
            "软件说明",
            "设备连接",
            "实时数据",
            "声音设置",
            "Page 5",
            "Page 6",
            "Page 7",
            "Page 8",
            "Page 9",
            "Page 10",
            "Page 11",
            "Page 12",
            "Page 13",
            "Page 14",
            "Page 15",
            "Page 16",
            "Page 17",
            "Page 18",
            "Page 19",
            "FOC零基础入门教学",
        ])
        self.top_layout.addWidget(self.navigation)
        
        # Device
        self.system_title = QLabel("系统状态")
        self.system_title.setAlignment(Qt.AlignCenter)
        self.bottom_layout.addWidget(self.system_title)

        self.faultslist = QListWidget()
        self.faultslist.addItems([
            "Fault 1",
            "Fault 2",
            "Fault 3",
        ])
        self.bottom_layout.addWidget(self.faultslist)