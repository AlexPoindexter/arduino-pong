# Arduino Pong

A two-player version of the classic Pong game built on an Arduino with a 128x64 OLED display. Each player controls a paddle with a potentiometer, and two push buttons handle pausing and restarting. First player to 3 points wins.

![Arduino Pong gameplay](assets/pong_video.gif)

## Features

- Local two-player gameplay on a single OLED screen
- Smooth paddle control using two potentiometers
- Ball physics with bounces off the top and bottom walls and off both paddles
- Live score display at the top of the screen in a "0 : 0" format
- First to 3 points wins, followed by a winner screen
- Restart at any time with a dedicated button
- Pause and resume with a second button
- Button debouncing so a single press registers once

## Hardware

- Arduino Uno or Nano (any board with two analog inputs and I2C)
- SSD1306 OLED display, 128x64, I2C
- 2 potentiometers (10k works well)
- 2 momentary push buttons
- Breadboard and jumper wires

## Wiring

The buttons use the Arduino internal pull-up resistors, so each button connects between its pin and ground with no extra resistor needed. The potentiometer outer legs go to 5V and GND, and the wiper (the center leg) goes to the analog pin.

| Component | Arduino pin |
|-----------|-------------|
| Left potentiometer wiper | A0 |
| Right potentiometer wiper | A1 |
| Restart button | D2 |
| Pause button | D3 |
| OLED SDA | A4 (Uno and Nano) |
| OLED SCL | A5 (Uno and Nano) |
| OLED VCC | 5V or 3.3V |
| OLED GND | GND |

## Libraries

Install these from the Arduino IDE Library Manager (Tools, then Manage Libraries):

- Adafruit GFX Library
- Adafruit SSD1306
- Adafruit BusIO (usually installed automatically as a dependency)

## Setup and upload

1. Clone this repository:
   ```bash
   git clone https://github.com/your-username/arduino-pong.git
   ```
2. Open `ArduinoPong/ArduinoPong.ino` in the Arduino IDE. The sketch file needs to sit inside a folder of the same name, which is how this repo is arranged.
3. Install the libraries listed above.
4. Select your board under Tools, Board and the correct port under Tools, Port.
5. Click Upload.

## How to play

- Turn the left potentiometer to move the left paddle, and the right potentiometer to move the right paddle.
- Each time the ball gets past a paddle, the other player scores a point.
- First player to reach 3 points wins, and the winner screen appears.
- Press the restart button to start a new game.
- Press the pause button to freeze the game, and press it again to resume.

## How it works

The main loop reads both potentiometers with `analogRead` and maps those values to vertical paddle positions. The ball position updates every frame, with collision checks against the walls and the paddles. When the ball passes a paddle, the relevant score increases and the ball resets to the center. Game state is tracked with two flags, one for paused and one for game over, so the loop can branch into the pause screen or the winner screen cleanly. Buttons are debounced using `millis` timestamps rather than blocking delays, so the game keeps running smoothly while still ignoring accidental double presses.

## What I learned

- Reading analog sensors and mapping their range to screen coordinates
- Driving an SSD1306 OLED over I2C using the Adafruit GFX and SSD1306 libraries
- Structuring a real time game loop that fits within the limited memory of an Arduino
- Debouncing physical buttons with `millis` instead of blocking delays
- Managing multiple game states (playing, paused, game over) with simple flags

