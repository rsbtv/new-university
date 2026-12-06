import os
import re

# Путь к папке с файлами
folder = r'D:/GeoserverData/data/hm/shapesDirectory'

# Регулярное выражение для поиска шаблона
pattern = re.compile(r'^(\d+)_(\d+)_(\d+)_(\d+)(\..+)$')

for filename in os.listdir(folder):
    match = pattern.match(filename)
    if match:
        # Формируем новое имя: первые два числа + расширение
        new_name = f"{match.group(1)}_{match.group(2)}{match.group(5)}"
        old_path = os.path.join(folder, filename)
        new_path = os.path.join(folder, new_name)
        os.rename(old_path, new_path)
        print(f"{filename} -> {new_name}")
