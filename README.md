# 🌱 Soil Irrigation System (Arduino)

## 📌 Overview
A smart dual-zone soil irrigation system built using an **Arduino Uno** for the school hospitality unit. The system automatically monitors soil moisture levels and controls two water pumps to maintain optimal plant health while conserving water.

---

## 🎯 Project Purpose
This project was designed to support individuals with mobility-related disabilities by reducing the need for manual watering.

It aims to:
- ♿ Improve accessibility  
- ⏱ Increase time efficiency  
- 🚫 Reduce human error (overwatering/underwatering)  
- 💧 Promote water conservation  

The system ensures consistent plant care without requiring constant physical effort.

---

## 🛠 Hardware Components
- Arduino Uno  
- 2× Soil Moisture Sensors  
- 2× Relay Modules  
- 2× Water Pumps  
- External Power Supply  
- Jumper Wires  

---

## 💻 Software
- Arduino IDE  
- Embedded C/C++  

---

## ⚙️ How It Works

### 1️⃣ Smoothed Sensor Readings
Each sensor reading is averaged over 10 samples to reduce electrical noise and improve accuracy.

### 2️⃣ Moisture Threshold
A configurable `TARGET_LEVEL` determines soil condition:
- Above threshold → Dry  
- Below threshold → Wet  

### 3️⃣ Time-Based Stability (Debounce Logic)
The system requires **3 seconds of consistent readings** before switching pump state.  
This prevents rapid ON/OFF toggling and false triggers.

### 4️⃣ Independent Dual Pump Control
Each pump:
- Tracks dry and wet counters  
- Changes state only after confirmed stable readings  
- Operates independently from the other irrigation zone  

### 5️⃣ Safe Relay Logic
Relays are active-LOW and default to OFF at startup for safety.

---

## 🔧 Key Features
- Dual-zone irrigation system  
- 3-second stability confirmation logic  
- Averaged sensor readings for noise reduction  
- Adjustable moisture threshold  
- Smart state tracking using counters  
- Real-time Serial Monitor debugging  
