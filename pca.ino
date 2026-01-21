//==============================================================
// 2. PCA9685 제어 함수
//==============================================================

// 각도 → 펄스 변환
uint16_t angleToPulse(int angle) {
  angle = constrain(angle, 0, 180);
  return map(angle, 0, 180, SERVOMIN, SERVOMAX);
}

// 모든 서보 초기화
void setAllServosAngle(int angle) {
  angle = constrain(angle, 0, 180);
  for (int i = 0; i < NUM_SERVOS; i++) {
    pwm.setPWM(i, 0, angleToPulse(angle));
  }
}

// Non-blocking 보행 업데이트
void updateMove() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    Serial.print("Command: ");
    Serial.print(moveCommand);
    Serial.print("  | WalkState: ");
    Serial.println(walkState);

    switch (moveCommand) {

      case 1:  // Forward
        switch (walkState) {
          case 1:  // 1단계: 1,5,9번 서보 (다리 올림)
            pwm.setPWM(1, 0, angleToPulse(l2 - h));
            pwm.setPWM(5, 0, angleToPulse(l2 - h));
            pwm.setPWM(9, 0, angleToPulse(l2 - h));
            break;
          case 2:  // 2단계: 수평 서보 이동
            pwm.setPWM(0, 0, angleToPulse(l1 - s));
            pwm.setPWM(4, 0, angleToPulse(l1 + s));
            pwm.setPWM(8, 0, angleToPulse(l1 + s));
            pwm.setPWM(2, 0, angleToPulse(l1 + s));
            pwm.setPWM(6, 0, angleToPulse(l1 - s));
            pwm.setPWM(10, 0, angleToPulse(l1 - s));
            break;
          case 3:  // 3단계: 1,5,9번 서보 (다리 내림)
            pwm.setPWM(1, 0, angleToPulse(l2));
            pwm.setPWM(5, 0, angleToPulse(l2));
            pwm.setPWM(9, 0, angleToPulse(l2));
            break;
          case 4:  // 4단계: 3,7,11번 서보 (다른 다리 올림)
            pwm.setPWM(3, 0, angleToPulse(l2 - h));
            pwm.setPWM(7, 0, angleToPulse(l2 - h));
            pwm.setPWM(11, 0, angleToPulse(l2 - h));
            break;
          case 5:  // 5단계: 수평 서보 이동(반대 방향)
            pwm.setPWM(2, 0, angleToPulse(l1 - s));
            pwm.setPWM(6, 0, angleToPulse(l1 + s));
            pwm.setPWM(10, 0, angleToPulse(l1 + s));
            pwm.setPWM(0, 0, angleToPulse(l1 + s));
            pwm.setPWM(4, 0, angleToPulse(l1 - s));
            pwm.setPWM(8, 0, angleToPulse(l1 - s));
            break;
          case 6:  // 6단계: 3,7,11번 서보 내림
            pwm.setPWM(3, 0, angleToPulse(l2));
            pwm.setPWM(7, 0, angleToPulse(l2));
            pwm.setPWM(11, 0, angleToPulse(l2));
            break;
        }
        walkState = (walkState % 6) + 1;
        break;

      case 2:  // Backward
        switch (walkState) {
          case 1:  // 1단계: Tripod A (1,5,9번) 들어 올림
            pwm.setPWM(1, 0, angleToPulse(l2 - h));
            pwm.setPWM(5, 0, angleToPulse(l2 - h));
            pwm.setPWM(9, 0, angleToPulse(l2 - h));
            break;

          case 2:  // 2단계: Tripod A 뒤로 이동
            pwm.setPWM(0, 0, angleToPulse(l1 + s));
            pwm.setPWM(4, 0, angleToPulse(l1 - s));
            pwm.setPWM(8, 0, angleToPulse(l1 - s));

            pwm.setPWM(2, 0, angleToPulse(l1 - s));
            pwm.setPWM(6, 0, angleToPulse(l1 + s));
            pwm.setPWM(10, 0, angleToPulse(l1 + s));
            break;

          case 3:  // 3단계: Tripod A 내림
            pwm.setPWM(1, 0, angleToPulse(l2));
            pwm.setPWM(5, 0, angleToPulse(l2));
            pwm.setPWM(9, 0, angleToPulse(l2));
            break;

          case 4:  // 4단계: Tripod B (3,7,11번) 들어 올림
            pwm.setPWM(3, 0, angleToPulse(l2 - h));
            pwm.setPWM(7, 0, angleToPulse(l2 - h));
            pwm.setPWM(11, 0, angleToPulse(l2 - h));
            break;

          case 5:  // 5단계: Tripod B 뒤로 이동
            pwm.setPWM(2, 0, angleToPulse(l1 + s));
            pwm.setPWM(6, 0, angleToPulse(l1 - s));
            pwm.setPWM(10, 0, angleToPulse(l1 - s));

            pwm.setPWM(0, 0, angleToPulse(l1 - s));
            pwm.setPWM(4, 0, angleToPulse(l1 + s));
            pwm.setPWM(8, 0, angleToPulse(l1 + s));
            break;

          case 6:  // 6단계: Tripod B 내림
            pwm.setPWM(3, 0, angleToPulse(l2));
            pwm.setPWM(7, 0, angleToPulse(l2));
            pwm.setPWM(11, 0, angleToPulse(l2));
            break;
        }
        walkState = (walkState % 6) + 1;
        break;

      case 3:  // Left
        switch (walkState) {
          pwm.setPWM(0, 0, angleToPulse(l1));
          pwm.setPWM(1, 0, angleToPulse(l2 + h));

          pwm.setPWM(6, 0, angleToPulse(l1));
          pwm.setPWM(7, 0, angleToPulse(l2 + h));

          break;
          case 2:
            pwm.setPWM(0, 0, angleToPulse(l1 - s));
            pwm.setPWM(1, 0, angleToPulse(l2));

            pwm.setPWM(6, 0, angleToPulse(l1 - s));
            pwm.setPWM(7, 0, angleToPulse(l2));
            break;
          case 3:
            pwm.setPWM(2, 0, angleToPulse(l1));
            pwm.setPWM(3, 0, angleToPulse(l2 + h));

            pwm.setPWM(8, 0, angleToPulse(l1));
            pwm.setPWM(9, 0, angleToPulse(l2 + h));
            break;
          case 4:
            pwm.setPWM(2, 0, angleToPulse(l1 - s));
            pwm.setPWM(3, 0, angleToPulse(l2));

            pwm.setPWM(8, 0, angleToPulse(l1 - s));
            pwm.setPWM(9, 0, angleToPulse(l2));
            break;
          case 5:
            pwm.setPWM(4, 0, angleToPulse(l1));
            pwm.setPWM(5, 0, angleToPulse(l2 + h));

            pwm.setPWM(10, 0, angleToPulse(l1));
            pwm.setPWM(11, 0, angleToPulse(l2 + h));
            break;
          case 6:
            pwm.setPWM(4, 0, angleToPulse(l1 - s));
            pwm.setPWM(5, 0, angleToPulse(l2));

            pwm.setPWM(10, 0, angleToPulse(l1 - s));
            pwm.setPWM(11, 0, angleToPulse(l2));
            break;
          case 7:
            for (int i = 0; i < 12; i++) {
              if (i % 2 != 0) {
                pwm.setPWM(i, 0, angleToPulse(l2));
              } else {
                pwm.setPWM(i, 0, angleToPulse(l1));
              }
            }
            break;
        }
        walkState = (walkState % 7) + 1;
        break;

      case 4:  // Right
        switch (walkState) {
          case 1:
            pwm.setPWM(0, 0, angleToPulse(l1));
            pwm.setPWM(1, 0, angleToPulse(l2 + h));

            pwm.setPWM(6, 0, angleToPulse(l1));
            pwm.setPWM(7, 0, angleToPulse(l2 + h));

            break;
          case 2:
            pwm.setPWM(0, 0, angleToPulse(l1 - s));
            pwm.setPWM(1, 0, angleToPulse(l2));

            pwm.setPWM(6, 0, angleToPulse(l1 - s));
            pwm.setPWM(7, 0, angleToPulse(l2));
            break;
          case 3:
            pwm.setPWM(2, 0, angleToPulse(l1));
            pwm.setPWM(3, 0, angleToPulse(l2 + h));

            pwm.setPWM(8, 0, angleToPulse(l1));
            pwm.setPWM(9, 0, angleToPulse(l2 + h));
            break;
          case 4:
            pwm.setPWM(2, 0, angleToPulse(l1 - s));
            pwm.setPWM(3, 0, angleToPulse(l2));

            pwm.setPWM(8, 0, angleToPulse(l1 - s));
            pwm.setPWM(9, 0, angleToPulse(l2));
            break;
          case 5:
            pwm.setPWM(4, 0, angleToPulse(l1));
            pwm.setPWM(5, 0, angleToPulse(l2 + h));

            pwm.setPWM(10, 0, angleToPulse(l1));
            pwm.setPWM(11, 0, angleToPulse(l2 + h));
            break;
          case 6:
            pwm.setPWM(4, 0, angleToPulse(l1 - s));
            pwm.setPWM(5, 0, angleToPulse(l2));

            pwm.setPWM(10, 0, angleToPulse(l1 - s));
            pwm.setPWM(11, 0, angleToPulse(l2));
            break;
          case 7:
            for (int i = 0; i < 12; i++) {
              if (i % 2 != 0) {
                pwm.setPWM(i, 0, angleToPulse(l2));
              } else {
                pwm.setPWM(i, 0, angleToPulse(l1));
              }
            }
            break;
        }
        walkState = (walkState % 7) + 1;
        break;

      case 5:  // Roll Forward
        switch (walkState) {
            // ===== # 5 =====
          case 1:
            pwm.setPWM(8, 0, angleToPulse(m + t1));
            pwm.setPWM(9, 0, angleToPulse(p + t));
            pwm.setPWM(2, 0, angleToPulse(m + t1));
            pwm.setPWM(3, 0, angleToPulse(p + t));

            pwm.setPWM(6, 0, angleToPulse(m));
            pwm.setPWM(7, 0, angleToPulse(p));
            pwm.setPWM(4, 0, angleToPulse(m));
            pwm.setPWM(5, 0, angleToPulse(p));

            break;

          // ===== # 3 =====
          case 2:
            pwm.setPWM(4, 0, angleToPulse(m + t1));
            pwm.setPWM(5, 0, angleToPulse(p + t));
            pwm.setPWM(6, 0, angleToPulse(m + t1));
            pwm.setPWM(7, 0, angleToPulse(p + t));

            pwm.setPWM(10, 0, angleToPulse(m));
            pwm.setPWM(11, 0, angleToPulse(p));
            pwm.setPWM(0, 0, angleToPulse(m));
            pwm.setPWM(1, 0, angleToPulse(p));

            break;

          // ===== # 1 =====
          case 3:
            pwm.setPWM(0, 0, angleToPulse(m + t1));
            pwm.setPWM(1, 0, angleToPulse(p + t));
            pwm.setPWM(10, 0, angleToPulse(m + t1));
            pwm.setPWM(11, 0, angleToPulse(p + t));

            pwm.setPWM(2, 0, angleToPulse(m));
            pwm.setPWM(3, 0, angleToPulse(p));
            pwm.setPWM(8, 0, angleToPulse(m));
            pwm.setPWM(9, 0, angleToPulse(p));

            break;
        }
        walkState = (walkState % 3) + 1;
        break;

      case 6:  // Roll Backward
        switch (walkState) {
          // ===== # 1 =====
          case 1:
            pwm.setPWM(0, 0, angleToPulse(m + t1));
            pwm.setPWM(1, 0, angleToPulse(p + t));
            pwm.setPWM(10, 0, angleToPulse(m + t1));
            pwm.setPWM(11, 0, angleToPulse(p + t));

            pwm.setPWM(2, 0, angleToPulse(m));
            pwm.setPWM(3, 0, angleToPulse(p));
            pwm.setPWM(8, 0, angleToPulse(m));
            pwm.setPWM(9, 0, angleToPulse(p));

            break;

          // ===== # 3 =====
          case 2:
            pwm.setPWM(4, 0, angleToPulse(m + t1));
            pwm.setPWM(5, 0, angleToPulse(p + t));
            pwm.setPWM(6, 0, angleToPulse(m + t1));
            pwm.setPWM(7, 0, angleToPulse(p + t));

            pwm.setPWM(10, 0, angleToPulse(m));
            pwm.setPWM(11, 0, angleToPulse(p));
            pwm.setPWM(0, 0, angleToPulse(m));
            pwm.setPWM(1, 0, angleToPulse(p));

            break;

          // ===== # 5 =====
          case 3:
            pwm.setPWM(8, 0, angleToPulse(m + t1));
            pwm.setPWM(9, 0, angleToPulse(p + t));
            pwm.setPWM(2, 0, angleToPulse(m + t1));
            pwm.setPWM(3, 0, angleToPulse(p + t));

            pwm.setPWM(6, 0, angleToPulse(m));
            pwm.setPWM(7, 0, angleToPulse(p));
            pwm.setPWM(4, 0, angleToPulse(m));
            pwm.setPWM(5, 0, angleToPulse(p));

            break;
        }
        walkState = (walkState % 3) + 1;
        break;

      case 7:
        break;

      case 8:
        break;

      case 9:
        break;

      case 0:  // STOP
        walkState = 0;
        break;
    }
  }
}