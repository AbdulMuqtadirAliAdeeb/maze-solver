// Left-hand-rule maze solver: Arduino Uno, 3 digital IR sensors, L298N driver.
const int IR_L = 2, IR_F = 3, IR_R = 4;          // LOW = wall detected
const int ENA = 5, IN1 = 7, IN2 = 8, IN3 = 9, IN4 = 10, ENB = 6;
const int SPEED = 150, TURN_MS = 400, STEP_MS = 250;
const int EXIT_STEPS = 3;                        // open on all sides this many times = out
int openCount = 0;

void drive(int left, int right) {                 // sign = direction
  digitalWrite(IN1, left > 0);  digitalWrite(IN2, left < 0);
  digitalWrite(IN3, right > 0); digitalWrite(IN4, right < 0);
  analogWrite(ENA, abs(left));  analogWrite(ENB, abs(right));
}

void move(int left, int right, int ms) {
  drive(left, right); delay(ms);
  drive(0, 0); delay(100);
}

bool wall(int pin) { return digitalRead(pin) == LOW; }

void setup() {
  const int in[] = {IR_L, IR_F, IR_R}, out[] = {ENA, IN1, IN2, IN3, IN4, ENB};
  for (int p : in) pinMode(p, INPUT);
  for (int p : out) pinMode(p, OUTPUT);
}

void loop() {
  if (openCount >= EXIT_STEPS) return;            // finished, press reset to run again
  bool allOpen = !wall(IR_L) && !wall(IR_F) && !wall(IR_R);
  openCount = allOpen ? openCount + 1 : 0;
  if (openCount >= EXIT_STEPS) return;

  if (!wall(IR_L)) {                              // prefer left
    move(-SPEED, SPEED, TURN_MS);
    move(SPEED, SPEED, STEP_MS);
  } else if (!wall(IR_F)) {
    move(SPEED, SPEED, STEP_MS);
  } else if (!wall(IR_R)) {
    move(SPEED, -SPEED, TURN_MS);
  } else {
    move(SPEED, -SPEED, 2 * TURN_MS);             // dead end
  }
}
