/*
  Copyright © 2013 Eightomic
  eightomic@proton.me
*/

#include <stdint.h>

struct quarkburst64x1_light_state {
  uint64_t a;
  uint64_t b;
};

struct quarkburst64x1_heavy_state {
  uint64_t a;
  uint64_t b;
  uint64_t c;
};

struct quarkburst64x2_light_state {
  uint64_t output[2];
  uint64_t a;
  uint64_t b;
};

struct quarkburst64x2_heavy_state {
  uint64_t output[2];
  uint64_t a;
  uint64_t b;
  uint64_t c;
};

struct quarkburst64x4_light_state {
  uint64_t output[4];
  uint64_t a;
  uint64_t b;
};

struct quarkburst64x4_heavy_state {
  uint64_t output[4];
  uint64_t a;
  uint64_t b;
  uint64_t c;
  uint64_t d;
};

struct quarkburst64x8_light_state {
  uint64_t output[8];
  uint64_t a;
  uint64_t b;
  uint64_t c;
};

struct quarkburst64x8_heavy_state {
  uint64_t output[8];
  uint64_t a;
  uint64_t b;
  uint64_t c;
  uint64_t d;
};

uint64_t quarkburst64x1_light(struct quarkburst64x1_light_state *s) {
  s->a = ((s->a << 27) | (s->a >> 37)) ^ s->b;
  s->b += 1111111111111111;
  return s->a + s->b;
}

void quarkburst64x1_heavy(struct quarkburst64x1_heavy_state *s) {
  s->a = ((s->a << 29) | (s->a >> 35)) ^ s->b;
  s->b += 1111111111111111;
  s->c = ((s->c << 41) | (s->c >> 23)) + s->a;
}

void quarkburst64x2_light(struct quarkburst64x2_light_state *s) {
  s->a = ((s->a << 23) | (s->a >> 41)) ^ s->b;
  s->b += 11111111111111111;
  s->output[0] = s->a + s->b;
  s->output[1] = ((s->a << 47) | (s->a >> 17)) + s->b;
}

void quarkburst64x2_heavy(struct quarkburst64x2_heavy_state *s) {
  s->a = ((s->a << 29) | (s->a >> 35)) ^ s->b;
  s->b += 11111111111111111;
  s->output[0] = s->a + s->c;
  s->c = ((s->c << 43) | (s->c >> 21)) + s->a;
  s->output[1] = (s->a + s->b) ^ s->c;
}

void quarkburst64x4_light(struct quarkburst64x4_light_state *s) {
  s->a = ((s->a << 29) | (s->a >> 35)) ^ s->b;
  s->b += 111111111111111111;
  s->output[0] = s->a + s->b;
  s->output[1] = ((s->a << 47) | (s->a >> 17)) + s->b;
  s->output[2] = ((s->a << 41) | (s->a >> 23)) + s->b;
  s->output[3] = ((s->a << 21) | (s->a >> 43)) + s->b;
}

void quarkburst64x4_heavy(struct quarkburst64x4_heavy_state *s) {
  s->a = ((s->a << 29) | (s->a >> 35)) ^ s->b;
  s->b += 111111111111111111;
  s->output[0] = s->a + s->c;
  s->c = ((s->c << 47) | (s->c >> 17)) + s->a;
  s->output[1] = (s->a + s->b) ^ s->c;
  s->output[2] = s->a ^ s->d;
  s->d = ((s->d << 25) | (s->d >> 39)) + s->a;
  s->output[3] = s->a + ((s->d << 21) | (s->d >> 43));
}

void quarkburst64x8_light(struct quarkburst64x8_light_state *s) {
  s->a = ((s->a << 25) | (s->a >> 39)) ^ s->b;
  s->b += 111111111111111111;
  s->c = ((s->c << 45) | (s->c >> 19)) + s->a;
  s->output[0] = s->a + s->b;
  s->output[1] = ((s->a << 47) | (s->a >> 17)) + s->b;
  s->output[2] = ((s->a << 41) | (s->a >> 23)) + s->b;
  s->output[3] = ((s->a << 21) | (s->a >> 43)) + s->b;
  s->output[4] = s->a ^ s->c;
  s->output[5] = s->a + (s->c << 3);
  s->output[6] = s->a + ((s->c << 17) | (s->c >> 47));
  s->output[7] = ((s->a << 35) | (s->a >> 29)) + s->c;
}

void quarkburst64x8_heavy(struct quarkburst64x8_heavy_state *s) {
  s->a = ((s->a << 27) | (s->a >> 37)) ^ s->b;
  s->b += 111111111111111111;
  s->output[0] = s->a + s->c;
  s->c = ((s->c << 47) | (s->c >> 17)) + s->a;
  s->output[1] = (s->a + s->b) ^ s->c;
  s->output[2] = s->a ^ s->d;
  s->d = ((s->d << 25) | (s->d >> 39)) + s->a;
  s->output[3] = s->a + ((s->d << 21) | (s->d >> 43));
  s->output[4] = (s->a << 5) + (s->c ^ (s->c >> 19));
  s->output[5] = (s->b + s->c) ^ ((s->d << 45) | (s->d >> 19));
  s->output[6] = (s->a + s->d) ^ ((s->c << 19) | (s->c >> 45));
  s->output[7] = (s->a << 7) + (s->d ^ (s->d >> 45));
}
