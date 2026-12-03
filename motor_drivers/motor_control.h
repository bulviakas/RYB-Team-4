#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H
#define SIGNAL_PERIOD 100000
static float amp_dc = 1.0;
static float freq_dc = 1.0;

static display_t display;
static FontxFile fx16G[2];
int displayText(int x,int y,const char *text, uint16_t color) 
{
  static int call_count = 0;
  displayDrawString(&display, fx16G, x, y, (uint8_t *)text, color);
  call_count++;
  return call_count;
}

void base() 
{
  displayFillScreen(&display, RGB_BLACK);
  displayDrawString(&display,fx16G, 30, 20, (uint8_t *)"Motor Control Submodule", RGB_YELLOW);
  displayDrawString(&display,fx16G, 10, 50, (uint8_t *)"Frequency:", RGB_CYAN);
  displayDrawString(&display,fx16G, 10, 70, (uint8_t *)"Amplitude:", RGB_YELLOW);
  displayDrawString(&display,fx16G, 30, 100, (uint8_t *)"Frequency Duty Cycle", RGB_CYAN);
  displayDrawString(&display,fx16G, 30, 170, (uint8_t *)"Amplitude Duty Cycle", RGB_YELLOW);
  displayDrawRect(&display, 30, 110, 212, 150, RGB_WHITE);
  displayDrawRect(&display, 30, 180, 212, 220, RGB_WHITE);
}

void values(float *freq,float *amp)
{
  char labelfreq[16];
  char labelamp[16];
  snprintf(labelfreq, sizeof(labelfreq), "%.2f%%", *freq);
  snprintf(labelamp, sizeof(labelamp), "%.2f%%", *amp);
  displayText(90,50,labelfreq, RGB_WHITE);
  displayText(90,70,labelamp, RGB_WHITE);
}

void fbar(int num)
{
  if (num <= 0) return;

  int x1 = 36;
  int x2 = 44;
  int y1 = 116;
  int y2 = 144;
  int i = 0;

  do
  {
    displayDrawFillRect(&display, x1, y1, x2, y2, RGB_CYAN);
    x1 += 18;
    x2 += 18;
    i++;
  } while (i < num);
}

void abar(int num)
{
  if (num <= 0) return;

  int x1 = 36;
  int x2 = 44;
  int y1 = 186;
  int y2 = 214;
  int i = 0;

  do
  {
    displayDrawFillRect(&display, x1, y1, x2, y2, RGB_YELLOW  );
    x1 += 18;
    x2 += 18;
    i++;
  } while (i < num);
}

static int mc_pct(float dc)  { return (int)((1.0f - dc) * 100.0f + 0.5f); }
static int mc_bars(float dc) { return (int)((1.0f - dc) * 10.0f + 0.5f); }

static void mc_change(int ytext, int y1, int y2, uint16_t color, float old_dc, float new_dc){
  char buf[16];
  snprintf(buf, sizeof(buf), "%.2f%%", (float)mc_pct(old_dc));
  displayText(90, ytext, buf, RGB_BLACK);
  snprintf(buf, sizeof(buf), "%.2f%%", (float)mc_pct(new_dc));
  displayText(90, ytext, buf, RGB_WHITE);

  int ob = mc_bars(old_dc), nb = mc_bars(new_dc);
  for (int i = (ob < nb ? ob : nb); i < (ob > nb ? ob : nb); i++){
    displayDrawFillRect(&display, 36 + 18*i, y1, 44 + 18*i, y2,
                        nb > ob ? color : RGB_BLACK);
  }
}

void mc_update(){
  float f = (float)mc_pct(freq_dc), a = (float)mc_pct(amp_dc);
  base();
  values(&f, &a);
  fbar(mc_bars(freq_dc));
  abar(mc_bars(amp_dc));
  pwm_set_duty_cycle(PWM0, (uint32_t)(amp_dc * SIGNAL_PERIOD + 0.5));
  pwm_set_duty_cycle(PWM1, (uint32_t)(freq_dc * SIGNAL_PERIOD + 0.5));
}

void motor_control_init(){
  display_init(&display);
  InitFontx(fx16G,"/home/student/libpynq-5EWC0-2023-v0.2.6/fonts/ILGH16XB.FNT","");
  switchbox_set_pin(IO_AR5, SWB_PWM0);
  switchbox_set_pin(IO_AR6, SWB_PWM1);
  pwm_init(PWM0, SIGNAL_PERIOD);
  pwm_init(PWM1, SIGNAL_PERIOD);
  mc_update();
}

void motor_control(){

  if (get_button_state(0) && get_button_state(3)) return;

  int changed = 0;
  float old;

  if (get_button_state(0) && amp_dc > 0.25) {
    old = amp_dc;  amp_dc -= 0.2;
    mc_change(70, 186, 214, RGB_YELLOW, old, amp_dc);
    changed = 1;
  }
  if (get_button_state(1) && amp_dc < 0.95) {
    old = amp_dc;  amp_dc += 0.2;
    mc_change(70, 186, 214, RGB_YELLOW, old, amp_dc);
    changed = 1;
  }
  if (get_button_state(2) && freq_dc > 0.25) {
    old = freq_dc; freq_dc -= 0.2;
    mc_change(50, 116, 144, RGB_CYAN, old, freq_dc);
    changed = 1;
  }
  if (get_button_state(3) && freq_dc < 0.95) {
    old = freq_dc; freq_dc += 0.2;          // was "=+"
    mc_change(50, 116, 144, RGB_CYAN, old, freq_dc);
    changed = 1;
  }

  if (changed) {
    pwm_set_duty_cycle(PWM0, (uint32_t)(amp_dc * SIGNAL_PERIOD + 0.5));
    pwm_set_duty_cycle(PWM1, (uint32_t)(freq_dc * SIGNAL_PERIOD + 0.5));
    sleep_msec(150);
  }
}

#endif