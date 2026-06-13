#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11

// ESP32 creates its own WiFi network
const char* ssid = "PoultryMonitor";
const char* password = "farm12345";

DHT dht(DHTPIN, DHTTYPE);
WebServer server(80);

float currentTemp = 0;
float currentHum = 0;
unsigned long lastUpdate = 0;

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Poultry Farm Monitor</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: 'Segoe UI', Tahoma, sans-serif;
            background: #1a1a2e;
            color: #fff;
            min-height: 100vh;
            display: flex;
            flex-direction: column;
            align-items: center;
            padding: 20px;
        }
        .header { text-align: center; margin-bottom: 30px; }
        .header h1 { font-size: 2em; color: #00d4aa; }
        .header p { color: #888; margin-top: 5px; }
        .cards {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 20px;
            width: 100%;
            max-width: 500px;
            margin-bottom: 30px;
        }
        .card {
            background: #16213e;
            border-radius: 15px;
            padding: 25px;
            text-align: center;
            border: 2px solid #0f3460;
        }
        .card-icon { font-size: 2.5em; margin-bottom: 10px; }
        .card-value {
            font-size: 2.5em;
            font-weight: bold;
            margin: 10px 0;
        }
        .card-label { color: #888; font-size: 0.9em; }
        .temp-normal { color: #00d4aa; }
        .temp-warning { color: #f39c12; }
        .temp-danger { color: #e74c3c; }
        .status {
            background: #16213e;
            border-radius: 15px;
            padding: 20px;
            width: 100%;
            max-width: 500px;
            text-align: center;
            border: 2px solid #0f3460;
        }
        .status-indicator {
            display: inline-block;
            width: 15px;
            height: 15px;
            border-radius: 50%;
            margin-right: 10px;
            animation: pulse 2s infinite;
        }
        .status-good { background: #00d4aa; }
        .status-bad { background: #e74c3c; }
        @keyframes pulse {
            0% { opacity: 1; } 50% { opacity: 0.5; } 100% { opacity: 1; }
        }
        .last-update { margin-top: 15px; color: #666; font-size: 0.85em; }
        .refresh-btn {
            margin-top: 20px;
            padding: 12px 30px;
            background: #00d4aa;
            color: #1a1a2e;
            border: none;
            border-radius: 25px;
            font-size: 1em;
            font-weight: bold;
            cursor: pointer;
        }
        .refresh-btn:hover { background: #00b894; }
        .wifi-info {
            margin-top: 20px;
            padding: 15px;
            background: #0f3460;
            border-radius: 10px;
            font-size: 0.85em;
            color: #aaa;
        }
    </style>
</head>
<body>
    <div class="header">
        <h1>🐔 Poultry Farm Monitor</h1>
        <p>Local Hotspot Mode - No Internet Required</p>
    </div>
    
    <div class="cards">
        <div class="card">
            <div class="card-icon">🌡️</div>
            <div class="card-value" id="temp">--</div>
            <div class="card-label">Temperature (°C)</div>
        </div>
        <div class="card">
            <div class="card-icon">💧</div>
            <div class="card-value" id="humidity" style="color: #3498db;">--</div>
            <div class="card-label">Humidity (%)</div>
        </div>
    </div>
    
    <div class="status">
        <span class="status-indicator status-good" id="status-dot"></span>
        <span id="status-text">Loading...</span>
        <div class="last-update" id="last-update">Last update: --</div>
        <button class="refresh-btn" onclick="fetchData()">Refresh Now</button>
    </div>
    
    <div class="wifi-info">
        <strong>Connection Info:</strong><br>
        WiFi: PoultryMonitor<br>
        Password: farm12345<br>
        URL: http://192.168.4.1
    </div>

    <script>
        async function fetchData() {
            try {
                const response = await fetch('/data');
                const data = await response.json();
                
                document.getElementById('temp').textContent = data.temp.toFixed(1);
                document.getElementById('humidity').textContent = data.hum.toFixed(1);
                
                const tempEl = document.getElementById('temp');
                const statusDot = document.getElementById('status-dot');
                const statusText = document.getElementById('status-text');
                
                tempEl.className = 'card-value';
                if (data.temp > 35) {
                    tempEl.style.color = '#e74c3c';
                    statusDot.className = 'status-indicator status-bad';
                    statusText.textContent = 'CRITICAL: Temperature Too High!';
                    statusText.style.color = '#e74c3c';
                } else if (data.temp > 32) {
                    tempEl.style.color = '#f39c12';
                    statusDot.className = 'status-indicator status-bad';
                    statusText.textContent = 'WARNING: Temperature Elevated';
                    statusText.style.color = '#f39c12';
                } else {
                    tempEl.style.color = '#00d4aa';
                    statusDot.className = 'status-indicator status-good';
                    statusText.textContent = 'System Normal';
                    statusText.style.color = '#00d4aa';
                }
                
                document.getElementById('last-update').textContent = 
                    'Last update: ' + data.time;
                    
            } catch (error) {
                document.getElementById('status-text').textContent = 'Connection Error';
            }
        }
        
        fetchData();
        setInterval(fetchData, 5000);
    </script>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

void handleData() {
  String json = "{\"temp\":" + String(currentTemp) + 
                ",\"hum\":" + String(currentHum) + 
                ",\"time\":\"" + String(millis()/1000) + "s ago\"}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  // Create WiFi hotspot
  WiFi.softAP(ssid, password);
  
  IPAddress IP = WiFi.softAPIP();
  Serial.println("\n=== POULTRY MONITOR HOTSPOT ===");
  Serial.print("WiFi Name: "); Serial.println(ssid);
  Serial.print("Password: "); Serial.println(password);
  Serial.print("Open browser and go to: http://"); Serial.println(IP);
  Serial.println("================================");
  
  // Web server routes
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
}

void loop() {
  server.handleClient();
  
  // Read sensor every 3 seconds
  if (millis() - lastUpdate > 3000) {
    currentTemp = dht.readTemperature();
    currentHum = dht.readHumidity();
    lastUpdate = millis();
    
    if (!isnan(currentTemp) && !isnan(currentHum)) {
      Serial.print("Temp: "); Serial.print(currentTemp);
      Serial.print("C | Hum: "); Serial.print(currentHum);
      Serial.println("%");
    }
  }
}