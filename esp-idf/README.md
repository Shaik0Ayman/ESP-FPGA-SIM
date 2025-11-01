# ESP32_LogicSim — native ESP-IDF port (survivor edition)

Welcome to the `esp-idf/` folder — home of the version of this project that I ported, debugged, cursed at, and (eventually) made behave. It now runs natively under ESP-IDF with no Arduino glue. This README tells you what I changed, how to build it, and where I cried. (Sleep is optional)

What you'll find here

- `CMakeLists.txt` — top-level CMake for ESP-IDF (has only 3 lines lol)
- `main/CMakeLists.txt` — registers the `main` component
- `main/main.cpp` — the native ESP-IDF application (WiFi SoftAP, HTTP server, rule evaluator task)
- `main/LogicEngine.h` — expression parser & evaluator rewritten in standard C++ and using ESP-IDF GPIO APIs
- `main/PinMap.h` — input/output pin map (please check these unless you enjoy surprises)
- `main/WebInterface.h` — the HTML/CSS/JS served by the device (embedded as C strings)

What this port does (short version)

- Boots and configures GPIOs per `main/PinMap.h`.
- Launches a WiFi SoftAP called `ESP32_FPGASim` (pw: `12345678`).
- Serves a tiny web UI and endpoints:
  - `GET /` → HTML UI
  - `GET /style.css` → CSS
  - `GET /script.js` → JS
  - `GET /pins` → JSON with current pin states (A..G plus numeric pins)
  - `POST /updateLogic` → upload logic rules in JSON
- Evaluates your logic rules periodically (~100 ms) and drives output pins accordingly.

Dependencies

- ESP-IDF (use the version you trust/not-too-old). This code uses `esp_http_server` and `cJSON` (both bundled with ESP-IDF).
- No Arduino core required. No AsyncTCP/ESPAsyncWebServer witchcraft here — we survived without it.

Build and flash (PowerShell) — the straightforward ritual

1. Open PowerShell with ESP-IDF environment initialized (the one that already made you set up PATH and friends).

2. Run these commands:

```powershell
cd '~\ESP-FPGA-SIM\esp-idf'
idf.py set-target esp32
idf.py menuconfig
idf.py build
idf.py -p <PORT> flash monitor
```

Replace `<PORT>` with the COM port your ESP32 answers on. If you forget, the ESP will not explode — it will simply refuse to cooperate.

Practical warnings (read these or suffer)

- `main/PinMap.h` defines inputs and outputs. Some pins are input-only (GPIO34/35/etc.) and some affect boot mode (GPIO0, GPIO2, GPIO15). If you wire an output to a boot pin you will get to know your bootloader personally.
- The web UI is embedded in `WebInterface.h` as C strings to keep things simple. If you want to edit the UI frequently, tell me and I'll move it into LittleFS so you can push files without rebuilding the firmware. (i was too lazy to this and i dont trust my cheap esp)
- The client JS prefers WebSockets but will poll `GET /pins` if WebSockets are not available. Polling is less sexy but much more reliable during the early morning debugging session.

If it breaks (and it might)

- Capture `idf.py build` output and send it to me. I will read it and make it hurt less.
- If flashing fails (because you're dumb), make sure the pins used for outputs won't pull the ESP into a funny boot mode. If in doubt, temporarily remove external connections and try again.

# Monsters Spent 
8 Monsters worth of code (3 all nighters)

