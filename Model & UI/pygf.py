import sys
from PyQt5.QtWidgets import QApplication, QWidget, QPushButton

class MyApp(QWidget):
    def __init__(self):
        super().__init__()
        
        # Window settings
        self.setWindowTitle("PyQt Simple Window")
        self.setGeometry(100, 100, 400, 300)
        
        # Button
        self.button = QPushButton('Click Me', self)
        self.button.setGeometry(150, 100, 100, 50)
        self.button.clicked.connect(self.on_button_click)

    def on_button_click(self):
        print("Button clicked!")

# Main function
def main():
    app = QApplication(sys.argv)
    window = MyApp()
    window.show()
    sys.exit(app.exec_())

if __name__ == "__main__":
    main()
