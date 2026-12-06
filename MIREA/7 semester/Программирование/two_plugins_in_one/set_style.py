from qgis.PyQt.QtCore import QSettings, QTranslator, QCoreApplication, Qt
from qgis.PyQt.QtGui import QIcon, QColor
from qgis.PyQt.QtWidgets import QAction
# Initialize Qt resources from file resources.py
from .resources import *

# Import the code for the DockWidget
from .set_style_dockwidget import SetStylesWidget
import os.path
import sys

from PyQt5.QtWidgets import QSizePolicy, QVBoxLayout, QMessageBox
from PyQt5 import QtGui
from qgis.core import QgsProject, QgsExpression, QgsFeatureRequest, QgsMapLayer, QgsVectorLayer, QgsWkbTypes, QgsSymbol, \
    QgsSimpleMarkerSymbolLayer, QgsRendererCategory, QgsMarkerSymbol, QgsLineSymbol, QgsFillSymbol
from PyQt5.QtWidgets import QApplication, QWidget, QVBoxLayout, QHBoxLayout, QListWidget, QListWidgetItem, QLineEdit, \
    QSpinBox, QLabel, QComboBox, QPushButton

class PluginStyles(QWidget):
    def __init__(self, iface):
        super().__init__()
        self.iface = iface
        self.actions = []
        self.vector_layers = []

        self.init_gui()

    def init_gui(self):
        self.setGeometry(100, 100, 400, 300)
        self.setWindowTitle('Set Styles App')

        self.list_widget = QListWidget(self)
        self.layout = QVBoxLayout(self)
        self.layout.addWidget(self.list_widget)

        self.comboBox = QComboBox(self)
        self.comboBox.currentIndexChanged.connect(self.chooseIndex)
        self.layout.addWidget(self.comboBox)

        self.label_2 = QLabel(self)
        self.layout.addWidget(self.label_2)

        self.pushButton = QPushButton('Обновить', self)
        self.pushButton.clicked.connect(self.set_update)
        self.layout.addWidget(self.pushButton)

        self.setLayout(self.layout)
        self.show()

    def add_item_inlist(self, pr, flg, value, idx):
        item1 = QListWidgetItem()
        layout1 = QHBoxLayout()
        label1 = QLabel(pr)
        
        layout1.addWidget(label1)
        if flg == "e":                  # добавить текстовое поле ввода эдит
            line_edit1 = QLineEdit(value)
            layout1.addWidget(line_edit1)
        elif flg == "c":                # добавить комбобокс
            line_combo1 = QComboBox()
            line_combo1.addItems(value)
            line_combo1.setCurrentIndex(idx)
            layout1.addWidget(line_combo1)
        layout1.setAlignment(Qt.AlignLeft)
        widget1 = QWidget()
        widget1.setLayout(layout1)
        item1.setSizeHint(widget1.sizeHint())
        self.list_widget.addItem(item1)
        self.list_widget.setItemWidget(item1, widget1)

    def set_list_widget(self, layer):
        self.list_widget.clear()
        geometry_type = QgsWkbTypes.displayString(layer.wkbType())

        renderer = layer.renderer() # получаем рендерер слоя
        symbol = renderer.symbol() # получаем символ слоя
        props = symbol.symbolLayer(0).properties()

        clr = symbol.color()
        fill_color = "{}, {}, {}".format(clr.red(), clr.green(), clr.blue())
        #fill_color = symbol.color().name() # получаем значение цвета заливки в формате "#RRGGBB"
        
        ########ВЫВОДИМ ТЕКУЩИЕ ПАРАМЕТРЫ выбранного слоя
        # Выводим текущие значения у слоя в зависимости от  его геометрии
        if 'Point' in geometry_type:
            self.list_widget.clear()
            self.add_item_inlist('Цвет', 'e', fill_color, None)
            self.add_item_inlist('Размер', 'e', symbol.size().__str__(), None)

            marker_index = self.marker_styles_en.index(props['name']) # получаем индекс названия текущего маркера точки
            marker_txt = self.marker_styles_ru[marker_index]   # по индексу получаем текстовое нахвание маркера
            # формирруем вывод игформации в лейбл:
            marker_txt_en = self.marker_styles_en
            txtpoint = "Тип геометрии: "+geometry_type+"\n"+'Цвет: '+fill_color+"\n"+'Размер: '+symbol.size().__str__()+"\n"+'Маркер: ' + marker_txt
              
            # создаем комбобокс точечного слоя со списком маркеров
            self.add_item_inlist('Маркер', 'c',  self.marker_styles_ru, marker_index) 
            self.label_2.setText(txtpoint)
        elif 'Line' in geometry_type:
            fill_width = str(symbol.width())
            self.add_item_inlist('Цвет       ', 'e', fill_color, None) 
            self.add_item_inlist('Толщина', 'e',  fill_width, None)
            if str(fill_color) == '0, 0, 0' and str(fill_width) == '0.0':
                default_index = 2

            else:
                default_index = self.outline_styles_en.index(props['line_style'])
            self.add_item_inlist('Стиль линии', 'c',  self.outline_styles_ru, default_index)
            combo_txt = self.get_text_item(-2)
            txtline = "Тип геометрии: "+geometry_type+"\n"+'Цвет: '+fill_color+"\n"+'Толщина: '+ fill_width+"\n"+'Стиль линии: '+combo_txt
            self.label_2.setText(txtline)
        elif 'Polygon' in geometry_type:
            self.list_widget.clear()
            outlineSymbol = symbol.symbolLayer(0)  # Получить символ обводки
            bclr =  outlineSymbol.strokeColor()
            border_color = "{}, {}, {}".format(bclr.red(), bclr.green(), bclr.blue()) #цвет обводки
            widthoutline = outlineSymbol.strokeWidth().__str__()
            self.add_item_inlist('Цвет заливки ', 'e', fill_color, None)
            self.add_item_inlist('Цвет обводки ', 'e',  border_color, None)
            self.add_item_inlist('Толщина обводки ', 'e', widthoutline, None)
            if str(border_color) == '0, 0, 0' and  str(widthoutline) == '0.0':
                default_index = 2
            else:
                default_index = self.outline_styles_en.index(props['outline_style'])

            style_color_index = self.color_styles_en.index(props['style'])   # определяем индекс текущего стиля у слоя, в списке для комбобокса
            self.add_item_inlist('Стиль обводки', 'c',  self.outline_styles_ru, default_index)
            self.add_item_inlist('Стиль заливки', 'c',  self.color_styles_ru, style_color_index)  # устанавливаем этот индекс активированным при создании комбобокса
            style_border_t = self.get_text_item(-3)
            style_color_t = self.get_text_item(-4)
            txtpolygon = "Тип геометрии: "+geometry_type+"\n"+'Цвет заливки: '+fill_color+"\n"+'Цвет обводки: '+border_color+"\n"+'Толщина обводки: '+ widthoutline +"\n"+'Стиль обводки: '+style_border_t+"\n"+'Стиль заливки: '+ style_color_t
            self.label_2.setText(txtpolygon)
        else:
            self.message('Внимание', 'Тип геометрии не определен')


    def message(self, title, txt):
        msg = QMessageBox()
        msg.setWindowTitle(title)
        msg.setText(txt)
        msg.setStyleSheet("QLabel{min-width: 250px;}")
        msg.exec_()

    def chooseIndex(self):
        sLayerIndex = self.comboBox.currentIndex()
        layer_name = self.vector_layers[sLayerIndex]
        self.list_widget.clear()
        try:
            layer = QgsProject.instance().mapLayersByName(layer_name)[0]
            geometry_type = QgsWkbTypes.displayString(layer.wkbType())
            self.label_2.setText("Тип геометрии: " + geometry_type)
            self.set_list_widget(layer)
        except:
            self.message('Внимание', 'Данный слой не может быть обработан')
            return 0

    def set_update(self):
        sLayerIndex = self.comboBox.currentIndex()
        layer_name = self.vector_layers[sLayerIndex]
        layer = QgsProject.instance().mapLayersByName(layer_name)[0]
        geometry_type = QgsWkbTypes.displayString(layer.wkbType())
        props = layer.renderer().symbol().symbolLayer(0).properties()

        if 'Point' in geometry_type:
            props['color'] = self.get_text_item(0)  # иницилизируем цвет маркера
            props['size'] = self.get_text_item(1)   # иницилизируем размер маркера

            marker_txt = self.get_text_item(-2)
            marker_index = self.marker_styles_ru.index(marker_txt) 
            props['name'] = self.marker_styles_en[marker_index]      # иницилизируем маркер выбранный пользователем для слоя
            layer.renderer().setSymbol(QgsMarkerSymbol.createSimple(props)) # применение к векторному слою типо Точки
            layer.triggerRepaint() # Перерисовка отображения
            # формирруем вывод игформации в лейбл:
            txtpoint = "Тип геометрии: "+geometry_type+"\n"+'Цвет: '+props['color']+"\n"+'Размер: '+props['size'] +"\n"+'Маркер: ' + marker_txt
            self.label_2.setText(txtpoint)

        elif 'Line' in geometry_type:
            props['line_color'] = self.get_text_item(0) # цвет линии
            props['line_width'] = self.get_text_item(1) # толщина линии
            combo_txt = self.get_text_item(-2)
            if combo_txt == 'сплошная':
                props['line_style']  = 'solid'
            elif combo_txt == 'штриховая':
                props['line_style']  = 'dash'
            elif combo_txt == 'без обводки':
                props['line_style']  = 'None'
                props['line_color'] = 'None'
                props['line_width'] = '0'
                self.set_text_item(0, "0, 0, 0")
                self.set_text_item(1, "0.0")
            layer.renderer().setSymbol(QgsLineSymbol.createSimple(props)) # применение к векторному слою типо Линии
            layer.triggerRepaint()
            txtline = "Тип геометрии: "+geometry_type+"\n"+'Цвет: '+props['line_color']+"\n"+'Толщина: '+ props['line_width']+"\n"+'Стиль линии: '+combo_txt
            self.label_2.setText(txtline)
        elif 'Polygon' in geometry_type:
            props['color'] = self.get_text_item(0)
            props['outline_color'] = self.get_text_item(1) # назначается цвет обводки к слою который ввел пользователь
            props['outline_width'] = self.get_text_item(2)
            combo_txt = self.get_text_item(-3)
            if combo_txt == 'сплошная':
                props['outline_style']  = 'solid'
            elif combo_txt == 'штриховая':
                props['outline_style']  = 'dash'
            elif combo_txt == 'без обводки':
                self.set_text_item(1, "0, 0, 0")
                self.set_text_item(2, "0.0")
                props['outline_style']  = 'None'
                props['outline_color'] = 'None'
                props['outline_width'] = '0'

            combo_txt_style = self.get_text_item(-4)        # определяем стиль заливки полигона установленный в комбобоксе
            style_color_index = self.color_styles_ru.index(combo_txt_style)  # определяем индекс этого стиля в списке, в котром храняться все стили на русском
            props['style'] = self.color_styles_en[style_color_index]     # переводим русское название стиля в английское, которое распознается системой

            layer.renderer().setSymbol(QgsFillSymbol.createSimple(props)) # применение к векторному слою типо ПОлигона
            layer.triggerRepaint()
            txtpolygon = "Тип геометрии: "+geometry_type+"\n"+'Цвет заливки: '+props['color']+"\n"+'Цвет обводки: '+props['outline_color']+"\n"+'Толщина обводки: '+  props['outline_width'] +"\n"+'Стиль обводки: '+combo_txt +"\n"+'Стиль заливки: '+combo_txt_style
            self.label_2.setText(txtpolygon)

        else:
            self.message('Внимание', 'Тип геометрии не определен')

    def get_text_item(self, i):
        if i >= 0:
            item = self.list_widget.item(i)
            widget = self.list_widget.itemWidget(item)
            line_edit = widget.findChild(QLineEdit)
            return line_edit.text()
        else:
            i *= -1
            item = self.list_widget.item(i)
            widget = self.list_widget.itemWidget(item)
            line_combo = widget.findChild(QComboBox)
            return line_combo.currentText()
    vector_layers = []
    outline_styles_ru = ['сплошная', 'штриховая', 'без обводки']
    outline_styles_en = ['solid', 'dash', 'None']

    color_styles_ru = ['Цвет', 'Штриховка', 'Диагональная', 'Решетка', 'Без заливки']
    color_styles_en = ['solid', 'dense7', 'b_diagonal', 'diagonal_x', 'no']

    marker_styles_ru = ['Круг', 'Квадрат', 'Ромб', 'Треугольник', 'Звездочка']
    marker_styles_en = ['circle', 'square', 'diamond', 'triangle', 'asterisk_fill']
    def run(self):
        """Run method that loads and starts the plugin"""
        project = QgsProject.instance()
        layers = project.mapLayers().values()

        if layers:
            self.comboBox.clear()
            self.vector_layers = []

            for layer in layers:
                if layer.type() == QgsMapLayer.VectorLayer:
                    self.vector_layers.append(layer.name())

            self.comboBox.addItems(self.vector_layers)

            if self.vector_layers:
                layer_name = self.vector_layers[0]

                try:
                    layer = QgsProject.instance().mapLayersByName(layer_name)[0]
                except:
                    return

                geometry_type = QgsWkbTypes.displayString(layer.wkbType())
                self.label_2.setText("Тип геометрии: " + geometry_type)
                self.set_list_widget(layer)

                # Назначаем на кноппку Обновить ниже реализованную функцию:
                self.pushButton.clicked.connect(self.set_update)
            else:
                self.message('Внимание', 'Добавьте векторные слои в qgis')
        else:
            self.message('Внимание', 'Добавьте слои')
        # show the application
        self.show()

