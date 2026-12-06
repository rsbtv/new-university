from flask import Flask, request, Response
import requests

app = Flask(__name__)

GEOSERVER_URL = 'http://localhost:8080/geoserver'
GEOSERVER_USER = 'admin'
GEOSERVER_PASS = 'geoserver'

@app.route('/geoserver/<path:path>', methods=['GET', 'POST', 'PUT', 'DELETE', 'OPTIONS'])
def proxy(path):
    if request.method == 'OPTIONS':
        # Возвращаем CORS-заголовки для preflight-запроса
        response_headers = [
            ('Access-Control-Allow-Origin', '*'),
            ('Access-Control-Allow-Headers', 'Authorization,Content-Type'),
            ('Access-Control-Allow-Methods', 'GET,POST,PUT,DELETE,OPTIONS')
        ]
        return Response(status=200, headers=response_headers)

    # Остальные методы - как раньше
    url = f"{GEOSERVER_URL}/{path}"
    params = request.args.to_dict()
    data = request.get_data()
    headers = {key: value for key, value in request.headers if key.lower() != 'host'}

    resp = requests.request(
        method=request.method,
        url=url,
        params=params,
        data=data,
        headers=headers,
        auth=(GEOSERVER_USER, GEOSERVER_PASS),
        stream=True
    )

    # ВАЖНО: добавлен 'access-control-allow-origin' в список исключаемых заголовков!
    excluded_headers = ['content-encoding', 'content-length', 'transfer-encoding', 'connection', 'access-control-allow-origin']
    response_headers = [(name, value) for (name, value) in resp.raw.headers.items() if name.lower() not in excluded_headers]
    response_headers.append(('Access-Control-Allow-Origin', '*'))
    response_headers.append(('Access-Control-Allow-Headers', 'Authorization,Content-Type'))
    response_headers.append(('Access-Control-Allow-Methods', 'GET,POST,PUT,DELETE,OPTIONS'))

    return Response(resp.content, resp.status_code, response_headers)

if __name__ == '__main__':
    app.run(port=3001, debug=True)
