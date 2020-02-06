/*
 * IRrecord: record and play back IR signals as a minimal 
 * An IR detector/demodulator must be connected to the input RECV_PIN.
 * An IR LED must be connected to the output PWM pin 3.
 * A button must be connected to the input BUTTON_PIN; this is the
 * send button.
 * A visible LED can be connected to STATUS_PIN to provide status.
 *
 * The logic is:
 * If the button is pressed, send the IR code.
 * If an IR code is received, record it.
 *
 * Version 0.11 September, 2009
 * Copyright 2009 Ken Shirriff
 * http://arcfn.com
 */

#include <IRremote.h>

#define FLIP_BIT(from,to,n) ((((n >> (31-from)) & 1) << (31-to)) | (((n >> (31-to)) & 1) << (31-from)))
// The library that I'm using expects a different order bits in a bytes than the one that I caputured.
// Example: my capture: 0x02A008F7, what the library wants: 0x400510EF 
#define CONV(n) (\
  FLIP_BIT(0, 7, n) | FLIP_BIT(1, 6, n) | FLIP_BIT(2, 5, n) | FLIP_BIT(3, 4, n) | \
  FLIP_BIT(8, 15, n) | FLIP_BIT(9, 14, n) | FLIP_BIT(10, 13, n) | FLIP_BIT(11, 12, n) | \
  FLIP_BIT(16, 23, n) | FLIP_BIT(17, 22, n) | FLIP_BIT(18, 21, n) | FLIP_BIT(19, 20, n) | \
  FLIP_BIT(24, 31, n) | FLIP_BIT(25, 30, n) | FLIP_BIT(26, 29, n) | FLIP_BIT(27, 28, n))

struct Button {
  Button(int pin, unsigned long command) : pin_(pin), command_(CONV(command)), lastState_(LOW) {}
  int pin_;
  unsigned long command_;
  int lastState_;
};

const int num_buttons = 1;
Button buttons[num_buttons] = {Button(12, 0x02A008F7)};

IRsend irsend;

void setup()
{
  Serial.begin(9600);
  for (int i = 0; i < num_buttons; ++i) {
    Button& button = buttons[i];
    pinMode(button.pin_, INPUT);
  }
}

//int lastButtonState;

void loop() {
  for (int i = 0; i < num_buttons; ++i) {
    Button& button = buttons[i];
    // If button pressed, send the code.
    int buttonState = digitalRead(button.pin_);
    if (button.lastState_ == HIGH && buttonState == LOW) {
      Serial.println("Released");
    }
  
    if (buttonState) {
      Serial.println("Pressed, sending");
      if (button.lastState_ == buttonState) {
        // repeat
        irsend.sendNEC(REPEAT, 32);
      } else {
        irsend.sendNEC(button.command_, 32); // wrong endian?
      }
      
      delay(50); // Wait a bit between retransmissions
    } 
    button.lastState_ = buttonState;
  }
}
