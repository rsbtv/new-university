import geopandas as gpd
import os
import fiona

# Папка с исходными GPKG файлами
input_folder = r'D:/renamedLayers'
# Папка для сохранения SHP файлов
output_folder = r'D:/GeoserverData/data/hm/shapesDirectory'

# Получаем список всех gpkg файлов в папке
for filename in os.listdir(input_folder):
    if filename.lower().endswith('.gpkg'):
        input_path = os.path.join(input_folder, filename)
        # В каждом GPKG может быть несколько слоёв
        layers = fiona.listlayers(input_path)
        for layer in layers:
            gdf = gpd.read_file(input_path, layer=layer)
            # Имя выходного файла: имя gpkg + имя слоя
            out_name = f"{os.path.splitext(filename)[0]}_{layer}.shp"
            output_path = os.path.join(output_folder, out_name)
            gdf.to_file(output_path, driver='ESRI Shapefile')
            print(f'Слой {layer} из {filename} сохранён как {out_name}')
