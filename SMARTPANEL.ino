
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "SPEEDI_SMART_PANEL";
const char* password = "PUT_YOUR_PASS_HERE";

WebServer server(80);

const int ledPins[] = {18, 19, 23, 25};
bool ledStates[] = {false, false, false, false};

String webpage() {
  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>Speedi Smart Panel</title>
    <style>
      body {
        background: #080d1b;
        color: white;
        font-family: Arial;
        text-align: center;
        padding: 20px;
      }
      h1 { color: #00d9ff; }
      .card {
        background: #151f35;
        padding: 20px;
        margin: 15px auto;
        max-width: 350px;
        border-radius: 15px;
      }
      button {
        background: #087cff;
        color: white;
        border: 0;
        padding: 13px 30px;
        border-radius: 10px;
        font-size: 17px;
      }
      .on { background: #00b878; }
    </style>
  </head>
  <body>
    <h1>⚡ SPEEDI SMART PANEL</h1>
    <p>ESP32 Control Dashboard</p>
  )rawliteral";

  for (int i = 0; i < 4; i++) {
    html += "<div class='card'>";
    html += "<h2>LED " + String(i + 1) + "</h2>";
    html += "<p>Status: ";
    html += ledStates[i] ? "ON" : "OFF";
    html += "</p><a href='/toggle?led=";
    html += String(i);
    html += "'><button class='";
    html += ledStates[i] ? "on" : "";
    html += "'>";
    html += ledStates[i] ? "TURN OFF" : "TURN ON";
    html += "</button></a></div>";
  }

  html += "</body></html>";
  return html;
}

void handleRoot() {
  server.send(200, "text/html", webpage());
}

void handleToggle() {
  if (server.hasArg("led")) {
    int led = server.arg("led").toInt();

    if (led >= 0 && led < 4) {
      ledStates[led] = !ledStates[led];
      digitalWrite(ledPins[led], ledStates[led] ? HIGH : LOW);
    }
  }

  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 4; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  WiFi.softAP(ssid, password);

  Serial.println("Speedi Smart Panel Started!");
  Serial.print("Dashboard: http://");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);

  server.begin();
}

void loop() {
  server.handleClient();
}
