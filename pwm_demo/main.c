#include <libpynq.h>
#define SIGNAL_PERIOD 100000 // Frequency 1kHz
#define AMPLITUDE PWM0
#define FREQUENCY PWM1

int main(void) {
  // Initialisation
  pynq_init();
  buttons_init();
  switches_init();
  display_t display;
  display_init(&display);
  displayFillScreen(&display, RGB_PURPLE);
  switchbox_set_pin(IO_AR5, SWB_PWM0);
  switchbox_set_pin(IO_AR6, SWB_PWM1);
  pwm_init(AMPLITUDE, SIGNAL_PERIOD);
  pwm_init(FREQUENCY, SIGNAL_PERIOD);

  // Signal startup
  float duty_cycle_a = 1.0;
  float duty_cycle_f = 1.0;
  pwm_set_duty_cycle(AMPLITUDE, duty_cycle_a * SIGNAL_PERIOD);
  pwm_set_duty_cycle(FREQUENCY, duty_cycle_f * SIGNAL_PERIOD);

  // Display setup
  FontxFile fx16G[2];
  uint8_t buffer_fx16G[FontxGlyphBufSize];
  uint8_t fontWidth_fx16G, fontHeight_fx16G;
  InitFontx(fx16G, "/home/student/libpynq-5EWC0-2023-v0.2.6/fonts/ILGH24XB.FNT", "");
  GetFontx(fx16G, 0, buffer_fx16G, &fontWidth_fx16G, &fontHeight_fx16G);
  displaySetFontDirection(&display, TEXT_DIRECTION0);
  printf("Font loaded\n");
  uint8_t text_a[14] = "Amplitude: 10";
  uint8_t text_f[14] = "Frequency: 10";
  displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 4, text_a, RGB_WHITE);
  displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 2, text_f, RGB_WHITE);

  // Action loop
  int stopped = 0;
  while (1) {
    if (!get_switch_state(0)) {
      if (!stopped) {
        displayFillScreen(&display, RGB_RED);
        uint8_t done_text[] = "Stopped";
        displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 4, done_text, RGB_WHITE);
        stopped = 1;
        pwm_set_duty_cycle(AMPLITUDE, 0);
      }
      continue;
    }
    else {
      if (stopped) {
        displayFillScreen(&display, RGB_PURPLE);
        displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 4, text_a, RGB_WHITE);
        displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 2, text_f, RGB_WHITE);
        stopped = 0;
      }
      if (get_button_state(0)) {
        if (duty_cycle_a > 0.1)  {
          duty_cycle_a -= 0.1;
          pwm_set_duty_cycle(AMPLITUDE, duty_cycle_a * SIGNAL_PERIOD);
          displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 4, text_a, RGB_PURPLE);
          text_a[11] = '0' + (int)(duty_cycle_a * 10); text_a[12] = '0';
          displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 4, text_a, RGB_WHITE);
      }}
      if (get_button_state(1)) { if (duty_cycle_a < 1) {
        duty_cycle_a += 0.1;
        pwm_set_duty_cycle(AMPLITUDE, duty_cycle_a * SIGNAL_PERIOD);
        displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 4, text_a, RGB_PURPLE);
        text_a[11] = '0' + (int)(duty_cycle_a * 10); text_a[12] = '0';
        displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 4, text_a, RGB_WHITE);
      }}
      if (get_button_state(2)) {
        if (duty_cycle_f >= 0.2)  {
          duty_cycle_f -= 0.1;
          pwm_set_duty_cycle(FREQUENCY, duty_cycle_f * SIGNAL_PERIOD);
          displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 2, text_f, RGB_PURPLE);
          text_f[11] = '0' + (int)(duty_cycle_f * 10); text_f[12] = '0';
          displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 2, text_f, RGB_WHITE);
      }}
      if (get_button_state(3)) { if (duty_cycle_f < 0.9) {
        duty_cycle_f += 0.1;
        pwm_set_duty_cycle(FREQUENCY, duty_cycle_f * SIGNAL_PERIOD);
        displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 2, text_f, RGB_PURPLE);
        text_f[11] = '0' + (int)(duty_cycle_f * 10); text_f[12] = '0';
        displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 2, text_f, RGB_WHITE);
      }}
      if (get_button_state(0) && get_button_state(3)) break;
  }}
  displayFillScreen(&display, RGB_RED);
  uint8_t done_text[] = "Done";
  displayDrawString(&display, fx16G, 28, fontHeight_fx16G * 4, done_text, RGB_WHITE);
  printf("Exploding...\n");
  pwm_destroy(AMPLITUDE);
  buttons_destroy();
  switches_destroy();
  display_destroy(&display);
  pynq_destroy();
  return EXIT_SUCCESS;
}