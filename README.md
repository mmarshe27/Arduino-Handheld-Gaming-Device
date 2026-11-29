# Arduino Handheld Gaming Device
This project is a handheld gaming device built using three Arduinos. The device includes physical controls, a small display, and audio output. Responsibilities are distributed among the Arduinos, separating input processing, display management, and a combination of game logic and sound generation. The Arduinos communicate using the I2C protocol. The gaming device features a simple built-in endless-runner game designed as a state machine utilizing a custom rendering pipeline.

## Table of Contents
- [Game Description](#game-description)
- [Required Materials](#required-materials)
- [Set-Up](#set-up)
- [References](#references)
- [Reflections](#reflections)
- [Next Steps](#next-steps)
- [Conclusion](#conclusion)

## Game Description
Initially, the LCD displays a home menu screen displaying the title of the game and a message telling the user to push one of the two pushbuttons to start the game. The user will push that button, and the built-in endless-runner game will begin.

Obstacles will begin spawning in from the right side of the screen, and the user must control their in-game character using the joystick to jump over them. The user’s score increases over time. If the user collides with an obstacle, they will lose one of their three lives, and the buzzer will make a sound. When they lose all three of their lives, the game will end, and they get a game over. During gameplay, three green LEDs will represent the user’s remaining lives. They will start out all lit-up and dim one-by-one as each collision occurs. The RGB LED will change colors as the user’s score increases.

Upon the game ending/the user losing all their lives, the user will be taken to a “game over” screen that shows their final score. A brief melody is also played via the buzzer. The user can then use the other pushbutton to return to the home menu and play again if they wish to.

The input Arduino sends information about the position of the y axis and the states of both pushbuttons to the game logic Arduino, which in turn sends data representing what needs to be written to the LCD to the display Arduino.

Below are some images of the game in action.

<img width="1920" height="1080" alt="Start Screen" src="https://github.com/user-attachments/assets/7b917a00-a9f9-436e-a77e-e9eab61b4756" />
Figure 1: The user is at the home menu and is pushing the start button to proceed to gameplay. The LCD displays some text indicating the name of the game and how to continue.<br><br>

<img width="1920" height="1080" alt="Mid Jump Pre 100" src="https://github.com/user-attachments/assets/f74444c1-b534-4689-a744-1a520db0e0fa" />
Figure 2: The user has pressed the start pushbutton and begun gameplay. They have lost one life, as indicated by the green LEDs and are mid-jump as a result of the joystick. Obstacles move in from the far right of the screen on the second row.<br><br>

<img width="1920" height="1080" alt="Mid Jump Post 100" src="https://github.com/user-attachments/assets/e809a274-f5e4-4842-b59f-b8678f0bd31e" />
Figure 3: The user is still playing the game and has two lives remaining. The RGB LED has changed colors from red to orange due to the user’s score exceeding 100.<br><br>

<img width="1920" height="1080" alt="Game Over" src="https://github.com/user-attachments/assets/c53a71f7-dab3-4e8f-92c0-5d7c718f6025" />
Figure 4: The user has collided with obstacles three times, and has lost all their lives; thus, they have gotten a game over. The game over screen displays their total score. The user is now using the home pushbutton to return to the home menu.

## Required Materials
- Arduino Uno x3
- 16x2 character LCD display
- Potentiometer
- Piezo buzzer
- LED x3 (preferably same color)
- RGB LED
- Pushbutton x2
- Joystick module
- Breadboard x2
- 10kΩ resistor x2
- 220Ω resistor x7
- 100Ω resistor
- Wires

## Set-Up
In order to set up the input Arduino, you will need a joystick module, two pushbuttons, two 10kΩ resistors, a breadboard, and wires. Connect the joystick’s GND pin to the negative rail on the breadboard, the joystick’s +5V pin to the positive rail on the breadboard, the joystick’s VRx pin to the A1 pin, the joystick’s VRy pin to the A0 pin, and the SW pin to digital pin 8. Connect the pushbuttons to digital pins 2 and 7, using the resistors to do so.

Next, to set up the display Arduino, you will need a 16x2 LCD, a potentiometer, a 220Ω resistor, and wires. The breadboard used here is the same as the one used for the input Arduino earlier. Wire the potentiometer to 5V and GND. To wire the LCD screen, connect the LCD VSS pin to GND, LCD VDD pin to 5V, LCD V0 pin to the wiper of the potentiometer, LCD RS pin to digital pin 12, LCD RW pin to GND, LCD E pin to digital pin 11, LCD D4 pin to digital pin 5, LCD D5 pin to digital pin 4, LCD D6 pin to digital pin 3, LCD D7 pin to digital pin 2, LCD A pin to 5V (using the 220Ω resistor), and LCD K pin to GND.

To set up the game logic Arduino, you will need a Piezo buzzer, three LEDs (preferably of the same color), an RGB LED, an 100Ω resistor, six 220Ω resistors, a breadboard (not the same as the one used for the display and input Arduinos), and wires. To wire the Piezo buzzer, connect the negative terminal to GND and the positive terminal to digital pin 9 through the 100Ω resistor. To wire one LED, connect the anode to digital pin 11 through one of the 220Ω resistors. Connect the cathode to GND. Repeat this for the other two LEDs, using digital pins 10 and 9 for each one. To wire the RGB LED, connect the red lead to digital pin 3 through a 220Ω resistor, the green lead to digital pin 5 through a 220Ω resistor, the blue lead to digital pin 6 through a 220Ω resistor, and the cathode lead to GND.

To connect the three Arduinos via I2C, you will need wires. Connect the analog pin A4 from the game logic Arduino to any unoccupied row in its corresponding breadboard, and do the same for analog pin A5 (using a different row than A4). Then, connect the A4 analog pins of the other two Arduinos to the A4 pin on the game logic Arduino’s breadboard (i.e., they should be in the same row). Do the same for the A5 analog pins of the other two Arduinos, using the row that the game logic Arduino’s analog pin A5 is connected to. Next, connect the GND rails and the 5V rails of the two breadboards together. Finally, connect the GND pin of the input and display Arduinos to the GND rail of the first breadboard, and connect the 5V pin of those Arduinos to the 5V rail of the first breadboard. Do the same for the game logic Arduino with the second breadboard.

The diagram below (made using Tinkercad) shows all the Arduinos, their components, and how the Arduinos are connected for I2C communication. Note that Tinkercad does not support the joystick module, so two potentiometers were used as substitutes.

<img width="1864" height="730" alt="Arduino Diagram" src="https://github.com/user-attachments/assets/37892577-3e23-4a15-8982-d2e3b8756eae" />

## References
- [Wire | Arduino Documentation](https://docs.arduino.cc/language-reference/en/functions/communication/wire/) - Used for I2C wiring
- [Arduino I2C and Multiple Slaves](https://www.instructables.com/Arduino-I2C-and-Multiple-Slaves/) : 8 Steps - Instructables - Used for I2C wiring
- [Liquid Crystal Displays (LCD) with Arduino](https://docs.arduino.cc/learn/electronics/lcd-displays/) - Used for LCD
- [Pitch follower using the tone() function | Arduino Documentation](https://docs.arduino.cc/built-in-examples/digital/tonePitchFollower/) - Used for buzzer control
- [Joystick | Arduino Tutorial](https://arduinogetstarted.com/tutorials/arduino-joystick) - Used for joystick wiring
- [Interfacing RGB Led with Arduino](https://projecthub.arduino.cc/semsemharaz/interfacing-rgb-led-with-arduino-b59902) - Used for RGB LED wiring
- [Create Custom Characters for the I2C LCD Easily](https://www.arduinointro.com/articles/projects/create-custom-characters-for-the-i2c-lcd-easily) - Used to create custom character and obstacles for LCD

## Reflections
I had hoped to include a feature where users could collect coins and their score would be determined by how many they managed to obtain before losing all three lives, but I ended up scrapping that because it was too difficult to distinguish the coins from obstacles on such a small display screen. If I had access to a larger display screen, I think this would be worth adding in.

I also struggled to decide how the player character should control in response to the joystick movement. When the user moves the joystick up to jump, I wasn't sure if the character should stay in the upper row until manually moved down, or automatically fall down to the lower row. I ended up choosing the latter option, but it's not lost on me that this makes the obstacles in the upper row rather pointless. Again, if I had a larger display screen with more rows, I would feel more justified in going with the other option instead.

## Next Steps
Below are some updates I would like to make to the game over time. Feel free to shoot me a message at my [LinkedIn](https://www.linkedin.com/in/madeleine-marshe-64a7012ab/) or send me an email at mmarshe@yahoo.com if you have any feedback and/or questions!
- Gradually increase the speed of the obstacles as the game continues
- Keep track of the highest score so users know when they have beat their previous record
- Introduce a "practice mode" that allows users to play indefinitely regardless of how many obstacles they collide with

## Conclusion
Thank you very much for reading! I appreciate you reading until the end, especially since this is my first big project involving Arduinos. I hope you'll check out my future projects! :)
