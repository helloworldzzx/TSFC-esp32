#include <Arduino.h>
#include <U8g2lib.h>

// ========== 0.96 OLED I2C 正确配置 SCL=22 SDA=23 ==========
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, 22, 23);

#define BUZZER_PIN 25

// LED 引脚
#define LED_Do 2
#define LED_Re 0
#define LED_Mi 4
#define LED_Fa 16
#define LED_Sol 17
#define LED_La 5
#define LED_Si 18
#define LED_DoH 19

// 音调频率
#define Do 262
#define Re 294
#define Mi 330
#define Fa 349
#define FaS 370
#define Sol 392
#define La 440
#define Si 494
#define DoH 523

#define BEAT 500
#define HALF_BEAT (BEAT / 2)
#define QUARTER_BEAT (BEAT / 4)

// 函数声明
void allLedsOff();
void playTone(int freq, int duration, const char *line1 = "", const char *line2 = "");
void showLyric(const char *line1, const char *line2 = "");

// ===================== SETUP =====================
void setup()
{
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, HIGH);
  noTone(BUZZER_PIN);

  pinMode(LED_Do, OUTPUT);
  pinMode(LED_Re, OUTPUT);
  pinMode(LED_Mi, OUTPUT);
  pinMode(LED_Fa, OUTPUT);
  pinMode(LED_Sol, OUTPUT);
  pinMode(LED_La, OUTPUT);
  pinMode(LED_Si, OUTPUT);
  pinMode(LED_DoH, OUTPUT);
  allLedsOff();

  // ========== OLED 正确初始化 ==========
  u8g2.begin();
  u8g2.enableUTF8Print();
  u8g2.setFont(u8g2_font_wqy12_t_gb2312);

  showLyric("鲁能泰山队歌", "系统启动...");
  delay(2000);
}

// ===================== 全部关灯 =====================
void allLedsOff()
{
  digitalWrite(LED_Do, LOW);
  digitalWrite(LED_Re, LOW);
  digitalWrite(LED_Mi, LOW);
  digitalWrite(LED_Fa, LOW);
  digitalWrite(LED_Sol, LOW);
  digitalWrite(LED_La, LOW);
  digitalWrite(LED_Si, LOW);
  digitalWrite(LED_DoH, LOW);
}

// ===================== OLED 显示歌词 =====================
void showLyric(const char *line1, const char *line2)
{
  u8g2.clearBuffer();
  u8g2.setCursor(0, 25);
  u8g2.print(line1);
  u8g2.setCursor(0, 50);
  u8g2.print(line2);
  u8g2.sendBuffer();
}

// ===================== 播放音符 + LED + 歌词 =====================
void playTone(int freq, int duration, const char *line1, const char *line2)
{
  // 显示歌词
  if (strlen(line1) > 0)
  {
    showLyric(line1, line2);
  }

  // 亮灯
  allLedsOff();
  switch (freq)
  {
  case Do:
    digitalWrite(LED_Do, HIGH);
    break;
  case Re:
    digitalWrite(LED_Re, HIGH);
    break;
  case Mi:
    digitalWrite(LED_Mi, HIGH);
    break;
  case Fa:
    digitalWrite(LED_Fa, HIGH);
    break;
  case Sol:
    digitalWrite(LED_Sol, HIGH);
    break;
  case La:
    digitalWrite(LED_La, HIGH);
    break;
  case Si:
    digitalWrite(LED_Si, HIGH);
    break;
  case DoH:
    digitalWrite(LED_DoH, HIGH);
    break;
  }

  // 发声
  tone(BUZZER_PIN, freq);
  delay(duration);
  noTone(BUZZER_PIN);
  allLedsOff();
  delay(30);
}

// ===================== 主循环 =====================
void loop()
{
  showLyric("前奏", "");
  playTone(Sol, BEAT);
  playTone(Mi, BEAT);
  playTone(Do, BEAT);
  playTone(Mi, BEAT);

  playTone(Sol, BEAT);
  playTone(DoH, BEAT);
  delay(BEAT);
  playTone(Mi, BEAT);

  playTone(Sol, BEAT + HALF_BEAT);
  playTone(Mi, QUARTER_BEAT);
  playTone(Do, BEAT);
  playTone(Mi, BEAT);

  playTone(Re, BEAT);
  playTone(Sol, BEAT);
  delay(BEAT);
  playTone(Mi, BEAT);

  playTone(Sol, BEAT + HALF_BEAT);
  playTone(Mi, QUARTER_BEAT);
  playTone(Do, BEAT);
  playTone(Mi, BEAT);

  playTone(Fa, BEAT);
  playTone(La, BEAT);
  playTone(DoH, BEAT);
  delay(BEAT);
  playTone(La, BEAT);

  playTone(Sol, BEAT + HALF_BEAT);
  playTone(Mi, QUARTER_BEAT);
  playTone(Do, BEAT);
  playTone(Mi, BEAT);

  playTone(Re, BEAT * 3);
  delay(BEAT);

  // ========== 歌词开始 ==========
  delay(HALF_BEAT);
  delay(HALF_BEAT);
  delay(HALF_BEAT);
  playTone(Do, HALF_BEAT, "我们是风", "我们是电");
  playTone(Re, HALF_BEAT);
  playTone(Do, HALF_BEAT);

  playTone(Sol, BEAT);
  delay(HALF_BEAT);
  delay(HALF_BEAT);
  playTone(Do, HALF_BEAT);
  playTone(Re, HALF_BEAT);
  playTone(Do, HALF_BEAT);

  playTone(Mi, HALF_BEAT);
  playTone(Re, HALF_BEAT);
  playTone(Do, HALF_BEAT);
  delay(HALF_BEAT);
  playTone(Do, HALF_BEAT, "我们是", "桔红色的火焰");
  playTone(Re, HALF_BEAT);
  playTone(Do, HALF_BEAT);

  playTone(Sol, HALF_BEAT);
  playTone(Sol, HALF_BEAT);
  playTone(Sol, HALF_BEAT);
  playTone(DoH, HALF_BEAT);
  playTone(Re, HALF_BEAT);
  playTone(Mi, HALF_BEAT);

  playTone(Mi, BEAT);
  delay(HALF_BEAT);
  delay(HALF_BEAT);
  playTone(Do, HALF_BEAT, "我们是钢", "我们是铁");
  playTone(Re, HALF_BEAT);
  playTone(Do, HALF_BEAT);

  playTone(La, BEAT);
  delay(HALF_BEAT);
  delay(HALF_BEAT);
  playTone(Do, HALF_BEAT);
  playTone(Re, HALF_BEAT);
  playTone(Do, HALF_BEAT);

  playTone(Mi, HALF_BEAT);
  playTone(Fa, HALF_BEAT);
  playTone(Sol, HALF_BEAT);
  delay(HALF_BEAT);
  playTone(Do, HALF_BEAT, "我们是", "永不倒的泰山");
  playTone(Re, HALF_BEAT);
  playTone(Do, HALF_BEAT);

  playTone(Sol, BEAT);
  playTone(Sol, BEAT);
  playTone(Do, HALF_BEAT);
  playTone(Do, HALF_BEAT);
  playTone(Do, BEAT);
  delay(BEAT);

  playTone(La, HALF_BEAT, "攻攻", "像风雷电闪");
  delay(HALF_BEAT);
  delay(HALF_BEAT);
  playTone(La, HALF_BEAT);
  delay(BEAT);
  delay(HALF_BEAT);
  playTone(La, HALF_BEAT);
  playTone(Sol, BEAT);
  playTone(Sol, HALF_BEAT);
  playTone(Sol, BEAT);
  playTone(Do, BEAT);

  playTone(Re, HALF_BEAT, "守守", "就稳如泰山");
  delay(HALF_BEAT);
  delay(HALF_BEAT);
  playTone(Re, HALF_BEAT);
  delay(BEAT);
  delay(HALF_BEAT);
  playTone(Re, HALF_BEAT);
  playTone(Re, HALF_BEAT);
  playTone(Sol, BEAT);
  playTone(Sol, QUARTER_BEAT);
  playTone(FaS, QUARTER_BEAT);
  playTone(Sol, BEAT);
  delay(BEAT);
  playTone(La, HALF_BEAT, "攻攻", "像风雷电闪");
  delay(HALF_BEAT);
  delay(HALF_BEAT);
  playTone(La, HALF_BEAT);
  delay(BEAT);
  delay(HALF_BEAT);
  playTone(La, HALF_BEAT);
  playTone(Sol, BEAT);
  playTone(Sol, HALF_BEAT);
  playTone(Sol, BEAT);
  playTone(Do, BEAT);

  playTone(Re, HALF_BEAT, "守守", "就稳如泰山");
  delay(HALF_BEAT);
  delay(HALF_BEAT);
  playTone(Re, HALF_BEAT);
  delay(BEAT);
  delay(HALF_BEAT);
  playTone(Re, HALF_BEAT);
  playTone(Re, HALF_BEAT);
  playTone(Sol, BEAT);
  playTone(Sol, QUARTER_BEAT);
  playTone(FaS, QUARTER_BEAT);
  playTone(Sol, BEAT);
  delay(BEAT);

  playTone(Sol, HALF_BEAT, "让那火火的足球", "");
  playTone(Sol, HALF_BEAT);
  playTone(Sol, BEAT);
  playTone(Do, BEAT);
  playTone(Do, BEAT);
  playTone(Fa, BEAT);
  playTone(Fa, BEAT);
  delay(BEAT);

  playTone(Fa, BEAT, "永远属于咱鲁能", "");
  playTone(Fa, HALF_BEAT);
  playTone(Fa, BEAT);
  playTone(Fa, HALF_BEAT);
  playTone(Fa, HALF_BEAT);
  playTone(Do, BEAT);
  playTone(Mi, BEAT);
  delay(BEAT);

  playTone(Sol, HALF_BEAT, "让那胜利的奖杯", "");
  playTone(Sol, HALF_BEAT);
  playTone(Sol, BEAT);
  playTone(Sol, BEAT);
  playTone(Mi, BEAT);
  playTone(Do, BEAT);
  playTone(La, BEAT);
  delay(BEAT);

  playTone(Sol, BEAT, "永远属于咱泰山", "");
  playTone(Sol, HALF_BEAT);
  playTone(Sol, BEAT);
  playTone(Sol, HALF_BEAT);
  playTone(Sol, HALF_BEAT);
  playTone(Si, BEAT);
  playTone(DoH, BEAT);

  // ========== 结束 ==========
  noTone(BUZZER_PIN);
  allLedsOff();
  showLyric("鲁能泰山", "山东大汉");

  // 流水灯
  digitalWrite(LED_Do, HIGH);
  delay(120);
  digitalWrite(LED_Re, HIGH);
  delay(120);
  digitalWrite(LED_Mi, HIGH);
  delay(120);
  digitalWrite(LED_Fa, HIGH);
  delay(120);
  digitalWrite(LED_Sol, HIGH);
  delay(120);
  digitalWrite(LED_La, HIGH);
  delay(120);
  digitalWrite(LED_Si, HIGH);
  delay(120);
  digitalWrite(LED_DoH, HIGH);
  delay(120);
  delay(200);
  allLedsOff();

  showLyric("鲁能泰山", "勇往直前");
  delay(3000);
}