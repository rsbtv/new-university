# -*- coding: utf-8 -*-
from qgis.core import *
from qgis.PyQt.QtWidgets import *
from qgis.utils import iface
from PyQt5.QtGui import QColor

def classify_points(points_layer, squares_layer):
    squares = [feature for feature in squares_layer.getFeatures()]
    classification = {}

    for point_feature in points_layer.getFeatures():
        point_geom = point_feature.geometry()
        point_id = point_feature.id()

        for square_feature in squares:
            square_geom = square_feature.geometry()
            if square_geom.contains(point_geom):
                square_id = square_feature.id()
                classification[point_id] = square_id
                break

    return classification

def add_square_id_field(points_layer):
    # Проверяем, существует ли поле 'square_id'
    if points_layer.fields().indexOf('square_id') == -1:
        points_layer.dataProvider().addAttributes([QgsField('square_id', QVariant.Int)])
        points_layer.updateFields()

def update_square_id(points_layer, classification):
    with edit(points_layer):
        for point_id, square_id in classification.items():
            feature = points_layer.getFeature(point_id)
            feature['square_id'] = square_id
            points_layer.updateFeature(feature)

def style_points(points_layer):
    # Получаем уникальные значения square_id
    unique_ids = set()
    for feature in points_layer.getFeatures():
        unique_ids.add(feature['square_id'])

    # Создаем рендерер для категорий
    renderer = QgsCategorizedSymbolRenderer('square_id', [])
    
    # Добавляем категории для каждого уникального значения square_id
    for square_id in unique_ids:
        symbol = QgsSymbol.defaultSymbol(points_layer.geometryType())
        
        # Используем разные цвета для каждой категории
        color = QColor.fromHsl(square_id * 60 % 360, 255, 150)  # Пример цвета на основе ID квадрата
        symbol.setColor(color)
        
        renderer.addCategory(QgsRendererCategory(square_id, symbol, str(square_id)))

    points_layer.setRenderer(renderer)
    points_layer.triggerRepaint()

# Основной код выполнения скрипта
points_layer_name = 'points'  # Имя слоя с точками
squares_layer_name = 'squares'  # Имя слоя с квадратами

# Проверяем наличие слоев
points_layers_list = QgsProject.instance().mapLayersByName(points_layer_name)
squares_layers_list = QgsProject.instance().mapLayersByName(squares_layer_name)

if not points_layers_list or not squares_layers_list:
    QMessageBox.warning(iface.mainWindow(), "Ошибка", "Один из слоев не найден. Проверьте имена слоев.")
else:
    points_layer = points_layers_list[0]
    squares_layer = squares_layers_list[0]

    # Проверяем, есть ли точки и квадраты в слоях
    if points_layer.featureCount() == 0:
        QMessageBox.warning(iface.mainWindow(), "Ошибка", "Слой с точками пуст.")
    elif squares_layer.featureCount() == 0:
        QMessageBox.warning(iface.mainWindow(), "Ошибка", "Слой с квадратами пуст.")
    else:
        classification = classify_points(points_layer, squares_layer)
        
        if classification:
            add_square_id_field(points_layer)  # Добавляем поле square_id
            update_square_id(points_layer, classification)  # Обновляем значения square_id
            style_points(points_layer)  # Стилизация точек по square_id
            QMessageBox.information(iface.mainWindow(), "Классификация завершена", "Точки успешно классифицированы и стилизованы.")
        else:
            QMessageBox.warning(iface.mainWindow(), "Предупреждение", "Не обнаружено точек в заданных квадратах.")

# Дополнительная отладочная информация
print("Количество точек:", points_layer.featureCount())
print("Количество квадратов:", squares_layer.featureCount())
print("Классификация:", classification)

# Выводим координаты точек и квадратов для проверки
print("Координаты точек:")
for point_feature in points_layer.getFeatures():
    print(f"ID: {point_feature.id()}, Координаты: {point_feature.geometry().asPoint()}")

print("Координаты квадратов:")
for square_feature in squares_layer.getFeatures():
    print(f"ID: {square_feature.id()}, Геометрия: {square_feature.geometry().asWkt()}")
