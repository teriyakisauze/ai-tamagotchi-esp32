# AI Tamagotchi ESP32

A cool AI virtual pet (Tamagotchi) built with ESP32 and OLED display, simulated in Wokwi.

## Features

- **AI Pet "AI-chan"** with personality and moods
- **Interactive Care System**: Feed, Play, Sleep
- **Real-time Stats**: Age, Health, Hunger, Energy
- **Dynamic Animations** based on pet state
- **Aging System** - pet grows over time
- **Multiple States**: Happy, Hungry, Sleepy, Playing, Sick, Dead

## Hardware

- ESP32 DevKit v1
- SSD1306 OLED Display (128x64)
- 3 Push Buttons (Feed/Play/Sleep)
- Pull-up Resistors (10kΩ)

## Wiring

| ESP32 Pin | Component | Wire Color |
|-----------|-----------|------------|
| D21 | OLED SDA | Green |
| D22 | OLED SCL | Yellow |
| 3V3 | OLED VCC | Red |
| GND | OLED GND | Black |
| D2 | Feed Button | Green |
| D4 | Play Button | Blue |
| D5 | Sleep Button | Orange |

## How to Run

1. Open [Wokwi Web Simulator](https://wokwi.com/)
2. Create a new project
3. Copy the files from this repository
4. Load the project and start simulation
5. Use the Serial Monitor to see debug output
6. Interact with your AI pet using the colored buttons!

## Gameplay

- **Green Button (Feed)**: Increases hunger and health
- **Blue Button (Play)**: Increases happiness and intelligence, uses energy
- **Yellow Button (Sleep)**: Restores energy and health

Your AI pet will get hungry and tired over time. Take good care of it or it might get sick or even die! 🐣

## Files

- `sketch.ino` - Main Arduino code
- `diagram.json` - Wokwi circuit diagram
- `wokwi.toml` - Project configuration
- `libraries.txt` - Required libraries

## Libraries Used

- Adafruit GFX Library
- Adafruit SSD1306

---
Built with ❤️ using Wokwi simulator