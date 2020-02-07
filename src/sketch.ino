#include <IRremote.h>

#define FLIP_BIT(from,to,n) ((((n >> (31-from)) & 1) << (31-to)) | (((n >> (31-to)) & 1) << (31-from)))
// The library that I'm using expects a different order bits in a bytes than the one that I caputured.
// Example: my capture: 0x02A008F7, what the library wants: 0x400510EF 
#define CONV(n) (\
  FLIP_BIT(0, 7, n) | FLIP_BIT(1, 6, n) | FLIP_BIT(2, 5, n) | FLIP_BIT(3, 4, n) | \
  FLIP_BIT(8, 15, n) | FLIP_BIT(9, 14, n) | FLIP_BIT(10, 13, n) | FLIP_BIT(11, 12, n) | \
  FLIP_BIT(16, 23, n) | FLIP_BIT(17, 22, n) | FLIP_BIT(18, 21, n) | FLIP_BIT(19, 20, n) | \
  FLIP_BIT(24, 31, n) | FLIP_BIT(25, 30, n) | FLIP_BIT(26, 29, n) | FLIP_BIT(27, 28, n))

// Uses pin P1
IRsend irsend;

void setup()
{
  // blink the LED for some sign of life
  pinMode(0, OUTPUT);
}

void loop() {
  delay(1000);
  digitalWrite(0, HIGH);
  // send "Input" remote command
  irsend.sendNEC(CONV(0x02A008F7), 32);
  delay(1000);
  digitalWrite(0, LOW);
  irsend.sendNEC(CONV(0x02A008F7), 32);
}
