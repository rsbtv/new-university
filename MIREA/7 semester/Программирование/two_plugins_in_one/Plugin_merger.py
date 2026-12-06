
from qgis.PyQt.QtCore import QSettings, QTranslator, QCoreApplication
from qgis.PyQt.QtGui import QIcon
from PyQt5.QtWidgets import QApplication, QWidget, QVBoxLayout, \
    QSpinBox, QLabel, QComboBox, QPushButton
from qgis.PyQt.QtWidgets import QAction
# Initialize Qt resources from file resources.py
from .resources import *
# Import the code for the dialog
from .Plugin_merger_dialog import MergedPluginDialog
import os.path
from .geit_plugin import *
from .set_style import *
class MergedPlugin(QWidget):
    def __init__(self, iface):
        super().__init__()
        self.iface = iface
        self.actions = []
        self.menu = self.tr(u'&Change Style')
        self.toolbar = self.iface.addToolBar(u'SetStyles')
        self.toolbar.setObjectName(u'SetStyles')

    def tr(self, message):
        return QCoreApplication.translate('MergedPlugin', message)


    def add_action(
        self,
        icon_path,
        text,
        callback,
        enabled_flag=True,
        add_to_menu=True,
        add_to_toolbar=True,
        status_tip=None,
        whats_this=None,
        parent=None):

        icon = QIcon(icon_path)
        action = QAction(icon, text, parent)
        action.triggered.connect(callback)
        action.setEnabled(enabled_flag)

        if status_tip is not None:
            action.setStatusTip(status_tip)

        if whats_this is not None:
            action.setWhatsThis(whats_this)

        if add_to_toolbar:
            # Adds plugin icon to Plugins toolbar
            self.iface.addToolBarIcon(action)

        if add_to_menu:
            self.iface.addPluginToMenu(
                self.menu,
                action)

        self.actions.append(action)

        return action

    def initGui(self):
        icon_path = ':/plugins/Plugin_merger/icon.png'
        self.add_action(
            icon_path,
            text=self.tr(u'Plugin 2 in 1'),
            callback=self.run,
            parent=self.iface.mainWindow())
        self.vector_layers = []
        self.setWindowTitle("Выбор плагина")
        layout = QVBoxLayout()

        button1 = QPushButton("Запустить плагин редактирования стилей")
        button1.clicked.connect(self.run_plugin_1)
        layout.addWidget(button1)

        button2 = QPushButton("Запустить плагин редактирования координат объектов")
        button2.clicked.connect(self.run_plugin_2)
        layout.addWidget(button2)

        self.setLayout(layout)


    def unload(self):
        """Removes the plugin menu item and icon from QGIS GUI."""
        for action in self.actions:
            self.iface.removePluginMenu(
                self.tr(u'&TwoPluginsInOne'),
                action)
            self.iface.removeToolBarIcon(action)


    def run(self):
        # Добавьте здесь код для запуска функционала Плагина 1
        self.show()
    def run_plugin_1(self):
        self.plugin_widget = PluginStyles(self.iface)
        self.plugin_widget.run()

    def run_plugin_2(self):
        self.plugin_widget1 = SuperDuperPointMover(self.iface)
        self.plugin_widget1.run()