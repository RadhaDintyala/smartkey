#include <WiFi.h>
#include <WebServer.h>

// 1. Replace with your network credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// 2. Random Pins Chosen
const int outputPin = 2;   // GPIO 2 (Usually the onboard blue LED)
const int sensorPin = 34;  // GPIO 34 (Analog input-only pin)

// Create a web server object on port 80
WebServer server(80);

// Variable to track output state
bool ledState = false;

// 3. HTML & JavaScript for the Web App
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>ESP32 Control App</title>
  <style>
    body { font-family: Arial, sans-serif; text-align: center; margin-top: 50px; background: #f4f4f9; color: #333; }
    .card { background: white; max-width: 350px; margin: auto; padding: 20px; border-radius: 12px; box-shadow: 0 4px 8px rgba(0,0,0,0.1); }
    button { padding: 15px 30px; font-size: 18px; border: none; border-radius: 8px; cursor: pointer; color: white; transition: 0.2s; }
    .btn-on { background-color: #28a745; }
    .btn-off { background-color: #dc3545; }
    .sensor-box { margin-top: 25px; font-size: 20px; padding: 15px; background: #eef2f5; border-radius: 8px; }
  </style>
</head>
<body>
  <div class="card">
    <h2>ESP32 Web App</h2>
    <p>GPIO 2 Output Control</p>
    <button id="toggleBtn" class="btn-off" onclick="toggleLED()">Turn ON</button>
    
    <div class="sensor-box">
      <strong>GPIO 34 Reading:</strong> <span id="sensorVal">0</span>
    </div>
  </div>

  <script>
    function toggleLED() {
      fetch('/toggle')
        .then(response => response.text())
        .then(state => {
          const btn = document.getElementById('toggleBtn');
          if (state === 'ON') {
            btn.innerText = 'Turn OFF';
            btn.className = 'btn-on';
          } else {
            btn.innerText = 'Turn ON';
            btn.className = 'btn-off';
          }
        });
    }

    // Automatically fetch sensor data every 2 seconds
    setInterval(() => {
      fetch('/sensor')
        .then(response => response.text())
        .then(data => {
          document.getElementById('sensorVal').innerText = data;
        });
    }, 2000);
  </script>
</body>
</html>
)rawliteral";

// 4. Route Handlers
void handleRoot() {
  server.send(200, "text/html", index_html);
}

void handleToggle() {
  ledState = !ledState;
  digitalWrite(outputPin, ledState ? HIGH : LOW);
  server.send(200, "text/plain", ledState ? "ON" : "OFF");
}

void handleSensor() {
  int val = analogRead(sensorPin);
  server.send(200, "text/plain", String(val));
}

void setup() {
  Serial.begin(115200);
  
  pinMode(outputPin, OUTPUT);
  digitalWrite(outputPin, LOW);
  pinMode(sensorPin, INPUT);

  // Connect to Wi-Fi
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.print("Open your browser and go to: http://");
  Serial.println(WiFi.localIP());

  // Define Web App endpoints
  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);
  server.on("/sensor", handleSensor);

  // Start the server
  server.begin();
}

void loop() {
  server.handleClient();
}