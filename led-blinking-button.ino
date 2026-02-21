#include <avr/io.h>
#include <avr/interrupt.h>

volatile uint8_t state = 0;
volatile unsigned long lastInterrupt = 0;
volatile unsigned long allOnTime = 0;
volatile uint8_t allOnActive = 0;

// ISR for external interrupt (button press on INT0 pin)
ISR(INT0_vect) {
  unsigned long now = micros();
  if (now - lastInterrupt > 250000) {
    state++;
    if (state > 4) state = 1;
    lastInterrupt = now;
    if (state == 4) {
      allOnTime = now;
      allOnActive = 1;
    }
  }
}

void setup() {
  // set PB0 (D8), PB1 (D9), PB2 (D10) as output for LEDs
  DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB2);

  // set PD2 (INT0 / D2) as input for push button
  DDRD &= ~(1 << PD2);
  PORTD |= (1 << PD2); // enable pull-up

  // configure external interrupt on falling edge
  EICRA |= (1 << ISC01);
  EICRA &= ~(1 << ISC00);
  EIMSK |= (1 << INT0);

  sei(); // enable global interrupts
}

void loop() {
  // turn off all LEDs by default
  PORTB &= ~((1 << PB0) | (1 << PB1) | (1 << PB2));

  if (state == 1) {
    PORTB |= (1 << PB0);          // LED on D8
  }
  else if (state == 2) {
    PORTB |= (1 << PB1);          // LED on D9
  }
  else if (state == 3) {
    PORTB |= (1 << PB2);          // LED on D10
  }
  else if (state == 4) {
    PORTB |= (1 << PB0) | (1 << PB1) | (1 << PB2);  // all LEDs ON
    if (allOnActive && (micros() - allOnTime > 1000000)) {
      state = 0;
      allOnActive = 0;
    }
  }
}