import os
import queue
import sys
import time
from pathlib import Path

if not getattr(sys, "frozen", False):
    project_root = Path(__file__).resolve().parents[2]
    build_lib = project_root / "build" / "src" / "cpp"
    dist_lib = project_root / "dist" / "lib"
    if build_lib.exists():
        sys.path.insert(0, str(build_lib))
    elif dist_lib.exists():
        sys.path.insert(0, str(dist_lib))

import engine_module
from PyQt5 import sip
from PyQt5.QtCore import Qt, QThread
from PyQt5.QtWidgets import QApplication, QMainWindow
from PyQt5.QtX11Extras import QX11Info
from ui import Ui_MainWindow


class Backend(QThread):
    def __init__(self, w_id):
        super().__init__()
        self.dataObjects = engine_module.DataObjects()
        self.vulkan_backend = engine_module.VulkanBackend(self.dataObjects)
        self.vulkan_backend.init(display_handler, w_id)
        self.vulkan_backend.info()
        self.signal = queue.Queue()

    def run(self):
        while not self.isInterruptionRequested():
            try:
                self.signal.get_nowait()
                self.dataObjects.setResizeSignal(True)
            except queue.Empty:
                pass
            self.vulkan_backend.Run()


class AppWindow(QMainWindow):
    def __init__(self, display_handler, app):
        super().__init__()
        self.ui = Ui_MainWindow()
        self.ui.setupUi(self)
        self.counter = 0
        # Connect Sidebar UI Actions
        self.ui.addButton.clicked.connect(self.add_value)
        self.ui.removeButton.clicked.connect(self.remove_value)
        self.ui.clearButton.clicked.connect(self.clear_values)
        self.ui.valueInput.returnPressed.connect(self.add_value)
        # 1. Force the canvas widget to allocate native OS structures
        self.ui.frame.setAttribute(Qt.WA_NativeWindow, True)

        # 2. You MUST display the window, or winId() will return a dummy/null value
        self.show()
        self.win_id = int(self.ui.frame.winId())

        print("\n" + "=" * 40)
        print(f" SUCCESS: Native Canvas Window ID -> {self.win_id}")
        print("=" * 40 + "\n")

        # 4. PASS 'self.win_id' DIRECTLY TO YOUR DRAWING ENGINE HERE
        # Initialize the C++ Vulkan Backend
        self.backend = Backend(w_id=self.win_id)
        self.backend.start()
        print("Vulkan Engine Initialized Successfully!")
        # Start the render loop using QTimer (~60 FPS)

    def resizeEvent(self, event) -> None:
        super().resizeEvent(event)
        if self.counter == 0:
            self.counter = 1
        else:
            self.backend.signal.put(1)

    def add_value(self):
        name = self.ui.valueInput.text().strip()
        val = self.ui.numberInput.value()
        if not name:
            name = f"Item {self.ui.valuesListWidget.count() + 1}"
        item_text = f"{name}: {val:.2f}"
        self.ui.valuesListWidget.addItem(item_text)
        self.ui.valueInput.clear()

    def remove_value(self):
        selected_items = self.ui.valuesListWidget.selectedItems()
        if not selected_items:
            # If no item is selected, remove the last item
            count = self.ui.valuesListWidget.count()
            if count > 0:
                self.ui.valuesListWidget.takeItem(count - 1)
        else:
            for item in selected_items:
                self.ui.valuesListWidget.takeItem(self.ui.valuesListWidget.row(item))

    def clear_values(self):
        self.ui.valuesListWidget.clear()

    def closeEvent(self, event) -> None:
        self.backend.requestInterruption()
        self.backend.wait()
        event.accept()


if __name__ == "__main__":
    app = QApplication(sys.argv)

    display_handler = int(sip.unwrapinstance(QX11Info.display()))
    print(f"Vulkan Ready X11 Display Pointer (dpy): {display_handler}")

    window = AppWindow(display_handler, app)

    sys.exit(app.exec_())
