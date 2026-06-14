#include <WebServer.h>
#include "servidor_web.h"
#include "actuators.h"

WebServer server(80);
int ledSeleccionadoPorWeb = 0; 
extern SensorData currentData; 

const char DASHBOARD_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 Domótica Dashboard</title>
    <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
    <style>
        body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background-color: #f4f7f9; margin: 0; padding: 20px; color: #333; }
        .container { max-width: 1000px; margin: 0 auto; }
        header { text-align: center; margin-bottom: 30px; }
        h1 { color: #2c3e50; margin: 0; }
        .grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 20px; }
        .card { background: white; padding: 20px; border-radius: 12px; box-shadow: 0 4px 6px rgba(0,0,0,0.05); }
        .card h2 { margin-top: 0; color: #34495e; border-bottom: 2px solid #ecf0f1; padding-bottom: 10px; font-size: 18px; }
        .btn { background-color: #3498db; color: white; border: none; padding: 10px 20px; border-radius: 6px; cursor: pointer; font-size: 14px; margin: 5px 5px 5px 0; transition: background 0.3s; }
        .btn:hover { background-color: #2980b9; }
        .btn-danger { background-color: #e74c3c; }
        .btn-danger:hover { background-color: #c0392b; }
        .led-list { display: grid; grid-template-columns: repeat(2, 1fr); gap: 10px; margin-top: 15px; }
        .led-item { display: flex; align-items: center; justify-content: space-between; background: #f8f9fa; padding: 10px; border-radius: 8px; }
        .switch { position: relative; display: inline-block; width: 44px; height: 24px; }
        .switch input { opacity: 0; width: 0; height: 0; }
        .slider { position: absolute; cursor: pointer; top: 0; left: 0; right: 0; bottom: 0; background-color: #ccc; transition: .4s; border-radius: 24px; }
        .slider:before { position: absolute; content: ""; height: 16px; width: 16px; left: 4px; bottom: 4px; background-color: white; transition: .4s; border-radius: 50%; }
        input:checked + .slider { background-color: #2ecc71; }
        input:checked + .slider:before { transform: translateX(20px); }
        select { width: 100%; padding: 10px; border-radius: 6px; border: 1px solid #ccc; font-size: 15px; margin-top: 10px; background-color: #fff; }
        .status-val { font-size: 26px; font-weight: bold; color: #2c3e50; margin: 10px 0; }
        .alert-box { padding: 12px; border-radius: 8px; font-weight: bold; text-align: center; margin-top: 12px; font-size: 14px; }
        .alert-off { background-color: #eaeded; color: #7f8c8d; }
        .alert-on { background-color: #e8f8f5; color: #117a65; border: 1px solid #2ecc71; }
        .chart-container { position: relative; height: 220px; width: 100%; margin-top: 15px; }
    </style>
</head>
<body>
    <div class="container">
        <header>
            <h1>Panel de Control Residencial Inteligente</h1>
            <p>ESP32 Sistema Domótico Modular</p>
        </header>
        
        <div class="grid">
            <div class="card">
                <h2>Iluminación Principal (7 LEDs)</h2>
                <div>
                    <button class="btn" onclick="toggleGeneral(1)">Encender Todos</button>
                    <button class="btn btn-danger" onclick="toggleGeneral(0)">Apagar Todos</button>
                </div>
                <div class="led-list">
                    <div class="led-item"><span>LED 1</span><label class="switch"><input type="checkbox" id="led0" onchange="toggleLed(0)"><span class="slider"></span></label></div>
                    <div class="led-item"><span>LED 2</span><label class="switch"><input type="checkbox" id="led1" onchange="toggleLed(1)"><span class="slider"></span></label></div>
                    <div class="led-item"><span>LED 3</span><label class="switch"><input type="checkbox" id="led2" onchange="toggleLed(2)"><span class="slider"></span></label></div>
                    <div class="led-item"><span>LED 4</span><label class="switch"><input type="checkbox" id="led3" onchange="toggleLed(3)"><span class="slider"></span></label></div>
                    <div class="led-item"><span>LED 5</span><label class="switch"><input type="checkbox" id="led4" onchange="toggleLed(4)"><span class="slider"></span></label></div>
                    <div class="led-item"><span>LED 6</span><label class="switch"><input type="checkbox" id="led5" onchange="toggleLed(5)"><span class="slider"></span></label></div>
                    <div class="led-item"><span>LED 7</span><label class="switch"><input type="checkbox" id="led6" onchange="toggleLed(6)"><span class="slider"></span></label></div>
                </div>
            </div>

            <div class="card">
                <h2>Asignación de Potenciómetro</h2>
                <p style="font-size: 14px; color: #555;">Selecciona qué LED será regulado por el potenciómetro analógico:</p>
                <select id="potSelect" onchange="selectPotLed()">
                    <option value="0">Regular LED 1</option>
                    <option value="1">Regular LED 2</option>
                    <option value="2">Regular LED 3</option>
                    <option value="3">Regular LED 4</option>
                    <option value="4">Regular LED 5</option>
                    <option value="5">Regular LED 6</option>
                    <option value="6">Regular LED 7</option>
                </select>
            </div>

            <div class="card">
                <h2>Automatización de Pasillo (LED 8)</h2>
                <p style="font-size: 14px; color: #555;">Acción independiente basada en hardware (PIR + LDR):</p>
                <div id="statusOctavo" class="alert-box alert-off">Luz Automática: APAGADA</div>
                <div style="margin-top: 20px; font-size: 14px;">
                    <div>Luz Ambiente (ADC LDR): <span id="valLdr" style="font-weight:bold;">0</span></div>
                    <div>Sensor de Presencia (PIR): <span id="valPir" style="font-weight:bold;">No detectado</span></div>
                </div>
            </div>

            <div class="card">
                <h2>Control de Acceso (Radar)</h2>
                <p style="font-size: 14px; color: #555;">Apertura automática por proximidad (&lt; 20 cm):</p>
                <div class="status-val" id="valDist">0.00 cm</div>
                <div id="statusDoor" class="alert-box alert-off">Estado de la Puerta: CERRADA</div>
            </div>

            <div class="card" style="grid-column: span 2;">
                <h2>Monitoreo de Clima Continuo</h2>
                <div style="display: flex; gap: 60px;">
                    <div>Temperatura: <span class="status-val" id="valTemp">0.0 °C</span></div>
                    <div>Humedad: <span class="status-val" id="valHum">0.0 %</span></div>
                </div>
                <div class="chart-container">
                    <canvas id="tempChart"></canvas>
                </div>
            </div>
        </div>
    </div>

    <script>
        const ctx = document.getElementById('tempChart').getContext('2d');
        const tempChart = new Chart(ctx, {
            type: 'line',
            data: { labels: [], datasets: [{ label: 'Temperatura (°C)', data: [], borderColor: '#3498db', backgroundColor: 'rgba(52, 152, 219, 0.1)', borderWidth: 2, fill: true, tension: 0.3 }] },
            options: { responsive: true, maintainAspectRatio: false, scales: { y: { beginAtZero: false } } }
        });

        function toggleLed(id) {
            const state = document.getElementById('led' + id).checked ? 1 : 0;
            fetch(`/toggleLed?id=${id}&state=${state}`);
        }

        function toggleGeneral(state) {
            fetch(`/toggleGeneral?state=${state}`).then(() => {
                for(let i=0; i<7; i++) document.getElementById('led' + i).checked = (state === 1);
            });
        }

        function selectPotLed() {
            const id = document.getElementById('potSelect').value;
            fetch(`/selectPot?id=${id}`);
        }

        function updateDashboard() {
            fetch('/status')
                .then(response => response.json())
                .then(data => {
                    document.getElementById('valTemp').innerText = data.temp.toFixed(1) + " °C";
                    document.getElementById('valHum').innerText = data.hum.toFixed(1) + " %";

                    const now = new Date().toLocaleTimeString();
                    if(tempChart.data.labels.length > 10) { tempChart.data.labels.shift(); tempChart.data.datasets[0].data.shift(); }
                    tempChart.data.labels.push(now); tempChart.data.datasets[0].data.push(data.temp); tempChart.update();

                    document.getElementById('valDist').innerText = data.dist.toFixed(2) + " cm";
                    const doorBox = document.getElementById('statusDoor');
                    if(data.dist < 20.0) { doorBox.innerText = "Estado de la Puerta: ABIERTA"; doorBox.className = "alert-box alert-on"; }
                    else { doorBox.innerText = "Estado de la Puerta: CERRADA"; doorBox.className = "alert-box alert-off"; }

                    document.getElementById('valLdr').innerText = data.ldr;
                    document.getElementById('valPir').innerText = data.pir ? "¡MOVIMIENTO!" : "No detectado";
                    const octavoBox = document.getElementById('statusOctavo');
                    if(data.octavoLed === 1) { octavoBox.innerText = "Luz Automática: ENCENDIDA"; octavoBox.className = "alert-box alert-on"; }
                    else { octavoBox.innerText = "Luz Automática: APAGADA"; octavoBox.className = "alert-box alert-off"; }

                    for(let i=0; i<7; i++) document.getElementById('led' + i).checked = (data.leds[i] === 1);
                }).catch(err => console.log("Error de polling:", err));
        }

        setInterval(updateDashboard, 2000);
        window.onload = updateDashboard;
    </script>
</body>
</html>
)rawliteral";

void handleRoot() {
    server.send(200, "text/html", DASHBOARD_HTML);
}

void handleLedToggle() {
    if (server.hasArg("id") && server.hasArg("state")) {
        int index = server.arg("id").toInt();
        bool state = server.arg("state") == "1";
        setLedState(index, state);
        server.send(200, "text/plain", "OK");
    } else {
        server.send(400, "text/plain", "Bad Request");
    }
}

void handleGeneralToggle() {
    if (server.hasArg("state")) {
        bool state = server.arg("state") == "1";
        setAllLedsState(state);
        server.send(200, "text/plain", "OK");
    } else {
        server.send(400, "text/plain", "Bad Request");
    }
}

void handleSelectPot() {
    if (server.hasArg("id")) {
        ledSeleccionadoPorWeb = server.arg("id").toInt();
        server.send(200, "text/plain", "OK");
    } else {
        server.send(400, "text/plain", "Bad Request");
    }
}

void handleGetStatus() {
    String json = "{";
    json += "\"temp\":" + String(currentData.temperatura) + ",";
    json += "\"hum\":" + String(currentData.humedad) + ",";
    json += "\"dist\":" + String(currentData.distanciaUltra) + ",";
    json += "\"ldr\":" + String(currentData.luzAmbiente) + ",";
    json += "\"pir\":" + String(currentData.movimientoDetectado ? 1 : 0) + ",";
    json += "\"octavoLed\":" + String(currentData.activarLuzAutomatica ? 1 : 0) + ",";
    json += "\"leds\":[";
    for(int i = 0; i < 7; i++) {
        json += String(getLedState(i) ? 1 : 0);
        if(i < 6) json += ",";
    }
    json += "]";
    json += "}";
    server.send(200, "application/json", json);
}

void initWebServer() {
    server.on("/", handleRoot);
    server.on("/toggleLed", handleLedToggle);
    server.on("/toggleGeneral", handleGeneralToggle);
    server.on("/selectPot", handleSelectPot);
    server.on("/status", handleGetStatus);
    server.begin();
}

void handleClientRequests() {
    server.handleClient();
}

int getSelectedLedForPot() {
    return ledSeleccionadoPorWeb;
}