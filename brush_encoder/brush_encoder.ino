// 智能掃落葉裝置：滾刷馬達控制程式（旋轉編碼器版）
// 轉動旋鈕：設定 PWM 數值（0～255）
// 按下旋鈕：開始清掃，時間到自動停止；清掃中再按一次可以提早停止
// 打開序列埠監控視窗（9600）可以看到目前的 PWM 數值

// TB6612 腳位（請依照實際接線修改）
const int PWMA = 3;   // 控制速度，要接 PWM 腳位
const int AIN1 = 7;   // 控制方向
const int AIN2 = 8;   // 控制方向
const int STBY = 6;   // 待機控制

// 旋轉編碼器腳位（請依照實際接線修改）
const int ENC_CLK = 2;
const int ENC_DT = 4;
const int ENC_SW = 5;

// 實驗設定
const int speedStep = 5;                 // 旋鈕每轉一格，PWM 改變多少
const unsigned long cleanTime = 30000;   // 控制變因：清掃時間（毫秒），30000 = 30 秒

int motorSpeed = 150;                    // 操縱變因：滾刷轉速（0～255）
bool cleaning = false;
unsigned long startTime = 0;
int lastClk = HIGH;
int lastSw = HIGH;
unsigned long lastPress = 0;

// 滾刷順時針旋轉
void brushStart(int speedValue) {
  digitalWrite(STBY, HIGH);
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, speedValue);
}

// 滾刷停止並進入待機
void brushStop() {
  analogWrite(PWMA, 0);
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  digitalWrite(STBY, LOW);
}

// 旋鈕按下的瞬間回傳 true（250 毫秒內的彈跳不算）
bool buttonPressed() {
  int sw = digitalRead(ENC_SW);
  bool pressed = (lastSw == HIGH && sw == LOW && millis() - lastPress > 250);
  if (pressed) lastPress = millis();
  lastSw = sw;
  return pressed;
}

// 讀取旋鈕，調整 PWM 數值
void readKnob() {
  int clk = digitalRead(ENC_CLK);
  if (lastClk == HIGH && clk == LOW && !cleaning) {   // 清掃中不能改轉速
    if (digitalRead(ENC_DT) == HIGH) {
      motorSpeed += speedStep;
    } else {
      motorSpeed -= speedStep;
    }
    motorSpeed = constrain(motorSpeed, 0, 255);
    Serial.print("PWM = ");
    Serial.println(motorSpeed);
  }
  lastClk = clk;
}

void setup() {
  pinMode(PWMA, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(STBY, OUTPUT);
  brushStop();

  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);
  lastClk = digitalRead(ENC_CLK);

  Serial.begin(9600);
  Serial.print("PWM = ");
  Serial.println(motorSpeed);
}

void loop() {
  readKnob();

  if (buttonPressed()) {
    if (cleaning) {
      brushStop();
      cleaning = false;
      Serial.println("提早停止");
    } else {
      brushStart(motorSpeed);
      cleaning = true;
      startTime = millis();
      Serial.println("開始清掃");
    }
  }

  if (cleaning && millis() - startTime >= cleanTime) {
    brushStop();
    cleaning = false;
    Serial.println("時間到，停止");
  }
}
