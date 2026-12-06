import geopandas as gpd
import random
import os
import requests

# Настройки
shp_folder = r"D:/GeoserverData/data/hm/shapesDirectory"  # Папка с shp-файлами
geoserver_url = "http://localhost:8080/geoserver"
username = "admin"
password = "geoserver"
workspace = "HistoricMap"

random.seed(42)  # Для воспроизводимости цветов


def random_color():
    return "#{:06x}".format(random.randint(0, 0xFFFFFF))


def generate_sld(filename, unique_names):
    layer_name = os.path.splitext(filename)[0]
    sld = f'''<?xml version="1.0" encoding="UTF-8"?>
<sld:StyledLayerDescriptor xmlns:sld="http://www.opengis.net/sld"
    xmlns:ogc="http://www.opengis.net/ogc"
    xmlns:gml="http://www.opengis.net/gml"
    version="1.0.0">
  <sld:NamedLayer>
    <sld:Name>{layer_name}</sld:Name>
    <sld:UserStyle>
      <sld:FeatureTypeStyle>
'''
    for value in unique_names:
        color = random_color()
        value_xml = str(value).replace('&', '&amp;').replace('<', '&lt;').replace('>', '&gt;')
        sld += f'''
        <sld:Rule>
          <ogc:Filter>
            <ogc:PropertyIsEqualTo>
              <ogc:PropertyName>name</ogc:PropertyName>
              <ogc:Literal>{value_xml}</ogc:Literal>
            </ogc:PropertyIsEqualTo>
          </ogc:Filter>
          <sld:PolygonSymbolizer>
            <sld:Fill>
              <sld:CssParameter name="fill">{color}</sld:CssParameter>
              <sld:CssParameter name="fill-opacity">0.5</sld:CssParameter>
            </sld:Fill>
          </sld:PolygonSymbolizer>
          <sld:TextSymbolizer>
            <sld:Label>
              <ogc:PropertyName>name</ogc:PropertyName>
            </sld:Label>
            <sld:Font>
              <sld:CssParameter name="font-family">Times New Roman</sld:CssParameter>
              <sld:CssParameter name="font-size">14</sld:CssParameter>
              <sld:CssParameter name="font-style">normal</sld:CssParameter>
              <sld:CssParameter name="font-weight">bold</sld:CssParameter>
            </sld:Font>
            <sld:LabelPlacement>
              <sld:PointPlacement/>
            </sld:LabelPlacement>
            <sld:Fill>
              <sld:CssParameter name="fill">#222222</sld:CssParameter>
            </sld:Fill>
            <sld:VendorOption name="group">yes</sld:VendorOption>
            <sld:VendorOption name="repeat">2000</sld:VendorOption>
            <sld:VendorOption name="maxDisplacement">400</sld:VendorOption>
            <sld:VendorOption name="conflictResolution">true</sld:VendorOption>
            <sld:VendorOption name="partials">true</sld:VendorOption>
          </sld:TextSymbolizer>
        </sld:Rule>
'''
    sld += '''
      </sld:FeatureTypeStyle>
    </sld:UserStyle>
  </sld:NamedLayer>
</sld:StyledLayerDescriptor>
'''
    return sld


def style_exists(style_name):
    url = f"{geoserver_url}/rest/workspaces/{workspace}/styles/{style_name}.xml"
    r = requests.get(url, auth=(username, password))
    return r.status_code == 200


def upload_style_to_geoserver(style_name, sld_content):
    headers = {"Content-Type": "application/vnd.ogc.sld+xml; charset=UTF-8"}
    style_url = f"{geoserver_url}/rest/workspaces/{workspace}/styles/{style_name}"
    styles_url = f"{geoserver_url}/rest/workspaces/{workspace}/styles?name={style_name}"
    if style_exists(style_name):
        r = requests.put(style_url, data=sld_content.encode('utf-8'), auth=(username, password), headers=headers)
        if r.status_code in [200, 201]:
            print(f"Стиль '{style_name}' обновлён (PUT).")
            return True
        else:
            print(f"Ошибка обновления стиля '{style_name}': {r.status_code} {r.text}")
            return False
    else:
        r = requests.post(styles_url, data=sld_content.encode('utf-8'), auth=(username, password), headers=headers)
        if r.status_code in [200, 201]:
            print(f"Стиль '{style_name}' создан (POST).")
            return True
        else:
            print(f"Ошибка создания стиля '{style_name}': {r.status_code} {r.text}")
            return False


def apply_style_to_layer(layer_name, style_name):
    url = f"{geoserver_url}/rest/layers/{workspace}:{layer_name}"
    headers = {"Content-Type": "application/xml"}
    data = f"""
<layer>
  <defaultStyle>
    <name>{style_name}</name>
    <workspace>{workspace}</workspace>
  </defaultStyle>
</layer>
"""
    r = requests.put(url, data=data.encode('utf-8'), auth=(username, password), headers=headers)
    if r.status_code in [200, 201, 202]:
        print(f"Стиль '{style_name}' применён к слою '{layer_name}'.")
        return True
    else:
        print(f"Ошибка применения стиля к слою '{layer_name}': {r.status_code} {r.text}")
        return False


# Основной цикл по файлам
for filename in os.listdir(shp_folder):
    if filename.lower().endswith('.shp'):
        shp_path = os.path.join(shp_folder, filename)
        print(f"Обрабатываем файл: {filename}")
        gdf = gpd.read_file(shp_path)
        if 'name' not in gdf.columns:
            print(f"В файле {filename} нет поля 'name', пропускаем.")
            continue
        unique_names = [v for v in gdf['name'].unique() if v and isinstance(v, str) and v.strip()]
        unique_names = sorted(unique_names)
        if not unique_names:
            print(f"В файле {filename} нет уникальных значений в поле 'name', пропускаем.")
            continue

        sld_content = generate_sld(filename, unique_names)
        sld_filename = os.path.splitext(filename)[0] + "_by_name.sld"
        sld_path = os.path.join(shp_folder, sld_filename)
        with open(sld_path, 'w', encoding='utf-8') as f:
            f.write(sld_content)
        print(f"SLD для {filename} создан: {sld_filename}")

        style_name = os.path.splitext(filename)[0] + "_by_name"
        if upload_style_to_geoserver(style_name, sld_content):
            layer_name = os.path.splitext(filename)[0]
            apply_style_to_layer(layer_name, style_name)

print("Генерация и публикация стилей завершена.")
