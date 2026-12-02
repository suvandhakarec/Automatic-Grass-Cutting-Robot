# Automatic Grass Cutting Robot - IAMC Problem Statement 5

**Team:** Suvan Dhakar (25BEEN0032), Aditya Pal (25BEEN0030), Anil Saini (25BEEN0035), Harshit (25BEEN0031)
B.Tech ECE, JECRC University, Jaipur - L&T EduTech, Industrial Applications of Microcontroller (IAMC)

| # | Submission item | Location |
|---|-----------------|----------|
| 1 | Problem statement / Aim | [PDF](Automatic_Grass_Cutting_Robot_IAMC_PS5.pdf) - slide 2 |
| 2 | Scope of the solution | [PDF](Automatic_Grass_Cutting_Robot_IAMC_PS5.pdf) - slide 3 |
| 3 | Required components (IDE, software, hardware) | [PDF](Automatic_Grass_Cutting_Robot_IAMC_PS5.pdf) - slides 4-5 |
| 4 | Screenshots: simulated circuit, code and output (Wokwi) | [PDF](Automatic_Grass_Cutting_Robot_IAMC_PS5.pdf) - slides 6-7, Wokwi files in [`Wokwi_Simulation/`](Wokwi_Simulation/) |
| 5 | Code for the solution | [PDF](Automatic_Grass_Cutting_Robot_IAMC_PS5.pdf) - slides 8-10, source in [`Code/`](Code/grass_cutting_robot/grass_cutting_robot.ino) |
| 6 | Video of the demo | *(add link or file here)* |
| 7 | Gerber file | [`Gerber/grass_cutter_shield_gerbers.zip`](Gerber/grass_cutter_shield_gerbers.zip) |

## Run on Wokwi
1. wokwi.com -> New Project -> Arduino Uno.
2. Paste `sketch.ino` and `diagram.json`; add the library **LiquidCrystal I2C**.
3. Press Run. Press START/STOP, drag the HC-SR04 distance below 30 cm, press EDGE SENSOR,
   turn the BATTERY potentiometer down.

LEDs: green = wheel forward, red = wheel reverse, orange = blade motor.
