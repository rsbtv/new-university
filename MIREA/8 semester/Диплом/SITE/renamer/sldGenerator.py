import geopandas as gpd
import random
import os

def random_color():
    return "#{:06x}".format(random.randint(0, 0xFFFFFF))

shp_folder = r"D:/GeoserverData/data/hm/shapesDirectory"  # Замените на путь к вашей папке

for filename in os.listdir(shp_folder):
    if filename.endswith('.shp'):
        shp_path = os.path.join(shp_folder, filename)
        gdf = gpd.read_file(shp_path)
        if 'name' not in gdf.columns:
            print(f"В файле {filename} нет поля 'name', пропущен.")
            continue
        # Убираем None и пустые строки
        unique_names = [v for v in gdf['name'].unique() if v and isinstance(v, str) and v.strip()]
        unique_names = sorted(unique_names)

        sld = f'''<?xml version="1.0" encoding="UTF-8"?>
<sld:StyledLayerDescriptor xmlns:sld="http://www.opengis.net/sld"
    xmlns:ogc="http://www.opengis.net/ogc"
    xmlns:gml="http://www.opengis.net/gml"
    version="1.0.0">
  <sld:NamedLayer>
    <sld:Name>{os.path.splitext(filename)[0]}</sld:Name>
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
          </sld:TextSymbolizer>
        </sld:Rule>
    '''

        sld += '''
      </sld:FeatureTypeStyle>
    </sld:UserStyle>
  </sld:NamedLayer>
</sld:StyledLayerDescriptor>
'''
        sld_filename = os.path.splitext(filename)[0] + "_by_name.sld"
        with open(os.path.join(shp_folder, sld_filename), "w", encoding="utf-8") as f:
            f.write(sld)
        print(f"SLD для {filename} создан: {sld_filename}")
