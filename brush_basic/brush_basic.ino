// 智能掃落葉裝置：滾刷馬達控制程式（基本版）
// 開機等 3 秒 -> 用固定的 PWM 數值清掃一段時間 -> 自動停止
// 要換轉速時，修改 motorSpeed 再重新上傳

// 腳位設定（請依照實際接線修改）
const int PWMA = 3;   // 控制速度，要接 PWM 腳位
const int AIN1 = 7;   // 控制方向
const int AIN2 = 8;   // 控制方向
const int STBY = 6;   // 待機控制

// 實驗設定
const int motorSpeed = 150;              // 操縱變因：滾刷轉速（0～255）
const unsigned long cleanTime = 30000;   // 控制變因：清掃時間（毫秒），30000 = 30 秒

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

void setup() {
  pinMode(PWMA, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(STBY, OUTPUT);
  brushStop();

  delay(3000);              // 開機後等 3 秒再開始
  brushStart(motorSpeed);   // 滾刷開始轉動
  delay(cleanTime);         // 清掃固定的時間
  brushStop();              // 時間到，停止
}

void loop() {
  // 每次開機只清掃一次，要重做請按 Reset 鍵
}
