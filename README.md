A LED-driven TicTacToe game with built-in AI with multiple difficulty modes
Joystick is used to control positions where characters are placed
Two buttons are used to start the game & change the difficulty

Hardware Required:
* ESP32
* MAX7219 8x8 LED Matrix
* Joystick
* Two Push Buttons

Pins:
* MAX7219: GPIO 14 for CLK, GPIO 13 for DIN, GPIO 15 for CS
* Joystick: GPIO 34 for VRX, GPIO 35 for VRY, GPIO 32 for SW
* Start Button: GPIO 33
* Difficulty Button: GPIO 25

Still need to do the following:
* Implement Interrupt Functionality for both push buttons & SW for Joystick
* Debug the program to ensure the AI works as intended