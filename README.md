A LED-driven TicTacToe game with built-in AI with multiple difficulty modes
Joystick is used to control positions where characters are placed
Two buttons are used to start the game & change the difficulty

Hardware Required:
* ESP32
* MAX7219 8x8 LED Matrix
* Joystick
* Two Push Buttons

Pins:
* MAX7219: GPIO 14 for CLK, GPIO 13 for DIN, GPIO 15 for CS, VIN for VCC
* Joystick: GPIO 34 for VRX, GPIO 35 for VRY, GPIO 32 for SW, 3V3 for VCC
* Start Button: GPIO 33, VIN for VCC
* Difficulty Button: GPIO 25, VIN for VCC
* All components shared same GND