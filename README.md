#  Smart Predictive Maintenance System

An ESP32-based IoT predictive maintenance system for real-time machine condition monitoring, fault detection, automatic machine shutdown, and remote alerts.

## 📌 Project Overview

This project monitors the operating condition of a machine using temperature, current, and vibration parameters.

The ESP32 continuously collects sensor data and calculates the machine health condition. When an abnormal condition is detected, the system identifies the fault, provides a maintenance recommendation, activates local alarms, disconnects the simulated machine through a relay, and sends a notification through Blynk IoT.

The complete system was designed and tested using the Wokwi simulator.

## 🚀 Features

- 🌡️ Real-time temperature monitoring
- ⚡ Current monitoring
- 📳 Vibration monitoring
- 💚 Machine health calculation
- ⚠️ Warning and fault detection
- 🔍 Exact fault identification
- 🛠️ Maintenance recommendations
- 🔴 RGB LED status indication
- 🔔 Buzzer alarm
- 📟 16×2 I2C LCD display
- ⚡ Automatic machine shutdown using relay
- ☁️ Blynk IoT cloud monitoring
- 📱 Push notifications
- 📊 Real-time sensor dashboard
- 🖥️ Wokwi simulation

## 🏗️ System Architecture

```text
             ┌─────────────────────┐
             │   Temperature       │
             │      DHT22          │
             └──────────┬──────────┘
                        │
             ┌──────────▼──────────┐
             │                     │
             │       ESP32         │
             │                     │
             │  Health Calculation │
             │  Fault Detection    │
             │  Decision Making    │
             │                     │
             └──────┬───────┬──────┘
                    │       │
          ┌─────────┘       └──────────┐
          │                            │
   ┌──────▼──────┐              ┌──────▼──────┐
   │   Current   │              │  Vibration  │
   │   Sensor    │              │   Sensor    │
   └─────────────┘              └─────────────┘
                    │
        ┌───────────┼────────────┐
        │           │            │
        ▼           ▼            ▼
     Buzzer      RGB LED       LCD
        │
        │
        ▼
     Relay
        │
        ▼
 Simulated Machine
        │
        ▼
   Machine OFF
   During Fault

             ESP32
                │
                ▼
          Wi-Fi / Internet
                │
                ▼
          Blynk IoT Cloud
          ┌─────┴─────┐
          ▼           ▼
       Dashboard   Push Alert
```

## 🔧 Hardware Components

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| DHT22 | Temperature measurement |
| Current Sensor | Current monitoring |
| Vibration Sensor | Machine vibration monitoring |
| 16×2 I2C LCD | Local status display |
| RGB LED | Machine condition indication |
| Buzzer | Fault alarm |
| Relay Module | Simulated machine shutdown |
| LED + Resistor | Simulated machine/load |

## 💻 Software & Tools

- Arduino IDE
- Embedded C/C++
- ESP32
- Wokwi Simulator
- Blynk IoT
- Wi-Fi

## ⚙️ Fault Detection

The system classifies machine conditions based on sensor values.

| Parameter | Warning | Fault |
|---|---:|---:|
| Temperature | > 38°C | > 45°C |
| Current | > 55 | > 70 |
| Vibration | > 50 | > 65 |

### Example Faults

**High Temperature**

Recommendation:

```text
Check Cooling Fan
```

**High Current**

Recommendation:

```text
Reduce Motor Load
```

**High Vibration**

Recommendation:

```text
Inspect Bearings
```

## 🚨 Fault Response

When a critical fault is detected:

1. ESP32 identifies the fault.
2. Machine health is reduced.
3. RGB LED changes to red.
4. Buzzer is activated.
5. LCD displays the fault.
6. Maintenance recommendation is generated.
7. Relay disconnects the simulated machine.
8. Blynk dashboard updates.
9. Push notification is sent to the mobile application.

The ESP32 remains powered so that monitoring and communication continue after the machine load is disconnected.

## ☁️ Blynk IoT Dashboard

The Blynk dashboard provides real-time monitoring of:

- Temperature
- Current
- Vibration
- Machine health
- Machine status
- Fault information
- Maintenance recommendation


## 📁 Project Structure

```text
IoT-Predictive-Maintenance-System/
│
├── README.md
├── LICENSE
│
├── images/
│   ├── circuit.png
│   ├── dashboard.png
│   ├── notification.jpg
│   └── lcd.jpg
│
├── wokwi/
│   ├── diagram.json
│   ├── sketch.ino
│   └── libraries.txt
│
├── docs/
│   ├── BlockDiagram.pdf
│   ├── CircuitDiagram.pdf
│   └── ProjectReport.pdf
│
└── code/
    └── PredictiveMaintenance.ino
```

## 🧪 Testing

The system was tested under different simulated operating conditions:

| Condition | Expected Response |
|---|---|
| Normal temperature/current/vibration | Machine operates normally |
| Increased temperature | Temperature warning/fault |
| Increased current | Over-current warning/fault |
| Increased vibration | High-vibration warning/fault |
| Critical fault | Relay disconnects simulated machine |
| Fault condition | Blynk push notification |

## 🔮 Future Improvements

- Machine learning-based fault prediction
- Remaining Useful Life estimation
- Historical fault database
- Advanced vibration analysis
- Industrial sensors
- MQTT/SCADA integration
- Real-time predictive analytics
- Cloud data logging

## 🎯 Applications

- Industrial motors
- Pumps
- Conveyor systems
- Manufacturing equipment
- Small industrial machines
- Equipment condition monitoring
- ## simulation link : https://wokwi.com/projects/471357751329523713

