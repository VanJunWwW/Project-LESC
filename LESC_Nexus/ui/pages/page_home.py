from PySide6.QtWidgets import QWidget
from PySide6.QtWidgets import QLabel
from PySide6.QtWidgets import QVBoxLayout
from PySide6.QtCore import Qt


class Page_home(QWidget):

    def __init__(self):
        super().__init__()

        layout = QVBoxLayout(self)

        title = QLabel("欢迎使用 LESC-Nexus！欢迎后续的LIMITI电路组和其他组成员继续这个项目！\n虽然目前这个上位机还很不完善，但最终有一天我们一定能做出一个能对标VESC的电调和上位机！\n——[26RC]VanJunWwW")
        title.setAlignment(Qt.AlignCenter)

        layout.addWidget(title)