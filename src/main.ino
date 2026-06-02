#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);

// Access Point credentials
const char* ap_ssid = "ESP32-SEC-LAB";
const char* ap_password = "12345678";

// convert encryption
String enc(wifi_auth_mode_t e) {

  if (e == WIFI_AUTH_OPEN) return "OPEN";
  if (e == WIFI_AUTH_WEP) return "WEP";
  if (e == WIFI_AUTH_WPA_PSK) return "WPA";
  if (e == WIFI_AUTH_WPA2_PSK) return "WPA2";
  if (e == WIFI_AUTH_WPA3_PSK) return "WPA3";

  return "UNK";
}

// JSON API
void handleAPI() {

  int n = WiFi.scanNetworks();

  String json = "[";

  for (int i = 0; i < n; i++) {

    json += "{";
    json += "\"ssid\":\"" + WiFi.SSID(i) + "\",";
    json += "\"rssi\":" + String(WiFi.RSSI(i)) + ",";
    json += "\"channel\":" + String(WiFi.channel(i)) + ",";
    json += "\"enc\":\"" + enc(WiFi.encryptionType(i)) + "\"";
    json += "}";

    if (i < n - 1) json += ",";
  }

  json += "]";

  server.send(200, "application/json", json);
}

// Web dashboard
void handleRoot() {

  String html;

  html += "<html><head>";
  html += "<meta name=viewport content=width=device-width, initial-scale=1>";
  html += "<title>ESP32 LAB</title>";

  html += "<style>";
  html += "body{font-family:Arial;background:#0f0f0f;color:white;text-align:center;}";
  html += "table{margin:auto;width:90%;border-collapse:collapse;}";
  html += "td,th{border:1px solid #333;padding:8px;}";
  html += "th{background:#222;}";
  html += "</style>";

  html += "</head><body>";

  html += "<h2>ESP32 WiFi Security Lab</h2>";

  html += "<p><a href=/api style=color:#00ffcc>API JSON</a></p>";

  int n = WiFi.scanNetworks();

  html += "<table>";
  html += "<tr><th>#</th><th>SSID</th><th>RSSI</th><th>CH</th><th>SEC</th></tr>";

  for (int i = 0; i < n; i++) {

    String ssid = WiFi.SSID(i);
    if (ssid == "") ssid = "hidden";

    html += "<tr>";
    html += "<td>" + String(i + 1) + "</td>";
    html += "<td>" + ssid + "</td>";
    html += "<td>" + String(WiFi.RSSI(i)) + "</td>";
    html += "<td>" + String(WiFi.channel(i)) + "</td>";
    html += "<td>" + enc(WiFi.encryptionType(i)) + "</td>";
    html += "</tr>";
  }

  html += "</table>";
  html += "<p>refresh page to rescan</p>";
  html += "</body></html>";

  server.send(200, "text/html", html);
}

void setup() {

  Serial.begin(115200);

  WiFi.mode(WIFI_AP_STA);

  // Start Access Point
  WiFi.softAP(ap_ssid, ap_password);

  Serial.println("AP started");
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  // routes
  server.on("/", handleRoot);
  server.on("/api", handleAPI);

  server.begin();
}

void loop() {
  server.handleClient();
}
