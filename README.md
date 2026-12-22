
# Smart Manhole Alert System

Theme: Environment & Waste Management
Problem: Blocked Drains Flood the Streets

Drains block, manholes overflow, and nobody knows until the street floods. Our idea: a smart manhole node that senses rising water, relieves it and alerts the authority.

## The Problem
1. Waste and silt block the drain
2. Water backs up in the manhole
3. Street and homes flood
4. Authority hears only after complaints

Who it hurts:
- Residents: sewage-mixed water enters homes and shops
- Commuters: flooded roads stop traffic
- Municipal staff: blocks are found late and cleared in emergency

## How It Works

### System Block Diagram
Float Sensor 1 (F1 - Warning) + Float Sensor 2 (F2 - Critical) -> ESP32 -> Relay Module + GSM Module -> Solenoid Valve + SMS to Authority

ESP32 reads sensors, decides level, triggers actions.
Power Supply: 5V, 12V, dedicated GSM rail.

### Levels & Actions

| Level | F1 | F2 | System Action |
| --- | --- | --- | --- |
| NORMAL | Open | Open | Monitor only |
| WARNING | Closed | Open | Solenoid valve opens + SMS "Warning" |
| CRITICAL | Closed | Closed | Valve stays open + SMS "Critical" to authority |

- F1 wet: valve opens + warning SMS
- F1 and F2 wet: valve stays open + critical SMS

### Sensor Layout
- F1 - Warning: lower float
- F2 - Critical: upper float
- Keep a clear gap between F1 and F2 to avoid false triggers

### Float Wiring
- One wire -> ESP32 GPIO, other wire -> GND (INPUT_PULLUP)
- F1 -> GPIO 32
- F2 -> GPIO 33

### On-site Setup
Floats hang in the manhole shaft. Electronics sit above ground in a sealed control box - ESP32 + Relay + GSM. Solenoid valve connects to relief line / relief tank / storm drain.

## Components Used
- ESP32
- 2x Float Sensors
- 2-Channel Relay Module
- Solenoid Valve
- GSM Module (SIM + antenna)
- Breadboard
- Power Supply 12V 2A

## Why This Design?
- Why float sensors? Cheap, simple and reliable in dirty water. Ultrasonic level sensing is our upgrade.
- What if no internet? GSM sends SMS over mobile network, so no Wi-Fi or internet needed.
- False alarms? Alert fires only if float stays wet for a few seconds; critical needs both floats.
- Who gets alert? Drainage / sanitation officer. Number stored in ESP32, more can be added.
- What does valve do? Opens at warning level and sends excess water to relief line, buying crew time.
- Scale to city? Each node adds its ID and location to SMS, so many nodes can feed one control room.

## Plan
1. Build: wire floats, relay, valve and GSM to ESP32
2. Test: raise water in a tank and watch each level react
3. Show: alert SMS arrives on authority phone

## Future Scope
- Add Node ID + Location in SMS
- Ultrasonic level sensing
- Dashboard for control room
