//Начальный экстент
var mapView = new ol.View ({
    center: ol.proj.fromLonLat([49.0641, 53.8712]),
    zoom: 7,
});

//Элемент карты
var map = new ol.Map ({
    target: 'map',
    view: mapView,
    controls:[]
});


//OpenStreetMap
var osmTile = new ol.layer.Tile ({
    title: 'OpenStreetMap',
    visible: true,
    type: 'base',
    source: new ol.source.OSM(),
});

//ESRI Satellite Mosaic
var esriTile = new ol.layer.Tile({
    title: 'Satellite',
    type: 'base',
    visible: false,
    source: new ol.source.XYZ({
        attributions: ['Powered by Esri',
            'Source: Esri, DigitalGlobe, GeoEye, Earthstar Geographics, CNES/Airbus DS, USDA, USGS, AeroGRID, IGN, and the GIS User Community'
        ],
        attributionsCollapsible: false,
        url: 'https://services.arcgisonline.com/ArcGIS/rest/services/World_Imagery/MapServer/tile/{z}/{y}/{x}',
        maxZoom: 23
    })
});

//Подложки
var mapsGroup = new ol.layer.Group({
    title:'Подложка',
    layers: [esriTile, osmTile],
    fold: true,
});
map.addLayer(mapsGroup);

//Легенда карты
var layerSwitcher = new ol.control.LayerSwitcher({
    activationMode: 'click',
    startActive: false,
    groupSelectStyle:'children',
});
map.addControl(layerSwitcher);

//Координаты текущего положения курсора
var mousePosition = new ol.control.MousePosition({
    className:'mousePosition',
    projection: 'EPSG:4326',
    coordinateFormat: function(coordinate){return ol.coordinate.format(coordinate,'{y}, {x}', 6);}
});
map.addControl(mousePosition);

//Масштабная линейка
var scaleControl = new ol.control.ScaleLine({
    units: 'metric',
    bar: true,
    steps: 4,
});
map.addControl(scaleControl);

//Слои WMS

var volga_map = new ol.layer.Tile({
    title: 'Тепловой снимок 1',
    visible: true,
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:1'        
      }
    })
  });
map.addLayer(volga_map);

var volga_map2 = new ol.layer.Tile({
    title: 'Тепловой снимок 2',
    visible: true,
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:2'        
      }
    })
  });
map.addLayer(volga_map2);


var auto = new ol.layer.Tile({
    visible: true,
    title: 'Машиностроение',
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:auto'        
      }
    })
  });

map.addLayer(auto);

var electrostations = new ol.layer.Tile({
    visible: true,
    title: 'АЭС/ТЭС/ГЭС',
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:electrostations'        
      }
    })
  });

map.addLayer(electrostations);

var gornodobyv = new ol.layer.Tile({
    title: 'Горнодобывающая промышленность',
    visible: true,
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:gornodobyv'        
      }
    })
  });

  map.addLayer(gornodobyv);

var jkh = new ol.layer.Tile({
    title: 'ЖКХ',
    visible: true,
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:jkh'        
      }
    })
  });

  map.addLayer(jkh);

var neftehim = new ol.layer.Tile({
    title: 'Нефтехимическая промышленность',
    visible: true,
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:neftehim'        
      }
    })
  });

  map.addLayer(neftehim);



var oborona = new ol.layer.Tile({
    title: 'Оборонная промышленность',
    visible: true,
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:oborona'        
      }
    })
  });

  map.addLayer(oborona);

var ochistka = new ol.layer.Tile({
    title: 'Очистные сооружения',
    visible: true,
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:ochistka'        
      }
    })
  });

  map.addLayer(ochistka);

var port = new ol.layer.Tile({
    title: 'Порты',
    visible: true,
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:port'        
      }
    })
  });
    
  map.addLayer(port);

  var samara = new ol.layer.Tile({
    title: 'Границы Самарской области',
    visible: true,
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:samara'        
      }
    })
  });

  map.addLayer(samara);

  var stok = new ol.layer.Tile({
    title: 'Стоки',
    visible: true,
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:stok'        
      }
    })
  });

  map.addLayer(stok);

  var stroiprom = new ol.layer.Tile({
    title: 'Строительная промышленность',
    visible: true,
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:stroiprom'        
      }
    })
  });

  map.addLayer(stroiprom);

  var ulyanovsk = new ol.layer.Tile({
    title: 'Границы Ульяновской области',
    visible: true,
    source: new ol.source.TileWMS({
      url: 'http://localhost:8080/geoserver/Volga/wms',
      params: {
            tiled: true,
            "LAYERS": 'Volga:ulyanovsk'        
      }
    })
  });

  map.addLayer(ulyanovsk);



//Кнопка "Домой"
const homeButton = document.createElement('button');
homeButton.innerHTML = '<img src="resources/image/home.png" alt="" style="width:30px;height:30px;filter:brightness(0) invert(1); vertical-align:middle"></ivg>';
homeButton.className = 'myButton'; 

const homeElement = document.createElement('div');
homeElement.className ='homeButtonDiv';
homeElement.appendChild(homeButton);

var homeControl = new ol.control.Control({
    element: homeElement
})

homeButton.addEventListener("click", () => {
    location.href = "main.html";
})

map.addControl(homeControl);

//Линейка
const lengthButton = document.createElement('button');
lengthButton.innerHTML ='<img src="resources/image/ruler.png" alt="" style="width:30px;height:30px;filter:brightness(0) invert(1); vertical-align:middle"></ivg>';
lengthButton.id = 'lengthButton';
lengthButton.className = 'myButton'; 

const lengthElement = document.createElement('div');
lengthElement.className ='lengthButtonDiv';
lengthElement.appendChild(lengthButton);

var lengthControl = new ol.control.Control({
    element: lengthElement
})

var lengthFlag = false;
lengthButton.addEventListener("click", () => {
    lengthButton.classList.toggle('clicked');
    lengthFlag = !lengthFlag;
    document.getElementById("map").style.cursor = "default";
    if(lengthFlag){
        map.removeInteraction(draw);
        addInteraction('LineString');
    } 
    else {
        map.removeInteraction(draw);
        source.clear();
        const elements = document.getElementsByClassName("ol-tooltip ol-tooltip-static");
        while (elements.length > 0) elements[0].remove();
        createMeasureTooltip();
    }
})
map.addControl(lengthControl);

var draw;
var source = new ol.source.Vector();
var vector = new ol.layer.Vector({
    source: source,
    style: new ol.style.Style({
        fill: new ol.style.Fill({
            color: 'rgba(255,255,255,0.2)',
        }),
        stroke: new ol.style.Stroke({
            color:'#ffcc33',
            width:2,
        }),
        
    }),
});
map.addLayer(vector);

var measureTooltipElement;
var measureTooltip;

function addInteraction(intType) {
    draw = new ol.interaction.Draw({
        source: source,
        type: intType,
        style: new ol.style.Style({
            fill: new ol.style.Fill({
                color:'rgba(200,200,200,0.6)',
            }),
            stroke: new ol.style.Stroke({
                color: 'rgba(0,0,0,0.5)',
                lineDash:[10,10],
                width:2,
            }),
            image: new ol.style.Circle({
                radius: 5,
                stroke: new ol.style.Stroke({
                    color:'rgba(0,0,0,0.7)',
                }),
                fill: new ol.style.Fill({
                    color:'rgba(255,255,255,0.2)',
                }),
            }),
        }),
    });
    map.addInteraction(draw);

    createMeasureTooltip();

    /**
    * Currently drawn feature.
     * @type {module:ol/Feature~Feature}
     */
    var sketch;

    draw.on('drawstart', function (evt) {
        sketch = evt.feature;

        var tooltipCoord = evt.coordinate;

        sketch.getGeometry().on('change', function (evt) {
            var geom = evt.target;
            var output;
            if (geom instanceof ol.geom.LineString) {
                output = formatLength(geom);
                tooltipCoord = geom.getLastCoordinate();
            }
            measureTooltipElement.innerHTML = output;
            measureTooltip.setPosition(tooltipCoord);
        });
    });

    draw.on('drawend', function () {
        measureTooltipElement.className = 'ol-tooltip ol-tootip-static';
        measureTooltip.setOffset([0,-7]);
        sketch = null;
        measureTooltipElement = null;
        createMeasureTooltip();
    });
}

//
function createMeasureTooltip () {
    if (measureTooltipElement) {
        measureTooltipElement.parentNode.removeChild(measureTooltipElement);
    }
    measureTooltipElement = document.createElement('div');
    measureTooltipElement.className = 'ol-tooltip ol-tooltip-measure';
    measureTooltip = new ol.Overlay({
        element: measureTooltipElement,
        offset:  [0,-15],
        positioning: 'botton-center',
    });
    map.addOverlay(measureTooltip);
}

//ms/kms
var formatLength = function (line) {
    var length = ol.sphere.getLength(line);
    var output;
    if(length > 100) {
        output = Math.round((length / 1000) * 100) / 100 + ' ' + 'km';
    } else {
        output = Math.round(length * 100)/ 100 + ' ' + 'm';
    }
    return output;
};

