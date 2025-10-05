# OLED_CAR_GAME_ESP32
A fun mini arcade-style game where the player controls a car using a joystick. The car stays in a fixed Y position on screen and moves between left, center, and right lanes to avoid obstacles and collect coins. Game speed increases over time. Feedback is provided via buzzer and LEDs.
# 🕹️ OLED Car Game — ESP32 + OLED Display

## 📌 Overview
A fun and interactive car game built using the **ESP32 microcontroller** and an **OLED display**. The player controls a car to dodge obstacles using buttons, with real-time feedback on the screen.

---

## 🔧 Hardware Used
- 🧠 ESP32 Dev Board  
- 📺 0.96" OLED Display (SSD1306)  
- 🔘 Push Buttons (for left/right movement)  
- 🔌 Breadboard & Jumper Wires  
- 🔋 Power Supply (USB or battery)

---

## 💻 Software & Tools
- Arduino IDE  
- C++ (Arduino-style syntax)  
- Adafruit SSD1306 & GFX libraries  
- Excel (for logic planning)  
- Word (for documentation)  
- GitHub (for version control and sharing)

---

## 🎮 Game Logic
- The car moves left or right based on button input  
- Obstacles scroll down from the top of the screen  
- Collision detection triggers a “Game Over” screen  
- Score increases with time survived

---

## 📂 Repository Contents

| File | Description |
|------|-------------|
| `OLED_CAR_GAME.ino` | Main Arduino sketch with game logic |
| `OLED_CAR_GAME_IMAGE.jpg` | Screenshot or visual of gameplay |
| `circuit_image (33).png` | Wiring diagram for hardware setup |
| `OLED_CAR_GAME.xlsx` | Game logic planning and score tracking |
| `OLED_CAR_GAME.docx` | Project documentation and explanation |
| `README.md` | This file—project overview and instructions |

---

## 🚀 How to Run

```bash
git clone https://github.com/manohar146/OLED_CAR_GAME.git
