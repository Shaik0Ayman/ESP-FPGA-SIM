#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <ArduinoJson.h>

#include "PinMap.h"
#include "LogicEngine.h"
#include "WebInterface.h"

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

struct LogicRule
{
  int output;
  String expression;
};
std::vector<LogicRule> rules;

void notifyPins()
{ // To show all the pin states on the web UI
  // Build a JSON object with both numeric pin keys (e.g. "19")
  // and letter keys for inputs (A..G) so the web UI can update
  // both the numeric output display and the input letter display.
  StaticJsonDocument<512> doc;

  // inputs: also publish letter keys (A,B,...) in order of inputPins
  size_t inCount = sizeof(inputPins) / sizeof(inputPins[0]);
  for (size_t i = 0; i < inCount; ++i)
  {
    int pin = inputPins[i];
    char keyNum[6];
    itoa(pin, keyNum, 10);
    int val = digitalRead(pin);
    doc[keyNum] = val;
    // publish letter name as well (A..G)
    char keyLetter[2] = {char('A' + i), '\0'};
    doc[keyLetter] = val;
  }

  // outputs: publish numeric keys only
  size_t outCount = sizeof(outputPins) / sizeof(outputPins[0]);
  for (size_t i = 0; i < outCount; ++i)
  {
    int pin = outputPins[i];
    char keyNum[6];
    itoa(pin, keyNum, 10);
    doc[keyNum] = digitalRead(pin);
  }

  String msg;
  serializeJson(doc, msg);
  ws.textAll(msg);
}

void setup()
{
  Serial.begin(115200);
  WiFi.softAP("ESP32_FPGASim", "12345678");          // ssid and password for AP
  Serial.println("WiFi AP started: ESP32_LogicSim"); // it works

  // Ze PINS
  for (int pin : inputPins)
    pinMode(pin, INPUT_PULLDOWN);
  for (int pin : outputPins)
    pinMode(pin, OUTPUT);

  // Web server routes to find the fucking files
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *req)
            { req->send_P(200, "text/html", MAIN_HTML); });
  server.on("/style.css", HTTP_GET, [](AsyncWebServerRequest *req)
            { req->send_P(200, "text/css", MAIN_CSS); });
  server.on("/script.js", HTTP_GET, [](AsyncWebServerRequest *req)
            { req->send_P(200, "application/javascript", MAIN_JS); });

  // API to that i just learnt from stackoverflow to update logic rules
  server.on("/updateLogic", HTTP_POST, [](AsyncWebServerRequest *req) {}, NULL, [](AsyncWebServerRequest *req, uint8_t *data, size_t len, size_t, size_t)
            {
              DynamicJsonDocument doc(1024);
              deserializeJson(doc, data);
              rules.clear();
              for (JsonObject obj : doc["rules"].as<JsonArray>()) {
                LogicRule r;
                r.output = obj["output"].as<int>();
                r.expression = obj["expression"].as<String>();
                rules.push_back(r);
              }
              req->send(200, "text/plain", "Logic updated");
              Serial.println("Logic updated with " + String(rules.size()) + " rules"); });

  // start the webspocket
  server.addHandler(&ws);
  server.begin();
  Serial.println("Server started!");
}

void loop()
{
  for (auto &r : rules)
  {
    evaluateLogic(r.expression, r.output);
  }
  notifyPins();
  delay(100); // adjust if you want to kill your esp
}
