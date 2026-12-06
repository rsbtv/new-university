import os
import requests

geoserver_url = "http://localhost:8080/geoserver"
workspace = "HistoricMap"
username = "admin"
password = "geoserver"

for filename in os.listdir("D:/GeoserverData/data/hm/shapesDirectory"):
    if filename.endswith(".sld"):
        style_name = os.path.splitext(filename)[0]
        layer_name = style_name.replace("_by_name", "")  # если имя слоя совпадает с именем SLD
        sld_file = os.path.join("D:/GeoserverData/data/hm/shapesDirectory", filename)

        # 1. Загрузка стиля
        with open(sld_file, 'rb') as f:
            sld_data = f.read()
        url = f"{geoserver_url}/rest/workspaces/{workspace}/styles?name={style_name}"
        headers = {
            "Content-Type": "application/vnd.ogc.sld+xml"
        }
        r = requests.post(url, data=sld_data, auth=(username, password), headers=headers)
        print(f"Загрузка стиля {style_name}: {r.status_code}")

        # 2. Применение стиля к слою
        style_xml = f"""
        <layer>
          <defaultStyle>
            <name>{style_name}</name>
            <workspace>{workspace}</workspace>
          </defaultStyle>
        </layer>
        """
        layer_url = f"{geoserver_url}/rest/layers/{workspace}:{layer_name}"
        r = requests.put(layer_url, data=style_xml, auth=(username, password), headers={"Content-Type": "text/xml"})
        print(f"Применение стиля к слою {layer_name}: {r.status_code}")
