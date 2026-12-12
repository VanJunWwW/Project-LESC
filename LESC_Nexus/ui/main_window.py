from PySide6.QtWidgets import(
    QWidget,
    QLabel,
    QPushButton,
    QComboBox,
    QHBoxLayout,
    QVBoxLayout,
    QListWidget,
    QStackedWidget,
)
from PySide6.QtCore import QTimer
from communication.serial_manager import SerialManager

from ui.pages.page_home import Page_home
from ui.pages.page_communication import Page_communication
from ui.pages.page_foclearning import Page_foclearning

# Widgets
from ui.widgets.widget_topbar import widget_topbar
from ui.widgets.widget_sidebar import widget_sidebar
from ui.widgets.widget_toast import Widget_toast

    
class MainWindow(QWidget):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("LESC-Nexus")
        self.resize(1920, 1080)

        main_layout = QHBoxLayout(self)

        # Left sidebar
        self.sidebar = widget_sidebar()
        main_layout.addWidget(self.sidebar)

        self.toast = Widget_toast(self)
        self.toast.show_message(
        "Welcome to LESC-Nexus!",
        "success"
        )

        # Home Page
        self.pages = QStackedWidget()
        self.home_page = Page_home()
        self.pages.addWidget(self.home_page)

        # Communication Page
        self.communication_page = Page_communication()
        self.pages.addWidget(self.communication_page)

        # FOC Learning Page
        self.foc_learning_page = Page_foclearning()  # Placeholder for the FOC learning page
        self.pages.addWidget(self.foc_learning_page)

        #------------------------------------------------------------
        main_layout.addWidget(self.pages)
        
        self.sidebar.navigation.currentRowChanged.connect(self.pages.setCurrentIndex)

        self.serial_manager = SerialManager()