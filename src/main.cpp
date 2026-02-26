#include <Arduino.h>

constexpr int led_pin = C1;

void setup() { pinMode(led_pin, OUTPUT); }

#define FORCE_INLINE __attribute__((always_inline)) inline

FORCE_INLINE void turn_on() { GPIOC->BSHR = GPIO_Pin_1; }

FORCE_INLINE void turn_off() { GPIOC->BCR = GPIO_Pin_1; }

FORCE_INLINE void tick() { __asm__ volatile("nop"); }

template <int N> FORCE_INLINE void ticks() {
  if constexpr (N > 0) {
    tick();
    ticks<N - 1>();
  }
}

constexpr int overhead = 6;

FORCE_INLINE void send_one() {
  turn_on();
  ticks<27>();
  turn_off();
  ticks<30-overhead>();
}

FORCE_INLINE void send_zero() {
  turn_on();
  ticks<12>();
  turn_off();
  ticks<47-overhead>();
}

FORCE_INLINE void send_byte(uint8_t byte) {
  for (int i = 0; i < 8; i++) {
    if (byte & 0x80) {
      send_one();
    } else {
      send_zero();
    }
    byte <<= 1;
  }
}

void loop() {
  while (true) {
    delay(1);
    send_byte(0xF0);
    send_byte(0xF0);
    send_byte(0xF0);
  }
}
