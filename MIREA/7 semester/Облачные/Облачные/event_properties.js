ymaps.ready(init);

var myMap;
var geoObjects = [];
var counter = 1;

function init() {
    myMap = new ymaps.Map("map", {
        center: [57.5262, 38.3061], // Углич
        zoom: 11
    }, {
        balloonMaxWidth: 200,
        searchControlProvider: 'yandex#search'
    });

    myMap.events.add('click', function (e) {
        var coords = e.get('coords');
        addPlacemark(coords);
    });
}

// Добавление точки
function addPlacemark(coords) {
    var myPlacemark = new ymaps.Placemark([coords[0], coords[1]], {
        iconContent: counter,
    }, {
        draggable: true // Делаем метку перетаскиваемой
    });

    myPlacemark.events.add('dragend', function (e) {
        var target = e.get('target');
        alert('Метка перемещена на: ' + target.geometry._coordinates);
    });

    myMap.geoObjects.add(myPlacemark);
    geoObjects.push(myPlacemark);
    
    document.getElementById('coords').innerHTML += counter + '. Точка: ' + coords[0].toPrecision(6) + "; " + coords[1].toPrecision(6) + '<br>';
    counter++;
}

// Добавление линии
function addLine(coordsArray) {
    var myLine = new ymaps.GeoObject({
        geometry: {
            type: "LineString",
            coordinates: coordsArray
        }
    }, {
        draggable: true
    });

    myMap.geoObjects.add(myLine);
}

// Добавление полигона
function addPolygon(coordsArray) {
    var myPolygon = new ymaps.GeoObject({
        geometry: {
            type: "Polygon",
            coordinates: [coordsArray]
        }
    }, {
        draggable: true
    });

    myMap.geoObjects.add(myPolygon);
}

// Экспорт в GeoJSON
function exportGeoJSON() {
    var geojson = {
        "type": "FeatureCollection",
        "features": geoObjects.map(function (geoObject) {
            return {
                "type": "Feature",
                "geometry": geoObject.geometry._coordinates.length === 1 ? 
                    { "type": "Point", "coordinates": geoObject.geometry.coordinates } :
                    { "type": geoObject.geometry.type, "coordinates": geoObject.geometry.coordinates },
                "properties": {}
            };
        })
    };

    var dataStr = "data:text/json;charset=utf-8," + encodeURIComponent(JSON.stringify(geojson));
    var downloadAnchorNode = document.createElement('a');
    downloadAnchorNode.setAttribute("href", dataStr);
    downloadAnchorNode.setAttribute("download", "map.geojson");
    document.body.appendChild(downloadAnchorNode); // Required for Firefox
    downloadAnchorNode.click();
    downloadAnchorNode.remove();
}

// Импорт из GeoJSON
function importGeoJSON(file) {
    var reader = new FileReader();
    
    reader.onload = function(event) {
        var geojson = JSON.parse(event.target.result);
        
        geojson.features.forEach(function(feature) {
            if (feature.geometry.type === "Point") {
                var coords = feature.geometry.coordinates;
                addPlacemark(coords);
            } else if (feature.geometry.type === "LineString") {
                addLine(feature.geometry.coordinates);
            } else if (feature.geometry.type === "Polygon") {
                addPolygon(feature.geometry.coordinates[0]);
            }
        });
    };
    
    reader.readAsText(file);
}

// Пример вызова функций
document.getElementById('removeButton').onclick = removeLastPlacemark;
document.getElementById('exportButton').onclick = exportGeoJSON;
document.getElementById('importButton').onchange = function(event) {
    importGeoJSON(event.target.files[0]);
};
