from osgeo import gdal, osr
import os
import numpy as np
from PIL import Image
from numpy import asarray

directory = os.fsencode( os.getcwd() ) # путь к текущей директории
BQA_path = "" # путь к файлу BQA
bands = [] # массив путей к каналам 2-5
    
for file in os.listdir(directory): # перебираем все файлы в директории 
    filename = os.fsdecode(file) # имя файла на текущей итерации
    if filename.endswith("2.TIF"): 
        bands.append(filename) # если это нужный нам файл, добавляем его имя в массив
    elif filename.endswith("3.TIF"): 
        bands.append(filename)
    elif filename.endswith("4.TIF"): 
        bands.append(filename)
    elif filename.endswith("5.TIF"): 
        bands.append(filename)
    if filename.endswith("QA_PIXEL.TIF"): 
        BQA_path = filename

BQA_img = Image.open(BQA_path) # открываем файл BQA 
BQA_data = asarray(BQA_img) # считываем данные как массив
values = np.unique(BQA_data) # создаем массив уникальных значений растра BQA

cloud_values = [] # массив значений растра BQA, которые согласно документации соответствуют облачности с вероятностью 67-100%

for val in values: # перебираем уникальные значения растра BQA
    string = str('{0:016b}'.format(val)) # переводим значение в двоичную систему счисления
    if string[0:2] == "11": # считываем 14-15 биты, проверяем их значение
        cloud_values.append(val) # добавляем значение в массив, если оно соответствует условию (пиксель содержит облачность с вероятностью 67-100%)

threshold = np.min(cloud_values) # находим минимальное из выбранных значений. это значение будет использовано в качестве порогового

cloud_mask = np.where(BQA_data >= threshold, 0, 1) # создаем маску облачности. Значениеям >= порога присваиваем значение 0 (облака), всем остальным - 1
img = Image.fromarray(cloud_mask) # формируем изображение из массива
img.save("cloud_mask.TIF") # сохраняем полученную маску

band3_data = [] # массив значений пикселей 3 канала (потребуется для расчета NDWI)
band5_data = [] # массив значений пикселей 5 канала (потребуется для расчета NDWI)

for band in bands: # перебираем имена файлов каналов
    band_img = Image.open(band) # открываем изображение
    band_data = asarray(band_img) # считываем данные как массив
    if band.endswith("3.TIF"): # если это 3 или 5 канал, сохраняем данные для дальнейших расчетов
        band3_data = band_data
        print(band)
    if band.endswith("5.TIF"):
        band5_data = band_data
        print(band)
    band_without_clouds = np.multiply(band_data, cloud_mask, dtype = np.float32) # перемножаем маску облачности и канал (тем самым обнуляем пиксели, соответствующие облакам)
    img = Image.fromarray(band_without_clouds) # формируем изображение из массива
    img.save(band[0 : len(band) - 4] + "_cloud_mask.TIF") # сохраняем результат

# расчет индекса NDWI

np.seterr(invalid='ignore')

band3_data = np.nan_to_num(band3_data, 0)
band5_data = np.nan_to_num(band5_data, 0)

divisible = np.subtract(band3_data, band5_data, dtype = np.float32)
divider   = np.add(band3_data, band5_data, dtype = np.float32)
ndwi      = np.divide(divisible, divider, dtype = np.float32) 

img = Image.fromarray(ndwi) # формируем изображение из массива
img.save("NDWI.TIF") # сохраняем результат

water_mask = np.where(ndwi >= 0, 1, 0) # создаем маску водной поверхности. Положительным значениеям присваиваем значение 1 (вода), всем остальным - 0
img = Image.fromarray(water_mask) # формируем изображение из массива
img.save("water_mask.TIF") # сохраняем результат