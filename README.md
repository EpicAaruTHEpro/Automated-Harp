# Automated Harp

University of Michigan · Engineering 100 · Section 760

This project uses an Arduino Mega and seven servos to pluck harp strings tuned from F3 to E4. Pressing a pushbutton starts a programmed excerpt of “Married Life” from *Up*. The Arduino selects a servo for each note and alternates its position between 0° and 90° to pluck the string.

## Project files

| Resource | Files |
| --- | --- |
| Prototype demo | [Demo video (MP4)](Demo/Instrument-Demo.mp4) |
| Mechanical design | [CAD overview (PNG)](CAD/CAD-Overview.png) · [3D assembly (STEP)](CAD/Automated-Harp.step) |
| Electronics | [Wiring diagram (PNG)](Electronics/circuit-for-automated-harp.png) · [Cirkit Designer project](https://app.cirkitdesigner.com/project/1dc8a6d4-0e43-4b43-a333-d1ac97153400) |
| Music | [“Married Life” lead-sheet image](Music/Married-Life-Lead-Sheet.jpg) · [MuseScore arrangement](https://musescore.com/achesonpiano/scores/6653233) |
| Firmware | [Arduino sketch](final_proj/final_proj.ino) · [Note-to-pin mapping](final_proj/keys.h) |

## Prototype photos

- [Top view](Demo/Top-View.jpg)
- [Electronics-side view](Demo/Electronics-Side-View.jpg)
- [Plucking-side view](Demo/Plucking-Side-View.jpg)
- [Tuning pegs](Demo/Tuning-Pegs-Close-Up.jpg)
- [Servo pluckers](Demo/Servo-Pluckers-Close-Up.jpg)
- [String anchors](Demo/String-Anchors-Close-Up.jpg)
- [Arduino and wiring](Demo/Arduino-Wiring-Close-Up.jpg)

## Run the harp

1. Wire the seven servos and pushbutton using the [wiring diagram](Electronics/circuit-for-automated-harp.png). The servo signals use digital pins 46–52, and the pushbutton uses digital pin 53. Use the separate 5 V servo supply shown in the diagram and connect its ground to the Arduino ground.
2. Open [`final_proj.ino`](final_proj/final_proj.ino) in Arduino IDE. Keep `keys.h` in the same sketch folder and install the Arduino Servo library if needed.
3. Connect the Arduino Mega, select **Arduino Mega or Mega 2560** and its port in Arduino IDE, then upload the sketch.
4. Press the pushbutton to start playback.

## Change the melody

Edit the `melody[]` and `beat[]` arrays in the sketch together. Use a `NOTE_*` constant from `keys.h` for each playable note and `0` for a rest. Each melody entry needs one matching duration in `beat[]`, expressed as a fraction of a whole note. For example, `0.25` is a quarter note. Set the tempo with `bpm`.

## Credits

- **Team members** — Aarush Noheria, Kelly Bae, Anaya Selby
- **Instructors** — Dr. Kristan Hilby (Engineering Instructor), Dr. Kristin Lynn Drogos (Technical Communication Discussion Lead), Professor Becky Roberson (Technical Communication Instructor), Justin Roelofs (Laboratory Coordinator), Gabriel Lamey (Graduate Student Instructor)
- **Music** — “Married Life” from *Up*, composed by Michael Giacchino. [Reference arrangement on MuseScore](https://musescore.com/achesonpiano/scores/6653233)

## License

The original Arduino firmware is available under the [MIT License](LICENSE). The music and sheet music are subject to their respective rights holders’ terms.
