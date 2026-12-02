# Automatic Grass Cutting Robot - IAMC Problem Statement 5

**Team:** Suvan Dhakar (25BEEN0032), Aditya Pal (25BEEN0030), Anil Saini (25BEEN0035), Harshit (25BEEN0031) - B.Tech ECE, JECRC University, Jaipur
L&T EduTech - Industrial Applications of Microcontroller (IAMC)

| # | Item | File |
|---|------|------|
| 1-5 | Problem statement, scope, components, Wokwi simulation, code | `Automatic_Grass_Cutting_Robot_IAMC_PS5.pdf` |
| 5 | Arduino code (open in Arduino IDE) | `Code/grass_cutting_robot/grass_cutting_robot.ino` |
| 4 | Wokwi project | `Wokwi_Simulation/` (sketch.ino, diagram.json, libraries.txt) |
| 6 | Demo video | `Video/` |
| 7 | Gerber file (Arduino Uno shield PCB) | `Gerber/grass_cutter_shield_gerbers.zip` |

## Run on Wokwi
1. wokwi.com -> New Project -> Arduino Uno.
2. Paste `sketch.ino` and `diagram.json`; add the library **LiquidCrystal I2C**.
3. Press Run. Press START/STOP, drag the HC-SR04 distance below 30 cm, press EDGE SENSOR,
   turn the BATTERY potentiometer down.

LEDs: green = wheel forward, red = wheel reverse, orange = blade motor.
