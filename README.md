# Guardian ESP32 Night Security System

Detects motion at night and triggers a loud siren. Camera capture is available
as an optional endpoint. The ESP32 is the brain; all sensors and outputs plug in.

---

## Architecture

```
guardian-esp32/
├── CMakeLists.txt
└── main/
    ├── CMakeLists.txt
    ├── include/
    │   ├── config.h       ← all pin & timing constants (edit here only)
    │   ├── guardian.h     ← system state machine API
    │   ├── pir.h          ← PIR motion sensor API
    │   ├── ldr.h          ← light sensor (LDR) API
    │   ├── alarm.h        ← siren / buzzer API
    │   └── camera.h       ← camera capture API
    └── src/
        ├── main.c         ← app_main entry point
        ├── guardian.c     ← state machine: STANDBY → ARMED → DETECTED → COOLDOWN
        ├── pir.c          ← reads HC-SR501 PIR output via GPIO
        ├── ldr.c          ← reads LDR voltage via ADC (determines day/night)
        ├── alarm.c        ← LEDC PWM siren, alternates 800 Hz ↔ 2400 Hz
        └── camera.c       ← ESP32-CAM frame capture (disabled by default)
```

### State Machine

```
         daylight                      daylight
STANDBY ─────────→  ARMED  ─motion→  DETECTED  ──15s──→  COOLDOWN
   ↑       night       ↑                              30s     │
   └────────────────────────────────────────────────────────────┘
```

---

## Hardware

### Required Components

| Part              | Purpose                        |
|-------------------|--------------------------------|
| ESP32 DevKit      | Main controller (brain)        |
| HC-SR501 PIR      | Motion detection               |
| LDR + 10 kΩ       | Day/night detection            |
| Active buzzer     | Siren output                   |
| NPN transistor    | Drive buzzer from GPIO current |
| 1 kΩ resistor     | Transistor base resistor       |

### Wiring

**PIR Sensor (HC-SR501)**
```
HC-SR501 VCC  →  5V
HC-SR501 GND  →  GND
HC-SR501 OUT  →  GPIO 27
```

**LDR voltage divider (pull-up topology → high ADC = dark)**
```
3.3V  →  10 kΩ  →  GPIO 34  →  LDR  →  GND
```

**Buzzer via NPN transistor (BC547 / 2N2222)**
```
GPIO 26  →  1 kΩ  →  Base
                      Collector  →  Buzzer (+)  →  5V
                      Emitter    →  GND
Buzzer () → GND
```
Driving through a transistor allows the buzzer to draw its full current
from the 5V rail instead of the 12 mA GPIO limit.

**Status LED (built-in)**
```
GPIO 2  (onboard LED, no external component needed)
```

---

## Build & Flash

```bash
idf.py set-target esp32
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

Requires **ESP-IDF v5.x**.

---

## Enabling the Camera

1. Uncomment `#define CFG_CAMERA_ENABLED` in `main/include/config.h`
2. Uncomment `esp_camera` in `main/CMakeLists.txt` REQUIRES list
3. Add the `esp32-camera` component:
   ```bash
   idf.py add-dependency "espressif/esp32-camera"
   ```
4. Use an **AI-Thinker ESP32-CAM** module (pins are pre-mapped in `config.h`)
5. When camera is active, reassign `CFG_PIR_GPIO` and `CFG_BUZZER_GPIO`
   to free pins — camera occupies GPIO 26, 27, 34, 35, 36, 39

Extend `camera_capture()` in `camera.c` to transmit frames over WiFi,
save to SD card, or stream MJPEG — the hook is clearly marked with a TODO.

---

## Tuning

All adjustable values live in `config.h`:

| Constant              | Default | Effect                              |
|-----------------------|---------|-------------------------------------|
| `CFG_NIGHT_THRESHOLD` | 2048    | LDR ADC level that means "dark"     |
| `CFG_ALARM_MS`        | 15000   | How long siren runs (ms)            |
| `CFG_COOLDOWN_MS`     | 30000   | Wait time before rearming (ms)     |
| `CFG_SIREN_LOW_HZ`    | 800     | Low pitch of siren sweep            |
| `CFG_SIREN_HIGH_HZ`   | 2400    | High pitch of siren sweep           |
| `CFG_SIREN_STEP_MS`   | 300     | How fast the pitch alternates       |
