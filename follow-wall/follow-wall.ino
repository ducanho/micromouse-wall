#include <Arduino.h>

// Cấu hình chân
const uint8_t ENCODER_LEFT_CLK = 2;
const uint8_t ENCODER_RIGHT_CLK = 3;
const uint8_t LED = 6;
const uint8_t MOTOR_LEFT_DIR = 7;
const uint8_t MOTOR_RIGHT_DIR = 8;
const uint8_t MOTOR_LEFT_PWM = 9;
const uint8_t MOTOR_RIGHT_PWM = 10;
const uint8_t EMITTER_A = 11;
const uint8_t EMITTER_B = 12;
const uint8_t SENSOR_0 = A3;  // Cảm biến trước bên trái
const uint8_t SENSOR_1 = A2;  // Cảm biến trái
const uint8_t SENSOR_2 = A1;  // Cảm biến phải
const uint8_t SENSOR_3 = A0;  // Cảm biến trước bên phải
const int FUNCTION_PIN = A6;
const int BATTERY_VOLTS = A7;
volatile long leftEncoderCount = 0;
volatile long rightEncoderCount = 0;




const int SENSOR_FRONT_LEFT_THRESHOLD = 350;
const int SENSOR_FRONT_RIGHT_THRESHOLD = 350;
const int SENSOR_LEFT_THRESHOLD = 200;   //MATTUONG
const int SENSOR_RIGHT_THRESHOLD = 200;  //MATTUONG
const int SENSOR_LEFT_COTUONG = 320;
const int SENSOR_RIGHT_COTUONG = 320;

const unsigned long TURN_TIME_90_DEGREES = 118;   // Đơn vị: ms (thử nghiệm để xác định giá trị chính xác) quayvoi toc do 255
const unsigned long TURN_TIME_180_DEGREES = 229;  // Đơn vị: ms (thử nghiệm để xác định giá trị chính xác) quayvoi toc do 255
const unsigned long TURN_TIME_CELL = 258;         // chay tien toi giua o
const unsigned long TURN_TIME_45_DEGREES = 56;
const unsigned long TURN_TIME_15_DEGREES = 70;

// Tốc độ cơ bản
const int BASE_SPEED = 180;

// PID điều khiển
// const float KP = 0.38,  250K 250I = 0.0, KD = 0.025;
const float KP = 0.25, KI = 0.0, KD = 0.5;
const float SET_POINT = 350 ;

float error = 0, previousError = 0, integral = 0, derivative = 0;

// Hàm ngắt để xử lý encoder bên trái
void leftEncoderISR() {
  leftEncoderCount++;
}

// Hàm ngắt để xử lý encoder bên phải
void rightEncoderISR() {
  rightEncoderCount++;
}

// ====== RESET ENCODER ======
void resetEncoders() {
  noInterrupts();
  leftEncoderCount  = 0;
  rightEncoderCount = 0;
  interrupts();
}

// ====== ĐỌC ENCODER ======
long getLeftEncoder() {
  noInterrupts();
  long v = leftEncoderCount;
  interrupts();
  return v;
}

long getRightEncoder() {
  noInterrupts();
  long v = rightEncoderCount;
  interrupts();
  return v;
}

// ====== HÀM CHẠY ĐỦ 400 XUNG (2 BÁNH) ======
void turnRight90(int speed) {
  resetEncoders();

  // đặt chiều tiến
  digitalWrite(MOTOR_LEFT_DIR,  HIGH);
  digitalWrite(MOTOR_RIGHT_DIR, HIGH);

  // chạy motor
  analogWrite(MOTOR_LEFT_PWM,  constrain(speed, 0, 255));
  analogWrite(MOTOR_RIGHT_PWM, constrain(speed, 0, 255));

  // chờ đến khi CẢ HAI bánh đủ 400 xung
  while (true) {
    long l = getLeftEncoder();
    long r = getRightEncoder();

    if (l >= 20 && r >= 20) {
      break;
    }
  }

  // dừng cả hai motor
  analogWrite(MOTOR_LEFT_PWM,  0);
  analogWrite(MOTOR_RIGHT_PWM, 0);
}


// ====== HÀM CHẠY ĐỦ 400 XUNG (2 BÁNH) ======
void turn30(int speed) {
  resetEncoders();

  // đặt chiều tiến
  digitalWrite(MOTOR_LEFT_DIR,  LOW);
  digitalWrite(MOTOR_RIGHT_DIR, HIGH);

  // chạy motor
  analogWrite(MOTOR_LEFT_PWM,  constrain(speed, 0, 255));
  analogWrite(MOTOR_RIGHT_PWM, constrain(speed, 0, 255));

  // chờ đến khi CẢ HAI bánh đủ 400 xung
  while (true) {
    long l = getLeftEncoder();
    long r = getRightEncoder();

    if (l >= 30 && r >= 30) {
      break;
    }
  }

  // dừng cả hai motor
  analogWrite(MOTOR_LEFT_PWM,  0);
  analogWrite(MOTOR_RIGHT_PWM, 0);
}


// ====== HÀM CHẠY ĐỦ 400 XUNG (2 BÁNH) ======
void turnLeft90(int speed) {
  resetEncoders();

  // đặt chiều tiến
  digitalWrite(MOTOR_LEFT_DIR,  LOW);
  digitalWrite(MOTOR_RIGHT_DIR, LOW);

  // chạy motor
  analogWrite(MOTOR_LEFT_PWM,  constrain(speed, 0, 255));
  analogWrite(MOTOR_RIGHT_PWM, constrain(speed, 0, 255));

  // chờ đến khi CẢ HAI bánh đủ 400 xung
  while (true) {
    long l = getLeftEncoder();
    long r = getRightEncoder();

    if (l >= 20 && r >= 20) {
      break;
    }
  }

  
}

void turn180(int speed) {
  resetEncoders();

  // đặt chiều tiến
  digitalWrite(MOTOR_LEFT_DIR,  LOW);
  digitalWrite(MOTOR_RIGHT_DIR, LOW);

  // chạy motor
  analogWrite(MOTOR_LEFT_PWM,  constrain(speed, 0, 255));
  analogWrite(MOTOR_RIGHT_PWM, constrain(speed, 0, 255));

  // chờ đến khi CẢ HAI bánh đủ 400 xung
  while (true) {
    long l = getLeftEncoder();
    long r = getRightEncoder();

    if (l >= 200 && r >= 200) {
      break;
    }
  }

  // dừng cả hai motor
  analogWrite(MOTOR_LEFT_PWM,  0);
  analogWrite(MOTOR_RIGHT_PWM, 0);
}

bool isFunctionActivated = false;  // Trạng thái kích hoạt chương trình
// Hàm kiểm tra nút Function
void checkFunctionButton() {
  int functionValue = analogRead(FUNCTION_PIN);

  if (functionValue == 1023) {
    digitalWrite(LED, LOW);
    delay(2000);
    isFunctionActivated = true;  // Đánh dấu chương trình đã được kích hoạt
    Serial.println("Nút Function đã được kích hoạt. Chương trình bắt đầu.");
  } else {
    stopMotors();
    Serial.println("Chờ kích hoạt nút Function...");
    digitalWrite(LED, HIGH);
    delay(500);  // Tránh kiểm tra quá thường xuyên
  }
}



// Hàm bật mắt phát
void enableEmitters() {
  digitalWrite(EMITTER_A, HIGH);
  digitalWrite(EMITTER_B, HIGH);
}

// Hàm tắt mắt phát
void disableEmitters() {
  digitalWrite(EMITTER_A, LOW);
  digitalWrite(EMITTER_B, LOW);
}

// Hàm đọc cảm biến
int readSensor(uint8_t pin) {
  enableEmitters();
  delayMicroseconds(100);
  int value = analogRead(pin);
  disableEmitters();
  return value;
}

// Hàm thiết lập tốc độ động cơ
void setMotorSpeed(int leftSpeed, int rightSpeed) {
  // Động cơ trái
  digitalWrite(MOTOR_LEFT_DIR, leftSpeed > 0 ? LOW : HIGH);
  analogWrite(MOTOR_LEFT_PWM, constrain(abs(leftSpeed), 0, 255));

  // Động cơ phải
  digitalWrite(MOTOR_RIGHT_DIR, rightSpeed > 0 ? HIGH : LOW);
  analogWrite(MOTOR_RIGHT_PWM, constrain(abs(rightSpeed), 0, 255));
}

// Hàm dừng động cơ
void stopMotors() {
  analogWrite(MOTOR_LEFT_PWM, 0);
  analogWrite(MOTOR_RIGHT_PWM, 0);
}

// Hàm chạy động cơ đến số xung mục tiêu
void driveForEncoderPulses(int targetPulses) {
  // Reset bộ đếm encoder
  leftEncoderCount = 0;
  rightEncoderCount = 0;

  // Thiết lập tốc độ động cơ
  setMotorSpeed(120, 120);  // Chạy cả hai bánh với tốc độ 120

  // Chờ đến khi đạt targetPulses
  while (leftEncoderCount < targetPulses && rightEncoderCount < targetPulses) {
    // Giảm tốc độ khi gần đạt mục tiêu
    if (leftEncoderCount >= targetPulses - 10 || rightEncoderCount >= targetPulses - 10) {
      setMotorSpeed(80, 80);  // Giảm tốc độ xuống thấp hơn
    }

    Serial.print("Left Encoder: ");
    Serial.print(leftEncoderCount);
    Serial.print(" | Right Encoder: ");
    Serial.println(rightEncoderCount);
    delay(10);  // Đợi để giảm tải CPU
  }

  // Dừng động cơ sau khi đạt targetPulses
  stopMotors();
}



void moveBackward() {
  // Bánh trái lùi
  digitalWrite(MOTOR_LEFT_DIR, LOW);
  analogWrite(MOTOR_LEFT_PWM, 0);

  // Bánh phải tiến
  digitalWrite(MOTOR_RIGHT_DIR, LOW);
  analogWrite(MOTOR_RIGHT_PWM, 170);

  // Quay trong thời gian cố định
  delay(TURN_TIME_90_DEGREES);

  // Dừng động cơ
  stopMotors();
}






void turnGo(int speed) {
  resetEncoders();

  // đặt chiều tiến
  digitalWrite(MOTOR_LEFT_DIR,  LOW);
  digitalWrite(MOTOR_RIGHT_DIR, HIGH);

  // chạy motor
  analogWrite(MOTOR_LEFT_PWM,  constrain(speed, 0, 255));
  analogWrite(MOTOR_RIGHT_PWM, constrain(speed, 0, 255));

  // chờ đến khi CẢ HAI bánh đủ 400 xung
  while (true) {
    long l = getLeftEncoder();
    long r = getRightEncoder();

    if (l >= 200 && r >= 200) {
      break;
    }
  }

  // dừng cả hai motor
  analogWrite(MOTOR_LEFT_PWM,  0);
  analogWrite(MOTOR_RIGHT_PWM, 0);
}



// Tính toán điều chỉnh PID
int calculatePID(int sensorValue) {
  error = sensorValue - SET_POINT;
  integral += error;
  derivative = error - previousError;
  previousError = error;
  return KP * error + KI * integral + KD * derivative;
}

// Hàm điều khiển PID
void applyPIDControl(int sensorValue) {
  int pidOutput = calculatePID(sensorValue);

  // Tính toán tốc độ động cơ
  int leftSpeed = BASE_SPEED - pidOutput;
  int rightSpeed = BASE_SPEED + pidOutput;

  // Thiết lập tốc độ động cơ
  setMotorSpeed(leftSpeed, rightSpeed);

  // Debug
  Serial.print("Sensor Left: ");
  Serial.print(sensorValue);
  Serial.print(" | PID Output: ");
  Serial.print(pidOutput);
  Serial.print(" | Left Speed: ");
  Serial.print(leftSpeed);
  Serial.print(" | Right Speed: ");
  Serial.print(rightSpeed);
}

void setup() {
  // Cấu hình chân
  pinMode(MOTOR_LEFT_DIR, OUTPUT);
  pinMode(MOTOR_RIGHT_DIR, OUTPUT);
  pinMode(MOTOR_LEFT_PWM, OUTPUT);
  pinMode(MOTOR_RIGHT_PWM, OUTPUT);
  pinMode(SENSOR_0, INPUT);
  pinMode(SENSOR_1, INPUT);
  pinMode(SENSOR_2, INPUT);
  pinMode(SENSOR_3, INPUT);
  pinMode(EMITTER_A, OUTPUT);
  pinMode(EMITTER_B, OUTPUT);

  // Cấu hình chân encoder
  pinMode(ENCODER_LEFT_CLK, INPUT);
  pinMode(ENCODER_RIGHT_CLK, INPUT);

  // Thiết lập ngắt cho encoder
  attachInterrupt(digitalPinToInterrupt(ENCODER_LEFT_CLK), leftEncoderISR, RISING);
  attachInterrupt(digitalPinToInterrupt(ENCODER_RIGHT_CLK), rightEncoderISR, RISING);

  // Tắt mắt phát ban đầu
  disableEmitters();

  // Serial để debug
  Serial.begin(115200);
  delay(1000);
}

unsigned long lastSensorUpdateTime = 0;
int lastSensorFrontLeft = 0;
int lastSensorFrontRight = 0;
int lastSensorLeft = 0;
int lastSensorRight = 0;

//bamtrai
bool isPIDActive = true;  // Trạng thái của PID
void loop() {
  if (!isFunctionActivated) {
    checkFunctionButton();  // Kiểm tra nút Function
    return;                 // Thoát sớm nếu chưa kích hoạt
  }

  // Đọc cảm biến
  int sensorFrontLeft = readSensor(SENSOR_0);
  int sensorFrontRight = readSensor(SENSOR_3);
  int sensorLeft = readSensor(SENSOR_1);
  int sensorRight = readSensor(SENSOR_2);

  // // Kiểm tra sự thay đổi giá trị cảm biến trong 500ms
  // if (millis() - lastSensorUpdateTime > 500) {
  //   // Kiểm tra sự thay đổi không quá 30
  //   if (abs(sensorFrontLeft - lastSensorFrontLeft) <= 30 &&
  //       abs(sensorFrontRight - lastSensorFrontRight) <= 30 &&
  //       abs(sensorLeft - lastSensorLeft) <= 30 &&
  //       abs(sensorRight - lastSensorRight) <= 30) {
  //     // Nếu không có sự thay đổi lớn hơn 30, quay 45 độ
  //     Serial.println("Không có sự thay đổi lớn hơn 30 trong 500ms, quay 45 độ.");
  //     moveBackward();
  //   } else {
  //     // Cập nhật lại giá trị cảm biến và thời gian
  //     lastSensorFrontLeft = sensorFrontLeft;
  //     lastSensorFrontRight = sensorFrontRight;
  //     lastSensorLeft = sensorLeft;
  //     lastSensorRight = sensorRight;
  //     lastSensorUpdateTime = millis();
  //   }
  // }

  // Kiểm tra va chạm phía trước
  if (sensorFrontLeft > SENSOR_FRONT_LEFT_THRESHOLD && sensorFrontRight > SENSOR_FRONT_RIGHT_THRESHOLD) {
    stopMotors();
    Serial.println("Cảm biến trước vượt ngưỡng, robot dừng lại.");
    isPIDActive = false;  // Vô hiệu hóa PID khi xử lý va chạm
    delay(10);           // Tạm dừng để ổn định

    // Kiểm tra không gian bên để quay, ưu tiên rẽ trái nếu mất tường cả hai bên
    if (sensorLeft < SENSOR_LEFT_THRESHOLD && sensorRight < SENSOR_RIGHT_THRESHOLD) {
      Serial.println("Mất tường hai bên, ưu tiên rẽ trái.");
      turnRight90(120);
    } else if (sensorRight < SENSOR_RIGHT_THRESHOLD) {
      Serial.println("Tường bên phải nhỏ hơn ngưỡng, quay phải.");
      turnRight90(120);
    } else if (sensorLeft < SENSOR_LEFT_THRESHOLD) {
      Serial.println("Tường bên trái nhỏ hơn ngưỡng, quay trái.");
      turnRight90(120);
    } else {
      Serial.println("Phía trước và hai bên đều có tường, quay 180 độ.");
      turnRight90(120);
    }
    // Dừng tạm 500ms sau khi quay và tiếp tục chương trình
    delay(10);

    isPIDActive = true;  // Kích hoạt lại PID sau khi xử lý va chạm
  }
  // === XỬ LÝ MẤT TƯỜNG BÊN TRÁI (trước KHÔNG có tường) ===
if (sensorLeft < SENSOR_LEFT_THRESHOLD) {


  isPIDActive = false;
  integral = 0;
  previousError = 0;

  // đi thẳng bù để thân xe vượt khỏi tường
  turn30(120);

  
  isPIDActive = true;
}


  // Chỉ áp dụng điều khiển PID khi không có xung đột
  if (isPIDActive) {
    applyPIDControl(sensorRight);
  }

  // Giảm tải CPU
  delay(10);
}



