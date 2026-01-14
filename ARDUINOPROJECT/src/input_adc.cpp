#include <avr/io.h>
#include "input_adc.h"

static Key adc_to_key(uint16_t v) {
  if (v < 100) return KEY_RIGHT;
  if (v > 100 && v < 250) return KEY_UP;
  if (v > 250 && v < 350) return KEY_DOWN;
  if (v > 400 && v < 600) return KEY_LEFT;
  if (v > 600 && v < 800) return KEY_SELECT;
  return KEY_NONE;
}

// Reads the ADC keypad and returns a key (no debounce)
Key read_key_raw(void) {
  ADCSRA |= (1<<ADSC);
  while (ADCSRA & (1<<ADSC));
  uint16_t raw = ADC;
  return adc_to_key(raw);
}