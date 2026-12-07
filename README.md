
# Knicks Scoreboard Dial

## Project Overview

Knicks Scoreboard Dial is an interactive scoreboard I built using an ESP32 T-Display, an SG90 servo motor, and the Ball Don't Lie API. The scoreboard takes data from New York Knicks games and turns the score into a physical dial and small display.

The ESP32 retrieves the latest Knicks game data and displays the score and game status on its screen. At the same time, a servo motor moves to a different position depending on whether the Knicks win, lose, or tie. 

## My Design Goals

I wanted to create something that combines sports, physical computing, and interaction design. Since basketball scores are usually something I check on my phone or computer, I liked the idea of turning that information into a physical object that reacts to the outcome of a game.

For the visual design, I wanted the project to look like a small Knicks scoreboard. I used the team's blue and orange colors and designed the screen to show the team names, scores, and game status clearly. I also designed a custom servo horn and stand in Onshape so the servo could be mounted underneath the display and move the dial based on the game result.

## How It Works

The project uses the Ball Don't Lie API to get information about Knicks games. The ESP32 connects to Wi-Fi and sends a request to the API to retrieve the Knicks' game information for the current season. ArduinoJson is then used to read the response and find the Knicks' score, the opposing team's score, and the game status.

The TFT display shows the Knicks' score, their opponent's score, and the current game status, including whether the game is live or final.

The SG90 servo motor is connected to GPIO 27 on the ESP32. Once the game information is received, the code compares the Knicks' score with the opposing team's score and moves the servo to the matching position. The servo moves to 45 degrees for a win, 130 degrees for a loss, and 0 degrees for a tie. When there is no completed game result to show, it stays at 90 degrees.

## Components used

Hardware

- ESP32: LILYGO TTGO T-Display
- SG90 servo motor
- Jumper wires
- Custom 3D-printed servo horn and stand

Software

- Arduino
- Ball Don't Lie API
- ESP32Servo
- ArduinoJson
- Wi-Fi and HTTPClient libraries

The ESP32 handles the API request, processes the game information, updates the TFT display, and controls the servo motor. I designed the custom servo horn and stand in Onshape and prepared them for 3D printing.

To use the project, upload the Arduino file to the ESP32 through Arduino IDE. Add your own Wi-Fi information and Ball Don't Lie API key, and make sure the required libraries are installed. Once the board connects to Wi-Fi and retrieves the game information, the display and servo update based on the Knicks' result.

## Demonstration

Here is a short demonstration of the scoreboard and servo in action:

![Project Demo](project-demo.gif)



## Visual Designs

### Scoreboard Display

The TTGO display shows the Knicks' score, their opponent's score, and the final game status.

![Scoreboard Display](images/knicks-scoreboard.png)

### Hardware Assembly

A side view of the assembled project showing how the SG90 servo is mounted underneath the display.

![Hardware Assembly](images/hardware-assembly-side.png)

### Onshape Design

[Click to view the Onshape 3D Design](https://cad.onshape.com/documents/07e330c8527578d1b13bce04/w/20f74e2efaee1405556ac881/e/250894247e1d3a03558ff861?renderMode=0&uiState=6b17375e9a86573994d31621)

#### Front View

The front view of my custom servo horn designed in Onshape.

![Front View](images/onshape-front-servo-horn.png)

#### Back View

The back view showing the servo attachment.

![Back View](images/onshape-back-servo-horn.png)

### 3D Printing

The Cura slicer settings used to prepare my custom servo horn for 3D printing.

![Cura Print Settings](images/cura-print-settings.jpeg)


## AI Support Used

I used ChatGPT (GPT-6) for occasional help with the project, mainly when working on the custom servo horn, connecting to the Ball Don't Lie API, and troubleshooting the servo movement.

One area where I needed help was figuring out the sizing for my custom servo horn. I used ChatGPT to help me understand the measurements and how the horn would fit onto the SG90 servo. I also used it when working with the Ball Don't Lie API to figure out how to filter the game data so I was only retrieving information for Knicks games from the current season instead of including games from other teams.  

Another challenge was getting the servo to move to the correct angle depending on whether the Knicks won, lost, or tied. I used ChatGPT to troubleshoot the code and figure out how to set different angles for each result. I tested the changes with the actual servo and adjusted the code until the movement matched the game outcome.

Some examples of prompts I used were:

- "How should I measure and size my custom servo horn so it fits the SG90 servo?"
- "How can I filter the Ball Don't Lie API to retrieve only the Knicks' game information for the current season?"
- "Help me troubleshoot the servo angles for Knicks wins, losses, and ties so it moves to the correct position for each result"

I used the explanations to understand what needed to be changed, then tested the code with my hardware and made adjustments whenever something didn't work as expected.
