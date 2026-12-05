import geopandas as gpd
import os
import re

# Папка с вашими shp-файлами
folder = r'D:/GeoserverData/data/hm/shapesDirectory'  # например, 'C:/shp_files'

for filename in os.listdir(folder):
    if filename.endswith('.shp'):
        match = re.match(r'(\d{3,4})_(\d{3,4})', filename)
        if match:
            date_start, date_end = match.groups()
            period_value = f"{date_start}-{date_end}"

            file_path = os.path.join(folder, filename)
            gdf = gpd.read_file(file_path)
            # Добавляем поле только если его нет
            if 'myDate' not in gdf.columns:
                gdf['myDate'] = period_value
                gdf.to_file(file_path, encoding='utf-8')
                print(f'Добавлено поле period в {filename}')
            else:
                print(f'Поле period уже есть в {filename}')
        else:
            print(f'Пропущен файл (не подходит по шаблону): {filename}')
