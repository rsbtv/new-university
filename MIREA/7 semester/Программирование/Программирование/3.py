from qgis.core import QgsProject, QgsGeometry, QgsPointXY
from qgis.utils import iface
import random

rectangles_layer = QgsProject.instance().mapLayersByName('squares')[0]
points_layer = QgsProject.instance().mapLayersByName('points')[0]

rectangles = list(rectangles_layer.getFeatures())
num_rectangles = len(rectangles)

if num_rectangles == 0:
    print("Нет доступных прямоугольников.")
else:
    print(f"Найдено {num_rectangles} прямоугольников.")

points_layer.startEditing()

for point_feature in points_layer.getFeatures():
    point_geom = point_feature.geometry()
    
    current_rectangle_index = -1
    for i, rectangle in enumerate(rectangles):
        if rectangle.geometry().contains(point_geom):
            current_rectangle_index = i
            break
    
    if current_rectangle_index != -1:
        next_rectangle_index = (current_rectangle_index + 1) % num_rectangles
        
        next_rectangle_geom = rectangles[next_rectangle_index].geometry()
        
        x_min, y_min, x_max, y_max = next_rectangle_geom.boundingBox().toRectF().getCoords()
        new_x = random.uniform(x_min, x_max)
        new_y = random.uniform(y_min, y_max)
        
        new_point_geom = QgsGeometry.fromPointXY(QgsPointXY(new_x, new_y))
        point_feature.setGeometry(new_point_geom)
        
        points_layer.updateFeature(point_feature)
        
        print(f"Точка перемещена из прямоугольника {current_rectangle_index} в {next_rectangle_index}. Новые координаты: ({new_x}, {new_y})")
    else:
        print(f"Точка с ID {point_feature.id()} не найдена в любом из прямоугольников.")

if points_layer.commitChanges():
    print("Точки успешно перемещены.")
else:
    print("Не удалось сохранить изменения.")
