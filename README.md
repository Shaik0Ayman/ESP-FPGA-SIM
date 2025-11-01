# ESP-FPGA-SIM

ESP-FPGA-SIM is a small educational project that turns an ESP32 into a tiny FPGA-like logic simulator.
This helps in learning Digital logic without a expensive FPGA board.
The ESP hosts a webpage where gates can be directly programed using simple VHDL.
The GPIO is used for inputs/Outputs.

## Highlights

- Live web UI served by the ESP32 (or open the `webpage/` files locally for development)
- VHDL translator for simple concurrent signal assignments (auto-convert to boolean expressions)
- Browser-side preview (simulate inputs) and upload of logic rules to the ESP32
- Small, self-contained evaluator on the ESP32 that evaluates expressions and drives outputs

## Quick summary

- AP SSID (softAP): `ESP32_FPGASim`
- AP password: `12345678`
- Websocket endpoint: `/ws`
- Upload logic API: `POST /updateLogic` (JSON: { rules: [ { output: <pin>, expression: "(A&B)|!C" } ] })

## Files & structure

- `ESP32_LogicSim.ino` — main sketch: sets up WiFi softAP, HTTP server, websocket, receives rules and runs the main loop.
- `LogicEngine.h` — expression parser/evaluator (infix -> postfix, evaluates boolean ops, reads input pins and writes outputs).
- `PinMap.h` — arrays defining `inputPins[]` and `outputPins[]` used throughout the project.
- `WebInterface.h` — HTML/CSS/JS embedded as PROGMEM strings (served from the ESP32 firmware for standalone use).
- `webpage/` — same web UI provided as static files (`index.html`, `script.js`, `style.css`) for local editing and preview.

## Pin mapping

The pin layout is defined in `PinMap.h`. Current defaults:

- Inputs (A..G): `inputPins[] = {26, 27, 25, 33, 32, 35, 34}`
- Outputs: `outputPins[] = {19, 18, 5, 17, 16, 4, 0, 2}`

Note: Inputs map to letters A..G in order (A → 26, B → 27, ...). Output pins are full GPIO numbers you map to VHDL signals (for example `P19` maps to pin 19 if you use that naming convention).

Caution: Some pins on ESP32 are boot-related or input-only (e.g., GPIO0, GPIO2 affect boot mode; GPIO34/35 are input-only). Double-check your hardware wiring and change `PinMap.h` if needed.

## Supported operators

The evaluator (both browser and ESP code) supports these operators (case-insensitive in VHDL translator):

- AND  → `&`
- OR   → `|`
- XOR  → `^`
- NOT  → `!`
- NAND → `~&` (represented in the translator/evaluator)
- NOR  → `~|`
- XNOR → `~^`

Examples:

- Rule object: { "output": 19, "expression": "(A&B) | !C" }
- VHDL concurrent assignment: `P19 <= (A and B) or not C;` (translator converts to our expression format)

## How to use

1. Build & flash the sketch to an ESP32 using Arduino IDE or PlatformIO. The project uses standard libraries: WiFi, ESPAsyncWebServer, AsyncTCP, ArduinoJson. Ensure these are installed in your environment.

2. Boot the ESP32. It will start a soft AP named `ESP32_FPGASim` (password `12345678`). Connect a phone or laptop to that AP.

3. Open a browser and navigate to `http://192.168.4.1/` (or just open the root page after connecting) to use the web UI. The UI will show input pins A..G, allow adding rules or translating VHDL, preview outputs and upload rules.

4. In the web UI you can:
	- Add logic rules manually (pick an output pin and enter an expression)
	- Paste simple concurrent VHDL assignments and click Translate → the UI will auto-map signals like `P19` to pin 19 if available
	- Preview results by toggling simulated inputs
	- Upload rules to the device; the ESP evaluates rules continuously and updates the output GPIOs.

## API / Websocket

- GET `/` — main page (served from PROGMEM or from `webpage/` files depending on the build).
- GET `/style.css` and `/script.js` — static web assets.
- POST `/updateLogic` — accepts JSON: `{ "rules": [ { "output": <pin>, "expression": "..." } ] }`. The server replaces the rules and returns 200.
- Websocket `/ws` — ESP sends a JSON object with pin states (numeric keys like `"19": 1` and letter keys `"A": 1`) so the UI can update pins live.

## Development vs embedded UI

- `WebInterface.h` contains the same HTML/CSS/JS embedded and served from the ESP's flash (PROGMEM). Use this to run the UI from the ESP without external hosting.
- The `webpage/` folder contains the files for local editing and quick preview. If you open `webpage/index.html` locally, the JS expects the same API paths but uses `/webpage/` paths for assets — use the static files for local dev and the embedded version for the device.

## Example VHDL translation

Paste this into the VHDL textarea in the UI:

```
P19 <= (A and B) or not C;
P18 <= A xor B;
```

Translate → map outputs if necessary → upload.

## Implementation notes & caveats

- The evaluator uses a simple shunting-yard (infix→postfix) algorithm. It expects expressions made of single-letter inputs (A..G), parentheses, and supported operators.
- Inputs are read with `digitalRead()` and for the sketch are configured with `INPUT_PULLDOWN`. If you wire external switches, make sure the line idles the correct way for your hardware.
- The code currently uses `delay(100)` in the main loop to control evaluation frequency — lower values use more CPU and power.
- Boot-sensitive pins: Using GPIO0, GPIO2, GPIO15 (etc.) for outputs may affect the ESP boot mode. Check the ESP32 datasheet when changing `outputPins`.

## Build and dependencies

Required Arduino libraries (install via Library Manager or PlatformIO):

- WiFi (built-in)
- ESPAsyncWebServer
- AsyncTCP
- ArduinoJson

If you use PlatformIO, add these libs to `platformio.ini` or install them via the library manager in Arduino IDE.

## File-by-file reference

- `ESP32_LogicSim.ino` — main program flow: WiFi softAP, server endpoints, websocket and rule handling. See `notifyPins()` to understand the JSON status messages sent to clients.
- `LogicEngine.h` — contains `simplify()`, `infixToPostfix()`, `evaluatePostfix()` and `evaluateLogic(expr, outPin)` which runs the result onto a GPIO.
- `PinMap.h` — edit this to change which pins correspond to A..G and which are candidate outputs.
- `WebInterface.h` — embedded static web UI strings (MAIN_HTML, MAIN_CSS, MAIN_JS) used by the sketch.
- `webpage/` — alternate, editable copy of the UI files for local development and preview.

## Troubleshooting

- If the UI doesn't show live output updates, ensure the websocket connects: the page attempts `ws://<host>/ws`. When using the embedded UI served by the ESP, this should connect automatically.
- If outputs don't change after uploading rules, open Serial to inspect messages — the sketch prints a line when logic is updated. Also ensure your expressions use the supported syntax.

## License

Assumed MIT License for this repo. If you prefer a different license, update `LICENSE` accordingly.

## Next steps (suggested)

- Add a small CLI test harness (unit tests) for `LogicEngine` conversions and evaluation.
- Add a `platformio.ini` or sample Arduino `boards` notes to make flashing easier.
- Add examples folder with sample VHDL files mapped to outputs for quick demos.

---

If you want, I can: generate a `platformio.ini` for this project, add a sample `LICENSE` (MIT), and create a short unit-test harness (a small Arduino-style test or a native test for the expression parsing). Which would you like me to do next?
