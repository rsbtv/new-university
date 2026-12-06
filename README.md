# new-university

Личный учебный архив (МИРЭА и МИИГАиК): лекции, практики, курсовые, диплом и учебные проекты по семестрам.

## Структура

- `MIREA/<N semester>/<предмет>/…` — материалы семестров МИРЭА
- `MIIGAIK/<N semester>/<предмет>/…` — материалы МИИГАиК
- `workproj/` — разное (код-стайл, ТЗ), `tools/` при появлении

## Что намеренно НЕ хранится в рабочем дереве

### Слои диплома (`SITE/renamedLayers/`, 387 `.gpkg`, ~3.0 GB)

Слои (и исходные копии `слои/`) вынесены из репозитория во внешнее хранилище владельца.
В git их нет — восстановить их из git невозможно; копия хранится вне git.

Скрипты-генераторы (`SITE/renamer/`), стиль слоёв (`layerStyle.qml`) и фронтенд (`SITE/frontend/`) в репозитории есть.

### Скачанные открытые данные

- Sentinel `.SAFE` — [Copernicus Browser](https://browser.dataspace.copernicus.eu/) (продукт S2MSI2A по bbox)
- OSM dumps (`gis_osm_*`, `russia-volga-fed-district`) — [download.geofabrik.de](https://download.geofabrik.de/) (выбирать extract `Russia → Volga FD`)
- SRTM `.hgt` (N52–N55 / E042–E053, плюс N27E036/037) — USGS EarthExplorer / viewfinder panoramas

Эти форматы уже в `.gitignore`, чтобы не вернулись при `git add .`

## Замечания

- `MIREA/3 semester/Programming (Karpov)/Someones programs/` — учебные примеры третьих лиц, сохранены как референс, не мой код
- `MIREA/7 semester/Программирование/` — скрипты QGIS (`add_parity_field.py`, `move_points_to_next_square.py`, `classify_points_by_squares.py`) и плагин `two_plugins_in_one` (QGIS)
- `MIREA/3 semester/Programming (Karpov)/graphic_editor/` — учебный Qt-редактор (C++)
- `MIIGAIK/1 semester/Programming (Streltsov)/Office_Tweaks/` — утилиты конвертации Office (python)
- История коммитов намеренно не переписывалась через force-push; репозиторий слит в `main` squash-слиянием (squash-слияние очищенной ветки), при этом ветки, державшие тяжёлые объекты (~17 ГБ), удалены — недостижимые объекты на GitHub собираются автоматически (GC)
- Бинарные форматы (`*.gpkg`, `*.blend`, `*.docx` …) помечены `binary` в `.gitattributes`
