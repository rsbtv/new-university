import requests
import os
import glob

# Параметры подключения
geoserver_url = "http://localhost:8080/geoserver"
username = "admin"
password = "geoserver"
workspace = "HistoricMap"
store_name = "HMShapesStore"
shapefile_dir = r"D:/GeoserverData/data/hm/shapesDirectory"

# 1. Создаём рабочее пространство (если нужно)
ws_url = f"{geoserver_url}/rest/workspaces"
ws_xml = f"<workspace><name>{workspace}</name></workspace>"
r = requests.post(ws_url, data=ws_xml, auth=(username, password), headers={"Content-Type": "text/xml"})
if r.status_code in [201, 409]:
    print(f"Рабочее пространство '{workspace}' создано или уже существует.")
else:
    print(f"Ошибка создания рабочего пространства: {r.status_code} {r.text}")

# 2. Создаём хранилище типа Directory of spatial files
store_url = f"{geoserver_url}/rest/workspaces/{workspace}/datastores"
store_xml = f"""
<dataStore>
  <name>{store_name}</name>
  <type>Directory of spatial files (shapefiles)</type>
  <enabled>true</enabled>
  <connectionParameters>
    <entry key="url">file:///{shapefile_dir.replace(os.sep, '/')}</entry>
  </connectionParameters>
</dataStore>
"""
r = requests.post(store_url, data=store_xml, auth=(username, password), headers={"Content-Type": "text/xml"})
if r.status_code in [201, 409]:
    print(f"Хранилище '{store_name}' создано или уже существует.")
else:
    print(f"Ошибка создания хранилища: {r.status_code} {r.text}")

# 3. Публикуем все shapefile из папки как слои
shp_files = glob.glob(os.path.join(shapefile_dir, "*.shp"))
for shp_path in shp_files:
    layer_name = os.path.splitext(os.path.basename(shp_path))[0]
    featuretype_url = f"{geoserver_url}/rest/workspaces/{workspace}/datastores/{store_name}/featuretypes"
    featuretype_single_url = f"{featuretype_url}/{layer_name}"

    # Проверяем, существует ли слой
    r_check = requests.get(featuretype_single_url, auth=(username, password), headers={"Accept": "application/xml"})
    if r_check.status_code == 200:
        # Если существует, удаляем
        r_delete = requests.delete(featuretype_single_url + '?recurse=true', auth=(username, password))
        if r_delete.status_code in [200, 202]:
            print(f"Слой '{layer_name}' удалён.")
        else:
            print(f"Ошибка удаления слоя '{layer_name}': {r_delete.status_code} {r_delete.text}")

    # Публикуем слой заново с проекцией EPSG:3857
    featuretype_xml = f"""
    <featureType>
        <name>{layer_name}</name>
        <nativeName>{layer_name}</nativeName>
        <srs>EPSG:3857</srs>
    </featureType>
    """
    r_publish = requests.post(featuretype_url, data=featuretype_xml, auth=(username, password), headers={"Content-Type": "text/xml"})
    if r_publish.status_code in [201, 409]:
        print(f"Слой '{layer_name}' опубликован в EPSG:3857.")
    else:
        print(f"Ошибка публикации слоя '{layer_name}': {r_publish.status_code} {r_publish.text}")

print("Пакетная публикация завершена.")
