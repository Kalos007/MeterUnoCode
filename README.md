Below is a **README directive** 
It explains **what the code does, how it works, hardware, API, and how to run it**for **final-year projects a**.

---

# 📟 IoT Energy Meter (ESP32 + WiFi + LCD + Backend API)

## 📌 Overview

This project implements an **IoT-based prepaid energy meter** using an **ESP32**, capable of:

* Measuring **voltage, current, power, and energy (kWh)**
* Fetching **available energy units and bulb status** from a backend server
* Automatically **disconnecting load when units are exhausted**
* Sending **real-time consumption data** back to the server
* Persisting units locally using **EEPROM**
* Displaying information on a **16x2 I2C LCD**
* Controlling load using **relay modules and status LEDs**

---

## ⚙️ System Architecture

```
ESP32
 ├── Voltage & Current Sensors
 ├── Energy Monitoring (EmonLib)
 ├── EEPROM (Unit persistence)
 ├── Relays (Load control)
 ├── LEDs (Status)
 ├── LCD (Display)
 └── WiFi + HTTP
        ├── GET: Fetch units & bulb status
        └── POST: Send usage data
```

---

## 🔌 Hardware Requirements

| Component                | Description               |
| ------------------------ | ------------------------- |
| ESP32                    | Main controller           |
| ZMPT101B                 | Voltage sensor            |
| SCT-013 / CT             | Current sensor            |
| 16x2 I2C LCD             | Display                   |
| Relay Module (2-channel) | Load switching            |
| LEDs (Red & Green)       | Power / status indicators |
| Power Supply             | 5V / 3.3V                 |

---

## 📚 Libraries Used

```cpp
Wire.h
LiquidCrystal_I2C.h
EmonLib.h
WiFi.h
HTTPClient.h
ArduinoJson.h
EEPROM.h
```

Install all libraries via **Arduino Library Manager**.

---

## 🔧 Pin Configuration

| ESP32 Pin | Function       |
| --------- | -------------- |
| GPIO 35   | Voltage Sensor |
| GPIO 34   | Current Sensor |
| GPIO 14   | Relay 1        |
| GPIO 12   | Relay 2        |
| GPIO 26   | Red LED        |
| GPIO 27   | Green LED      |

---

## 🌐 Network Configuration

```cpp
const char* ssid = "....."; //add ur wifi ssid here
const char* password = ".....";//add ur wifi passwrd here
```

⚠️ **Security Note**: Do NOT expose credentials in production.

---

## 🔗 API Endpoints

### 🔹 Fetch Meter Status

```http
GET /api/meter_number/{meterNumber}/status
```

**Response**

```json
{
  "data": {
    "bulb": "ON",
    "units": 5.50,
    "watts": 120.3
  }
}
```

---

### 🔹 Send Consumption Data

```http
POST /api/postUnit
Content-Type: application/json
```

**Payload**

```json
{
  "units": 12.30,
  "watts": 95.7
}
```

---

## 🔁 Program Logic

### 1️⃣ Startup

* Initializes LCD, sensors, relays, LEDs
* Reads last stored units from EEPROM
* Connects to WiFi

### 2️⃣ Energy Measurement

* Measures voltage & current using **EmonLib**
* Calculates apparent power and energy consumed (kWh)
* Deducts consumed energy from available units

### 3️⃣ Server Synchronization (Every 1 second)

* Fetches:

  * New units
  * Bulb ON/OFF status
* Updates EEPROM
* Sends real-time usage data to backend

### 4️⃣ Load Control

* Load ON if:

  * Units > 0
  * Power consumption > threshold
  * Bulb status = ON
* Load OFF if:

  * Units ≤ 0

---

## 💾 EEPROM Usage

| Address | Data                |
| ------- | ------------------- |
| 0       | Stored energy units |

Prevents unit loss during power failure.

---

## 📟 LCD Display

Line 1:

```
Volt: 230.45
```

Line 2:

```
Unit: 12.34
```

---

## 🚦 LED Indicators

| LED   | Status          |
| ----- | --------------- |
| Green | Units available |
| Red   | Units exhausted |

---

## 🧪 Calibration

```cpp
#define vCalibration 74.3
#define currCalibration 0.50
```

Adjust these values based on your sensor calibration.

---

## 🛠️ How to Run

1. Open Arduino IDE
2. Select **ESP32 Board**
3. Install required libraries
4. Update:

   * WiFi credentials
   * Server URLs
5. Upload code to ESP32
6. Monitor Serial Output at **115200 baud**

---

## 📈 Future Improvements

* MQTT instead of HTTP
* TLS / HTTPS certificates
* OTA firmware updates
* Mobile app dashboard
* Token-based payment integration
* AI implimentation


---

## 👨‍💻 Author

**Davis Kalokola**
IoT & Backend Systems Developer
Final Year Project – Smart Energy Meter

---


