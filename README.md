# 🌱 Smart Plant Monitoring System

### An IoT-Based Real-Time Soil Moisture Monitoring and Plant Status Detection System

![ESP32](https://img.shields.io/badge/ESP32-Microcontroller-red?logo=espressif)
![MQTT](https://img.shields.io/badge/Protocol-MQTT-blue)
![Node--RED](https://img.shields.io/badge/Platform-Node--RED-orange?logo=nodered)
![Wokwi](https://img.shields.io/badge/Simulation-Wokwi-green)
![Status](https://img.shields.io/badge/Project-Completed-success)

## 📌 Overview

The **Smart Plant Monitoring System** is an IoT-based project designed to monitor simulated soil moisture conditions and identify when a plant requires watering.

The system uses an ESP32 microcontroller to acquire analog readings from a potentiometer, which acts as a simulated soil moisture sensor. These readings are converted into percentage values and transmitted through the MQTT communication protocol to a Node-RED environment.

Node-RED processes the incoming data using function-based processing and threshold detection logic. The processed information is then displayed through an interactive FlowFuse Dashboard 2.0 interface.

The system automatically identifies dry and sufficiently moist conditions based on a predefined moisture threshold of 30%.

This project demonstrates the integration of embedded systems, IoT communication, data processing and real-time dashboard visualization.

**Wokwi link: https://wokwi.com/projects/484774302220982273**

## 🎯 Project Objectives

- Develop an IoT-based plant monitoring system using ESP32.
- Simulate soil moisture variations using an analog potentiometer.
- Acquire and process analog input readings.
- Establish MQTT-based communication between ESP32 and Node-RED.
- Implement threshold-based decision-making logic.
- Visualize moisture readings through an interactive dashboard.
- Display plant watering status based on moisture conditions.
- Understand the integration of embedded systems with IoT platforms.

## 🏗️ System Architecture

The system follows a structured data communication and processing pipeline.

```text
       POTENTIOMETER
    (Simulated Soil Moisture)
              |
              v
            ESP32
       Analog Data Reading
              |
              v
      Moisture Conversion
         (0–100%)
              |
              v
        MQTT Protocol
              |
              v
       HiveMQ Broker
              |
              v
       Node-RED MQTT IN
              |
              v
         Function Node
       (Data Processing)
              |
              v
          Switch Node
      (30% Threshold Logic)
              |
        +-----+-----+
        |           |
        v           v
    Below 30%    30% or Above
        |           |
        v           v
  Water Needed   Soil Moist
        |           |
        +-----+-----+
              |
              v
     FlowFuse Dashboard 2.0
              |
       Moisture Gauge
       Plant Status
       Moisture History*
```

*Moisture History is an additional dashboard component where configured.*

## 🛠️ Technologies and Components

### Hardware and Simulation

| Component | Application |
|---|---|
| ESP32 | Microcontroller and analog data acquisition |
| Potentiometer | Simulated soil moisture input |
| Wokwi | Virtual circuit development and simulation |

### Software and Communication

| Technology | Application |
|---|---|
| Arduino C++ | ESP32 programming |
| MQTT | Lightweight messaging protocol |
| HiveMQ Public Broker | MQTT message transmission |
| Node-RED | Data processing and flow automation |
| FlowFuse Dashboard 2.0 | Real-time data visualization |
| PubSubClient | MQTT client library for ESP32 |

## 🔌 Hardware Configuration

The project uses an ESP32 development board connected to a potentiometer.

The potentiometer acts as an analog input device, allowing the user to simulate different soil moisture conditions by rotating its knob.

### Circuit Connections

| Potentiometer Pin | ESP32 Pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SIG | GPIO 34 |

**Why use GPIO 34?**

GPIO 34 supports analog input through the ESP32 ADC, making it suitable for reading the variable voltage produced by the potentiometer.

**Simulation Note:** The potentiometer is used to simulate soil moisture variations. It does not physically measure water content in soil. A capacitive soil moisture sensor can be integrated in a future hardware implementation.

## 📡 MQTT Communication

MQTT (Message Queuing Telemetry Transport) is used to transfer moisture readings from the ESP32 to Node-RED.

The ESP32 acts as an MQTT publisher, while Node-RED acts as an MQTT subscriber.

### MQTT Configuration

| Parameter | Configuration |
|---|---|
| Broker | broker.hivemq.com |
| Port | 1883 |
| Protocol | MQTT |
| Topic | `mondip/smartplant/soilmoisture` |
| QoS | 0 |
| Publishing Interval | 3 seconds |

### Communication Process

1. ESP32 reads the analog value from GPIO 34.
2. The analog reading is converted into a moisture percentage.
3. ESP32 establishes a connection with the MQTT broker.
4. The calculated moisture percentage is published to the configured MQTT topic.
5. Node-RED subscribes to the same topic through its MQTT IN node.
6. Incoming readings are processed and forwarded to the dashboard.

**Note:** The public HiveMQ broker is used for demonstration and educational purposes. Public MQTT topics are not private, so a unique topic should be used for independent deployments.

## 🧠 Threshold-Based Decision Logic

One of the main features of this project is automatic plant status detection using a predefined moisture threshold.

The system uses a **30% moisture threshold** to classify the simulated soil condition.

### Decision Rule

The incoming moisture percentage is evaluated using the following condition:

```javascript
if (moisture < 30) {
    status = "Water Needed";
} else {
    status = "Soil Moist";
}
```

### Working Principle

**Condition 1: Dry Soil**

When the moisture reading is below 30%, the system considers the soil dry and displays:

`Water Needed`

**Condition 2: Sufficiently Moist Soil**

When the moisture reading is equal to or greater than 30%, the system displays:

`Soil Moist`

### Threshold Evaluation

| Moisture Reading | Evaluation | System Output |
|---:|---|---|
| 10% | Below 30% | Water Needed |
| 20% | Below 30% | Water Needed |
| 25% | Below 30% | Water Needed |
| 29% | Below 30% | Water Needed |
| 30% | Equal to threshold | Soil Moist |
| 50% | Above threshold | Soil Moist |
| 75% | Above threshold | Soil Moist |
| 80% | Above threshold | Soil Moist |

### Why a 30% Threshold?

A 30% threshold is selected as a demonstration value to distinguish between simulated dry and sufficiently moist conditions.

In an actual agricultural application, the threshold would need to be calibrated according to plant species, soil characteristics and sensor readings.

## 📊 Dashboard Features

The system uses FlowFuse Dashboard 2.0 to display processed information in a user-friendly interface.

### 1. Soil Moisture Gauge

Displays the latest moisture percentage received from the ESP32 through MQTT.

### 2. Plant Status Indicator

Displays the current plant condition according to the threshold logic:

- 🔴 **Water Needed:** Moisture below 30%.
- 🟢 **Soil Moist:** Moisture equal to or above 30%.

### 3. Moisture History

A historical line chart can display changes in moisture readings over time, if enabled in the dashboard configuration.

### 4. Automatic Updates

The dashboard updates as new moisture readings arrive from the ESP32.

## 🧪 Testing and Results

The project was tested using different potentiometer positions to simulate different soil moisture conditions.

The following test cases were successfully executed:

| Test Case | Simulated Moisture | Expected Status | Result |
|---|---:|---|---|
| Dry Condition | 20% | Water Needed | PASS |
| Moderate Condition | 50% | Soil Moist | PASS |
| High Moisture | 80% | Soil Moist | PASS |

### Testing Verification

The following operations were successfully verified:

- ESP32 analog input acquisition.
- Conversion of analog readings into moisture percentages.
- MQTT communication between ESP32 and Node-RED.
- Reception of MQTT messages through Node-RED.
- Function-based data processing.
- Threshold-based plant status detection.
- Automatic dashboard gauge updates.
- Correct plant status indication.

**Final Testing Result: All three test cases passed successfully.**

## 📸 Project Demonstration

Screenshots of the implementation and testing process are available in the `screenshots/` directory.

| Screenshot | Description |
|---|---|
| `wokwi-circuit.png` | ESP32 and potentiometer circuit |
| `node-red-flow.png` | Complete Node-RED flow |
| `dashboard-dry-20.png` | Dashboard displaying dry condition |
| `dashboard-moist-50.png` | Dashboard displaying moderate moisture |
| `dashboard-moist-80.png` | Dashboard displaying high moisture |

## 🚀 Installation and Setup

### Prerequisites

- Windows operating system.
- Node.js and Node-RED.
- FlowFuse Dashboard 2.0.
- Wokwi account.
- Internet connection.

### Step 1: Clone the Repository

```bash
git clone https://github.com/myself-mondip/smart-plant-monitoring-system.git

cd smart-plant-monitoring-system
```

### Step 2: Configure the ESP32 Project

1. Open Wokwi.
2. Create an ESP32 project.
3. Add the potentiometer.
4. Connect the components according to the hardware configuration.
5. Open `ESP32/sketch.ino`.
6. Install the PubSubClient library through the Wokwi Library Manager.
7. Start the simulation.

### Step 3: Configure Node-RED

Install the required dashboard package if it is not already installed:

```bash
npm install @flowfuse/node-red-dashboard
```

Import the exported Node-RED flow:

1. Open the Node-RED editor.
2. Select the Import option.
3. Import `Node-RED/flows.json`.
4. Configure the MQTT broker connection if required.
5. Deploy the flow.

### Step 4: Open the Dashboard

Open the dashboard in your browser:

```text
http://localhost:1880/dashboard
```

Start the ESP32 simulation and rotate the potentiometer to observe changing moisture values and plant status.

## 📁 Repository Structure

```text
smart-plant-monitoring-system/
│
├── ESP32/
│   ├── sketch.ino
│   ├── diagram.json
│   └── libraries.txt
│
├── Node-RED/
│   └── flows.json
│
├── screenshots/
│   ├── wokwi-circuit.png
│   ├── node-red-flow.png
│   ├── dashboard-dry-20.png
│   ├── dashboard-moist-50.png
│   └── dashboard-moist-80.png
│
├── Documentation/
│   └── project-report.pdf
│
├── README.md
```

## 🔮 Future Improvements

The current implementation focuses on simulated soil moisture monitoring and IoT dashboard integration.

Possible future developments include:

- Integration of a physical capacitive soil moisture sensor.
- Addition of DHT22 for temperature and air humidity monitoring.
- Automatic irrigation using a relay and water pump.
- Cloud-based data storage and historical analysis.
- Mobile notifications for low soil moisture conditions.
- Implementation of secure MQTT communication.

## 📚 Learning Outcomes

This project provided practical experience in:

- ESP32 programming and analog input acquisition.
- IoT system architecture and communication.
- MQTT publisher-subscriber implementation.
- Wokwi circuit simulation.
- Node-RED flow development.
- Dashboard design and real-time visualization.
- Threshold-based decision-making.
- Integration of embedded systems with IoT platforms.

## 📌 Project Status

**Completed — Core functionality implemented and successfully tested.**

The ESP32 simulation, MQTT communication, Node-RED processing and dashboard visualization have been integrated and tested using three different moisture conditions.

---

## 👨‍💻 Author

**Mondip**

Engineering Student | Mechanical Engineering | IoT & Robotics Enthusiast

## 🌱 Final Note

This project demonstrates how embedded systems and IoT communication can be combined to develop a simple, interactive plant monitoring solution.

**Monitor smarter. Grow better. Build with IoT.**
