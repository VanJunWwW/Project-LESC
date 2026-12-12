from PySide6.QtWidgets import(
    QWidget,
    QLabel,
    QHBoxLayout,
    QPushButton,
)
from PySide6.QtCore import Qt
from PySide6.QtGui import QPixmap

class widget_topbar(QWidget):
    def __init__(self):
        super().__init__()

        layout = QHBoxLayout(self)

        self.title = QLabel("文件")
        self.status = QLabel("帮助")

        layout.addWidget(self.title)
        layout.addStretch()
        layout.addWidget(self.status)

        # 视觉稍微好看一点
        self.setStyleSheet("""
            QWidget {
                background-color: #404040;
                color: white;
                padding: 6px;
                font-size: 10px;
            }
        """)