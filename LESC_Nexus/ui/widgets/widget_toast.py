from PySide6.QtCore import Qt,QTimer
from PySide6.QtWidgets import(
    QLabel,
)

class Widget_toast(QLabel):
    def __init__(self, parent = None):
        super().__init__(parent)

        self.hide()
        self.setAlignment(Qt.AlignCenter)

        self.setMinimumWidth(200)
        self.setMinimumHeight(40)
        self.setStyleSheet("""
            QLabel{
                background-color:#323232;
                color:white;
                border-radius:8px;
                padding:10px;
                font-size:10pt;
            }
        """)

        self.timer = QTimer(self)
        self.timer.setSingleShot(True)
        self.timer.timeout.connect(self.hide)

    def show_message(self, text, level="info", duration=3000):
        color = {
            "info": "#323232",
            "success": "#2E7D32",
            "warning": "#F57C00",
            "error": "#C62828",
        }

        self.setStyleSheet(f"""
            QLabel{{
                background-color:{color[level]};
                color:white;
                border-radius:8px;
                padding:10px;
                font-size:10pt;
                }}
            """)

        self.setText(text)

        self.adjustSize()

        self.move(100, 100)

        self.show()
        self.raise_()
        self.timer.start(duration)