#include <Arduino.h>
#include <LiquidCrystal.h>
#include "ota.hpp"

#define LCD1602_RS_PIN 32
#define LCD1602_RW_PIN 18
#define LCD1602_EN_PIN 17

#define LCD1602_LED_PIN 13

#define LCD1602_DB7_PIN 14
#define LCD1602_DB6_PIN 27
#define LCD1602_DB5_PIN 25
#define LCD1602_DB4_PIN 33

#define BTN_LEFT_PIN 36
#define BTN_RIGHT_PIN 39
#define BTN_DOWN_PIN 34
#define BTN_COUNT_PIN 23
#define BTN_DIR_PIN 22



int32_t counter = 0;

uint32_t btn_durations[] = {0, 0, 0, 0, 0};
uint8_t btn_pins[] = {
    BTN_LEFT_PIN, BTN_RIGHT_PIN, BTN_DOWN_PIN, BTN_COUNT_PIN
    // , BTN_DIR_PIN
};


void on_encoder_p(){
  counter++;
}

void on_encoder_n(){
  counter--;
}

void pollEnc(bool e0, bool e1) {
  static bool p0,p1;
    if (p0 ^ p1 ^ e0 ^ e1) {
        if (p1 ^ e0) {on_encoder_p();} else {on_encoder_n();};
        p0 = e0;
        p1 = e1;
    }
}


typedef void (*key_cb)(uint32_t duration);

void on_left_up(uint32_t duration) {}
void on_rigth_up(uint32_t duration) {}
void on_down_up(uint32_t duration) {

  if (duration>5000) counter =0;

}
void on_count_up(uint32_t duration) {
  counter++;
}
void on_dir_up(uint32_t duration) {}

key_cb btn_up[] = {
    on_left_up, on_rigth_up, on_down_up, on_count_up
    // , on_dir_up
};

void on_left_down(uint32_t duration) {
  counter --;
}
void on_rigth_down(uint32_t duration) {
  counter++;
}
void on_down_down(uint32_t duration) {}
void on_count_down(uint32_t duration) {

}
void on_dir_down(uint32_t duration) {}

key_cb btn_down[] = {
    on_left_down, on_rigth_down, on_down_down, on_count_down
    // , on_dir_down
};

key_cb *btn_cbs[] = {btn_down, btn_up};

TimerHandle_t LCDTimer;
TimerHandle_t BTNTimer;

char display[33] = {0};
LiquidCrystal lcd(LCD1602_RS_PIN, LCD1602_RW_PIN, LCD1602_EN_PIN, LCD1602_DB4_PIN, LCD1602_DB5_PIN, LCD1602_DB6_PIN, LCD1602_DB7_PIN);

void LCDRefresh(void)
{

  // LCD1602_setCursor(0,0);
  // LCD1602_Write(display, 16);
  // LCD1602_setCursor(1,0);
  // LCD1602_Write(display+16, 16);
  lcd.setCursor(0, 0);
  lcd.print(display);

  Serial.print(display);
  Serial.print("\r");
}

uint8_t debounce(uint8_t sample, uint8_t *toggle)
{
  static uint8_t state, cnt0, cnt1;
  uint8_t delta;

  delta = sample ^ state;
  cnt1 = (cnt1 ^ cnt0) & delta;
  cnt0 = ~cnt0 & delta;

  *toggle = delta & ~(cnt0 | cnt1);
  state ^= *toggle;

  return state;
}

void readkeys()
{
  uint32_t now = millis();
  uint8_t sample = 0;

  for (size_t i = 0; i < (sizeof(btn_pins) / sizeof(btn_pins[0])); i++)
  {
    sample |= digitalRead(btn_pins[i]) << i;
  }

  uint8_t toggle = 0;
  uint8_t state = debounce(sample, &toggle);

  for (size_t i = 0; i < (sizeof(btn_pins) / sizeof(btn_pins[0])); i++)
  {

    if (toggle & (1 << i))
    {
      btn_cbs[state & (1 << i)][i](now - btn_durations[i]);
      btn_durations[i] = now;
    }
  }
}

void setup()
{
  Serial.begin(115200);
  setup_ota();
  lcd.begin(16, 2);
  lcd.clear();
  LCDTimer = xTimerCreate("LCDTimer", pdMS_TO_TICKS(200), pdTRUE, (void *)0, reinterpret_cast<TimerCallbackFunction_t>(LCDRefresh));
  xTimerStart(LCDTimer, 0);

  BTNTimer = xTimerCreate("ButtonTimer", pdMS_TO_TICKS(10), pdTRUE, (void *)0, reinterpret_cast<TimerCallbackFunction_t>(readkeys));
  xTimerStart(BTNTimer, 0);
}

void loop()
{
  snprintf(display, 32, "%lu", millis());
}
