from qgis.core import QgsField
from qgis.utils import iface

layer = iface.activeLayer()

integer_field_name = 'id'
new_field_name = 'parity'

if new_field_name in layer.fields().names():
    layer.dataProvider().deleteAttributes([layer.fields().indexOf(new_field_name)])

layer.startEditing()

layer.dataProvider().addAttributes([QgsField(new_field_name, QVariant.String)])  # Используем QVariant.String для строкового типа
layer.updateFields()

for feature in layer.getFeatures():
    integer_value = feature[integer_field_name]
    
    if isinstance(integer_value, int):
        parity_value = 'even' if integer_value % 2 == 0 else 'odd'
        feature[new_field_name] = parity_value
        
        layer.updateFeature(feature)

if layer.commitChanges():
    print("Изменения успешно сохранены.")
else:
    print("Не удалось сохранить изменения.")
