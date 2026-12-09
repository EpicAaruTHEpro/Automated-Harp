/*
  Automated harp firmware for Engineering 100, Section 760
  University of Michigan
  Created by Aarush Noheria
*/

#include "keys.h"
#include <Servo.h>

const int bpm = 120;
// Servo pulse width limits in microseconds.
const int pwm_min = 1000;
const int pwm_max = 2000;

Servo F3_servo;
Servo G3_servo;
Servo A3_servo;
Servo B3_servo;
Servo C4_servo;
Servo D4_servo;
Servo E4_servo;

const int buttonPin = 53;

int buttonState = 0;
// Track each servo position in the same order as keys.
int servoAngles[7] = {0, 0, 0, 0, 0, 0, 0};

struct Key {
  int note;      // Note identifier and servo signal pin.
  Servo* servo;
};

Key keys[] = {
  { NOTE_F3,  &F3_servo },
  { NOTE_G3,  &G3_servo },
  { NOTE_A3,  &A3_servo },
  { NOTE_B3,  &B3_servo },
  { NOTE_C4,  &C4_servo },
  { NOTE_D4,  &D4_servo },
  { NOTE_E4,  &E4_servo },
};

// Playback sequence. Each entry is a single note or a rest (0).
int melody[] = {
  0, NOTE_C4, NOTE_E4, NOTE_C4, NOTE_B3,
  0, NOTE_C4, NOTE_E4, NOTE_B3, NOTE_A3,
  0, NOTE_A3, NOTE_C4, NOTE_A3, NOTE_G3,
  0, NOTE_A3, NOTE_E4, NOTE_D4,
  0, NOTE_A3, NOTE_E4, NOTE_D4, NOTE_C4, NOTE_A3,
  0, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_B3,
  0, NOTE_B3, NOTE_D4, NOTE_B3, NOTE_G3,
  0, NOTE_G3, NOTE_B3, NOTE_G3, NOTE_F3,
  0, NOTE_E4, NOTE_F3, NOTE_G3, NOTE_A3, NOTE_B3,
  0, NOTE_G3, NOTE_A3, NOTE_B3,
};

// Duration of each melody entry, expressed as a fraction of a whole note.
double beat[] = {
  0.375, 0.125, 0.125, 0.125, 1,
  0.125, 0.125, 0.125, 0.125, 0.25,
  0.125, 0.125, 0.125, 0.125, 0.5,
  0.125, 0.125, 0.25, 0.25,
  0.125, 0.125, 0.25, 0.25, 0.25, 1,
  0.125, 0.125, 0.125, 0.125, 1,
  0.125, 0.125, 0.125, 0.125, 0.25,
  0.125, 0.125, 0.125, 0.125, 0.75,
  0.25, 0.25, 0.25, 0.375, 0.125, 0.75,
  0.25, 0.25, 0.25, 0.25,
};

const int NKEYS = sizeof(keys)/sizeof(keys[0]);
const int numNotes = sizeof(melody) / sizeof(melody[0]);


void playOneNote(int note, int duration) {
  if (note == 0) {
    // During a rest, keep the servos in their current positions.
    delay(duration);
    return;
  }

  for (int i = 0; i < NKEYS; i++) {
    if (keys[i].note == note) {
      // Alternate the plucking servo between 0 and 90 degrees.
      if (servoAngles[i] == 0) {
        servoAngles[i] = 90;
        (*keys[i].servo).write(90);
        delay(duration);
        return;
      }

      else if (servoAngles[i] == 90) {
        servoAngles[i] = 0;
        (*keys[i].servo).write(0);
        delay(duration);
        return;
      }
    }
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(buttonPin, INPUT);

  // Attach each servo to its signal pin and set its starting angle to 0 degrees.
  for (int i = 0; i < NKEYS; i++) {
    (*keys[i].servo).attach(keys[i].note, pwm_min, pwm_max);
    (*keys[i].servo).write(0);
  }

  Serial.println("Initialization Complete");
}

void loop() {
  buttonState = digitalRead(buttonPin);

  Serial.println("button state:");
  Serial.println(buttonState);
  if (buttonState == HIGH) {

    for (int thisNote = 0; thisNote < numNotes; thisNote++) {
      double beatDuration = 60.0 / bpm;  // Seconds per quarter note.

      delay(10);

      // Convert whole-note fractions to milliseconds using four beats per whole note.
      int noteDuration = (int)(beat[thisNote] * 4 * beatDuration * 1000);
      int note = melody[thisNote];
      playOneNote(note, noteDuration);
    }

    // Pause before the button can trigger playback again.
    delay(5000);
  }
}
