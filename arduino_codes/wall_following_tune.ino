// Wall Following Tuning Code for Micromouse
// This code helps tune the car to follow side walls accurately
// and stop at 8cm from front wall

// TB6612FNG Motor Driver Pins
#define AIN1 7
#define AIN2 6
#define PWMA 5
#define BIN1 4
#define BIN2 2
#define PWMB 3
#define STBY 8

// Ultrasonic Sensors
#define LEFT_TRIG 9
#define LEFT_ECHO 10
#define FRONT_TRIG A4
#define FRONT_ECHO A5
#define RIGHT_TRIG 11
#define RIGHT_ECHO 12

// Tuning Parameters - ADJUST THESE VALUES
#define BASE_SPEED 100          // Base motor speed (0-255)
#define TARGET_WALL_DISTANCE 9.5 // Target distance from side walls (cm)
#define FRONT_STOP_DISTANCE 8   // Stop distance from front wall (cm)
#define CORRECTION_SPEED 20     // Speed adjustment for corrections
#define MIN_WALL_DISTANCE 7     // Minimum safe distance from walls (cm)
#define MAX_WALL_DISTANCE 15    // Maximum distance to consider wall present (cm)

// Global Variables
long leftDist = 0;
long rightDist = 0;
long frontDist = 0;

void setup() {
  Serial.begin(9600);
  
  // Motor driver pins
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(PWMB, OUTPUT);
  pinMode(STBY, OUTPUT);
  
  // Enable motor driver
  digitalWrite(STBY, HIGH);
  
  // Ultrasonic sensor pins
  pinMode(LEFT_TRIG, OUTPUT);
  pinMode(LEFT_ECHO, INPUT);
  pinMode(FRONT_TRIG, OUTPUT);
  pinMode(FRONT_ECHO, INPUT);
  pinMode(RIGHT_TRIG, OUTPUT);
  pinMode(RIGHT_ECHO, INPUT);
  
  delay(2000); // Wait 2 seconds before starting
  Serial.println("=== Wall Following Tuning Mode ===");
  Serial.println("Car will follow walls and stop at 8cm from front wall");
  Serial.println();
}

void loop() {
  // Read all sensors
  leftDist = readDistance(LEFT_TRIG, LEFT_ECHO);
  frontDist = readDistance(FRONT_TRIG, FRONT_ECHO);
  rightDist = readDistance(RIGHT_TRIG, RIGHT_ECHO);
  
  // Print sensor readings
  printSensorData();
  
  // Check front wall - STOP at 8cm
  if (frontDist <= FRONT_STOP_DISTANCE && frontDist > 0) {
    stopMotors();
    Serial.println(">>> FRONT WALL DETECTED - STOPPED <<<");
    delay(5000); // Stop for 5 seconds to observe
    return;
  }
  
  // Wall following logic
  followWalls();
  
  delay(100); // Small delay for stability
}

// ========== WALL FOLLOWING LOGIC ==========
void followWalls() {
  bool leftWallPresent = (leftDist > 0 && leftDist < MAX_WALL_DISTANCE);
  bool rightWallPresent = (rightDist > 0 && rightDist < MAX_WALL_DISTANCE);
  
  int leftSpeed = BASE_SPEED;
  int rightSpeed = BASE_SPEED;
  
  // Case 1: Both walls present - maintain center position
  if (leftWallPresent && rightWallPresent) {
    Serial.print(" -> Mode: CENTER between walls | ");
    
    float centerError = leftDist - rightDist;
    
    if (centerError > 3) {
      // Too close to right wall, steer left
      Serial.print("Steer LEFT");
      leftSpeed = BASE_SPEED + CORRECTION_SPEED;
      rightSpeed = BASE_SPEED - CORRECTION_SPEED;
    }
    else if (centerError < -3) {
      // Too close to left wall, steer right
      Serial.print("Steer RIGHT");
      leftSpeed = BASE_SPEED - CORRECTION_SPEED;
      rightSpeed = BASE_SPEED + CORRECTION_SPEED;
    }
    else {
      // Centered - go straight
      Serial.print("STRAIGHT");
    }
  }
  
  // Case 2: Only left wall present - follow left wall
  else if (leftWallPresent) {
    Serial.print(" -> Mode: FOLLOW LEFT wall | ");
    
    if (leftDist < MIN_WALL_DISTANCE) {
      // Too close to left wall, steer right
      Serial.print("Too close - Steer RIGHT");
      leftSpeed = BASE_SPEED - CORRECTION_SPEED;
      rightSpeed = BASE_SPEED + CORRECTION_SPEED;
    }
    else if (leftDist > TARGET_WALL_DISTANCE + 3) {
      // Too far from left wall, steer left
      Serial.print("Too far - Steer LEFT");
      leftSpeed = BASE_SPEED + CORRECTION_SPEED;
      rightSpeed = BASE_SPEED - CORRECTION_SPEED;
    }
    else {
      // Good distance - go straight
      Serial.print("Good distance - STRAIGHT");
    }
  }
  
  // Case 3: Only right wall present - follow right wall
  else if (rightWallPresent) {
    Serial.print(" -> Mode: FOLLOW RIGHT wall | ");
    
    if (rightDist < MIN_WALL_DISTANCE) {
      // Too close to right wall, steer left
      Serial.print("Too close - Steer LEFT");
      leftSpeed = BASE_SPEED + CORRECTION_SPEED;
      rightSpeed = BASE_SPEED - CORRECTION_SPEED;
    }
    else if (rightDist > TARGET_WALL_DISTANCE + 3) {
      // Too far from right wall, steer right
      Serial.print("Too far - Steer RIGHT");
      leftSpeed = BASE_SPEED - CORRECTION_SPEED;
      rightSpeed = BASE_SPEED + CORRECTION_SPEED;
    }
    else {
      // Good distance - go straight
      Serial.print("Good distance - STRAIGHT");
    }
  }
  
  // Case 4: No walls detected - move straight
  else {
    Serial.print(" -> Mode: NO WALLS - STRAIGHT");
  }
  
  Serial.println();
  
  // Apply motor speeds
  setMotorSpeed(leftSpeed, rightSpeed);
}

// ========== MOTOR CONTROL ==========
void setMotorSpeed(int leftSpeed, int rightSpeed) {
  // Constrain speeds to valid range
  leftSpeed = constrain(leftSpeed, 0, 255);
  rightSpeed = constrain(rightSpeed, 0, 255);
  
  // Left motor (Motor A) - Forward
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, leftSpeed);
  
  // Right motor (Motor B) - Forward
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMB, rightSpeed);
}

void stopMotors() {
  analogWrite(PWMA, 0);
  analogWrite(PWMB, 0);
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);
  delay(100);
}

// ========== ULTRASONIC SENSOR ==========
long readDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(3);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH, 20000); // 20ms timeout
  
  if (duration == 0) {
    return 999; // No obstacle detected
  }
  
  long distance = duration * 0.034 / 2;
  return distance;
}

// ========== DISPLAY ==========
void printSensorData() {
  Serial.print("L: ");
  if (leftDist < 100) Serial.print(" ");
  if (leftDist < 10) Serial.print(" ");
  Serial.print(leftDist);
  Serial.print("cm | F: ");
  if (frontDist < 100) Serial.print(" ");
  if (frontDist < 10) Serial.print(" ");
  Serial.print(frontDist);
  Serial.print("cm | R: ");
  if (rightDist < 100) Serial.print(" ");
  if (rightDist < 10) Serial.print(" ");
  Serial.print(rightDist);
  Serial.print("cm");
}
