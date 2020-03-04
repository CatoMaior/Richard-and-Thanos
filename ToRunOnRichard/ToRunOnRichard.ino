const float toLoadWeights0 = {0.717778, 0.272531, 0.67157, 0.658072, 0.787956, 0.0454533, 0.0986625, 0.691395, -0.297525, 0.380611, 0.314194, 0.531515, 0.0585657, 0.435524, 0.352967, 0.828299, 0.525695, 0.0212814, 0.499379, -0.0959854, 0.101498, 0.0115825, 0.659748, -0.0800204, 0.334116, -0.43987, -0.0639522, 0.833707, 0.123699, 0.214563, 0.771634, -0.0177835, 0.208294, 0.528127, 0.374911, 0.867974, 0.180767, 0.627622, 0.39348, 0.626677, 0.161963, 0.823882, -0.279101, 0.184184, 0.608556, 0.825874, -0.22623, 0.872899, -0.170223, -0.00208598, 0.0793709, 0.774266, 0.230884, -0.0411547, -0.132817, 0.313432, -0.0863334, 0.00292053, 0.885872, 0.344791, 0.688943, -0.027425, 0.446192, 0.083684, 0.6534, -0.248814, 0.583291, 0.416766, 0.31445, 0.788643, 0.834999, 0.567985, 0.124754, 0.585878, 0.409503, 0.223314, 0.129619, 0.00504409, 0.0859469, 0.780774, 0.537887, 0.156743, -0.525891, 0.812154, 0.231567, 0.823681, 0.386774, 0.568078, 0.701051, 0.276602, 0.758784, 0.171216, 0.640476, 0.115317, 0.74873, 0.114568, 0.103395, 0.642746, 0.700042, -0.603368, 0.798539, 0.521284, 0.472938, 0.070882, 0.70511, 0.137048, 0.291958, 0.038999, -0.0299194, 0.0995478, -0.0282838, 0.250477, -0.194497, 0.79757, -0.229401, -0.084679, -0.259858, 0.679175, 0.869485, 0.527281, 0.177627, 0.673016, 0.196266, 0.147026, 0.0424052, 0.380404, 0.0679118, -0.432496, 0.561803, -0.233115, 0.679544, -0.171749, 0.537385, -0.668849, 0.867129, -0.0626206, 0.0182723, 0.0319054, 0.721512, 0.561698, 0.519784, 0.783905, 0.445241, 0.584157, -0.491425, -0.0425447, 0.183076, -0.0432086, -0.258436, -0.00529019, -0.267469, 0.728483, 0.463287, -0.104849, -0.0518314, 0.919267, 0.0193515, 0.765423, -0.0676279, 0.812727, -0.125255, 0.277613, -0.110188, -0.315779, 0.803193, 0.280695, -0.0327036, -0.565979, 0.296352, 0.811477, 0.202099, 0.364796, 0.493627, 0.271104, 0.568313, -0.0916923, 0.34459, 0.591472, -0.283189, 0.826942, 0.284386, 0.755214, 0.4524, 0.423186, -0.68192, 0.657038, 0.731776, 0.735731, 0.66688, 0.907941, 0.583683, 0.794555, 0.817228, 0.492339, 0.352044, -0.399319, 0.684465, 0.615248, -0.0372907, 0.375173, 0.0655104, -0.0672196, 0.146823, 0.608713, 0.0};
const float weights1 = {-0.755498, -0.934465, -0.852997, -0.494595, -0.835762, -0.51282, -0.7483, -0.0922265, -1.91073, -0.603329, -0.738945, -0.864435, -0.970196, -0.565757, -3.61345, -0.463165, -0.645772, 0.847684, 0.0};
#include <cmath>
#include <vector>
#include <Wire.h>
#include <SoftwareSerial.h>
#define TRIGGER 0.8f
#define INPUT_N 12 //bias compreso
#define HIDDEN_N 18 //bias compreso
#define K 0.5f
#define MAX_FRONTAL_SPEED 200
#define MAX_LATERAL_SPEED 200
#define FORWARDS 1
#define BACKWARDS -1
#define CONSTANT_SPEED 180
#define RIGHT_MOTOR_POWER 5
#define LEFT_MOTOR_POWER 6
#define RIGHT_MOTOR_A_PIN 9
#define RIGHT_MOTOR_B_PIN 10
#define LEFT_MOTOR_A_PIN 11
#define LEFT_MOTOR_B_PIN 12
#define RX_PIN 0
#define TX_PIN 1
#define AT_PIN 3

class Motor{
  private:
    int aMotorPin, bMotorPin, motorPowerPin, motorDirection;
    void switchDirection(){
      if(motorDirection == BACKWARDS){
        digitalWrite(aMotorPin, HIGH);
        digitalWrite(bMotorPin, LOW);
        motorDirection = FORWARDS;
      }
      else{
        digitalWrite(aMotorPin, LOW);
        digitalWrite(bMotorPin, HIGH);
      motorDirection = BACKWARDS;
      }
    }

  public:
    Motor(int pin1, int pin2, int powerPin){
      aMotorPin = pin1;
      bMotorPin = pin2;
      motorPowerPin = powerPin;
      pinMode(aMotorPin, OUTPUT);
      pinMode(bMotorPin, OUTPUT);
      pinMode(motorPowerPin, OUTPUT);
    }

    void turnOn(int direction){
      motorDirection = direction;
      if(direction == 1){
        digitalWrite(aMotorPin, HIGH);
        digitalWrite(bMotorPin, LOW);
      }
      else{
        digitalWrite(aMotorPin, LOW);
        digitalWrite(bMotorPin, HIGH);
      }
    }

    void turnOff(){
      digitalWrite(aMotorPin, LOW);
      digitalWrite(bMotorPin, LOW);
    }

    void updateSpeed(int speed){
      if(speed < 0){
        switchDirection();
        analogWrite(motorPowerPin, speed * (-1));
      }
      else{
        analogWrite(motorPowerPin, speed * (-1));
      }
    }
};

float weights0[INPUT_N][HIDDEN_N];
float outH[HIDDEN_N];
float netH[HIDDEN_N];
float netOut;
float outOut;
float gyX;
float gyY;
int lateralSpeed = 0;
int frontalSpeed = 0;
vector<float> input;
bool isInputFilled = false;
bool isProceeding = false;
Motor rightMotor(RIGHT_MOTOR_A_PIN, RIGHT_MOTOR_B_PIN, RIGHT_MOTOR_POWER);
Motor leftMotor(LEFT_MOTOR_A_PIN, LEFT_MOTOR_B_PIN, LEFT_MOTOR_POWER);
SoftwareSerial btTransmitter(RX_PIN, TX_PIN);

float activation(float n){
  return 1.0f / (1.0f + (float) exp(n * (-1)));;
}

void calcValues(){
  for (int i = 0; i < HIDDEN_N; i++) {
    netH[i] = 0.0f;
    for (int j = 0; j < INPUT_N; j++)
      netH[i] += input[j] * weights0[j][i];
    outH[i] = activation(netH[i]);
  }
  outH[HIDDEN_N] = 1.0f;
  netOut = 0.0f;
  for (int i = 0; i < HIDDEN_N; i++){
    netOut += (outH[i] * weights1[i]);
  }
  outOut = activation(netOut);
}

void getNewInput(){
  if BTSerial.available(){
    gyX = BTSerial.read();
    gyY = BTSerial.read();
  }
}

void updateInput(){
  getNewInput();
  if (isInputFilled){
    input.erase(input.begin());
    input.erase(input.end());
    input.push_back(gyX);
    input.push_back(1.0f);
  }
  else
    input.push_back(acX);
}

void checkInputFilling(){
  if(input.size() == INPUT_N - 1)
    isInputFilled = true;
}

void switchProceeding(){
  if (isProceeding)
    isProceeding = false;
  else
    isProceeding = true;
}

void loadWeights0(){
  int k = 0;
  for (int i = 0; i < INPUT_N; i++)
    for (int j = 0; j < HIDDEN_N - 1; j++)
      weights0[i][j] = toLoadWeights0[k++];
}

void initializeBluetooth(){
  pinMode(AT_PIN, OUTPUT);
  digitalWrite(AT_PIN, HIGH);
  BTSerial.begin(38400);
}

void setup(){
  loadWeights0();
  initializeBluetooth();
  rightMotor.turnOn(FORWARDS);
  leftMotor.turnOn(FORWARDS);
}

void loop(){
  checkInputFilling();
  updateInput();
  if (!isInputFilled){
    checkInputFilling();
  }
  else{
    calcValues();
    if (outOut > TRIGGER)
      switchProceeding();
  }
  if (isProceeding) {
    rightMotor.updateSpeed(CONSTANT_SPEED);
    leftMotor.updateSpeed(CONSTANT_SPEED);
  }
  else{
    float newFrontalSpeed = frontalSpeed + K * gyX;
    float newLateralSpeed = lateralSpeed + K * gyY;
    if (abs(newFrontalSpeed) < MAX_FRONTAL_SPEED)
      frontalSpeed = newFrontalSpeed;
    if (abs(newLateralSpeed) < MAX_LATERAL_SPEED)
      lateralSpeed = newLateralSpeed;
    forRightMotor = map(frontalSpeed + lateralSpeed, -1 * MAX_FRONTAL_SPEED, MAX_FRONTAL_SPEED, 0, 255);
    forLeftMotor = map(frontalSpeed - lateralSpeed, -1 * MAX_FRONTAL_SPEED, MAX_FRONTAL_SPEED, 0, 255);
    rightMotor.updateSpeed(forRightMotor);
    leftMotor.updateSpeed(forLeftMotor);
  }
}
