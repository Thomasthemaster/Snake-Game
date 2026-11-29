# Snake Game
A snake game that uses a singular 8x8 MAX7219 LED Matrix for display, joystick for movement, sound for auditory feedback, and an LCD for visual feedback, such as score. 

---

## 🚀 How It Works

The snake starts off in the same position and direction. You use the joystick to control the direction of the snake. The move interval of the snake is fixed with a variable. You press the built-in switch in the joystick to play again if game over. Every time you eat "food", the snake's length gets longer, new food is spawned (with mechanisms that prevent food spawning on the snake), your score is increased by 1, and the buzzer makes a sound effect. If the snake's head collides with the ends of the board or its own body, the game will end, the LCD shows a "Game Over!" message, and a game over sound will sound from the buzzer. 

### Hardware
- **Development Board:** Arduino Nano
- **Main Components:** MAX7219 LED Matrix + Analog Joystick
- **Software:** Arduino IDE

### Cool Features
- Sound effects (with sound amplification)
- Score + feedback (such as "Game Over!") on I2C LCD
- Built-in "play again" button in the joystick
- Joystick movement control (not buttons)

---

## ⚙️ Setup Instructions

1. Install the Arduino IDE.
2. Install the **LedControl** library (version 1.0.6 used).
3. Install the **LiquidCrystal_I2C** library (version 2.0.0 used).
4. Connect the components according to the wiring diagram (or the simulation, which is easier to read) and pinout table.
5. Open `Snake_Game_LED_Matrix_MAX7219.ino`.
6. Select Arduino Nano (or other, but you'd have to change the wiring for the pins) as the board and upload the sketch.

Make sure the required libraries are installed before compiling.

---

## 📊 Circuit Layouts

### Wiring Diagram

[![Snake Game](Snake_Game.png)](Snake_Game.png)

Note: **Wokwi does not have a singular MAX7219 LED Matrix, instead, at time of creation, there was only a 4 daisy-chained LED Matrix. So, to preserve original play, the rest of the 3 extra matrices are illuminated to mark a boundary. Also, since Wokwi does not have a transistor or diode at the time, which are in the physical build for sound amplification, the wiring diagram does not include the sound amplification wiring & feature.**
Extra note: **The 4 daisy-chained MAX7219 LED Matrix in the Wiring Diagram does not include labels of the pins VCC, GND, CLK, CS, or DIN, so it is recommended you open the simulation of the Snake Game in Wokwi and hover over the pins so you can see their labels.**

A Wire Pinout Table has been also been made for ease of creating this project yourself:
## 🔌 Wiring Pinout

| Component | Arduino Nano Pin | Notes |
| :--- | :--- | :--- |
| MAX7219 LED Matrix `VCC` | `5V` | Power |
| MAX7219 LED Matrix `GND` | `GND` | Ground |
| MAX7219 LED Matrix `DIN` | `D11` | Connection |
| MAX7219 LED Matrix `CS` | `D10` | Connection |
| MAX7219 LED Matrix `CLK` | `D13` | Connection |
| I2C LCD `GND` | `GND` | Ground |
| I2C LCD `VCC` | `5V` | Power |
| I2C LCD `SDA` | `A4` | I2C Connection |
| I2C LCD `SCL` | `A5` | I2C Connection |
| Joystick `GND` | `GND` | Ground |
| Joystick `+5V` | `5V` | Power |
| Joystick `VRx` | `A6` | Input |
| Joystick `VRy` | `A7` | Input |
| Joystick `SW` | `A0` | Input |
| S8050 Transistor `Emitter` | `GND` | Ground |
| S8050 Transistor `Base` | `A3` | Connect through 1KΩ Resistor |
| S8050 Transistor `Collector` | Passive Buzzer `GND` | Connection |
| 1N4001 Diode Anode `+` | Passive Buzzer `-` | Connection |
| 1N4001 Diode Cathode `-` | Passive Buzzer `+` | Connection |
| Passive Buzzer `+` | `5V` | Power |
| Passive Buzzer `-` | S8050 Transistor `Collector` & IN4001 Diode Anode `+` | Connection |

### Schematic

Below is the schematic generated in Tinkercad:

[![Schematic](Schematic.png)](Schematic.png)

*Schematic coming soon*

---

### 🕹️ Wokwi Simulation

[Click here to open the simulation](https://wokwi.com/projects/481957444007571457)

## 🖼️ Project Photo

See the project (may have some issues viewing it on desktop):

[![Snake Game](Snake_Game_Image.png)](Snake_Game_Image.png)

## 🎥 Video Demonstration

Watch the project in action + an explanation of the build:

[▶ Watch the Video](https://youtu.be/qs1XO1v740A)

---

## 📁 Repository Contents

- `Snake_Game_LED_Matrix_MAX7219.ino` — Arduino source code
- `README.md` — Project documentation
- `LICENSE` — Apache License 2.0
- `Snake_Game_Image.png` — Project photo
- `Snake_Game.png` — Wiring Diagram
- `Schematic.png` — Coming Soon!

---

## 🛠️ Components Used

- Arduino Nano Board
- S8050 Transistor
- 1N4001 Diode
- Analog Joystick
- I2C LCD
- MAX7219 LED Matrix
- Passive Buzzer
- 1KΩ Resistor
- Jumper wires

---

## 💡 What I Learned

I learned how to use the MAX7219 LED Matrix and create a game like Snake on it using arrays. I also learned how to incorporate analog readings from the joystick to in-game movement.

---
## 📜 License

This project is licensed under the Apache License 2.0.
