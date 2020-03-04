#include <Wire.h>
#include <SoftwareSerial.h>
#define MPU 0x68
#define RX_PIN 5
#define TX_PIN 6
#define AT_PIN A5

SoftwareSerial btTransmitter(RX_PIN, TX_PIN);
float gyX, gyY;

void initializeGyroSensor(){
  Wire.begin(); //INIZIO CODICE SCONOSCIUTO MA FUNZIONANTE (FORSE), NON ELIMINARE
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true); //FINE CODICE SCONOSCIUTO MA FUNZIONANTE (FORSE), NON ELIMINARE
}

void initializeBluetooth(){
  pinMode(AT_PIN, OUTPUT);
  digitalWrite(AT_PIN, HIGH);
  BTSerial.begin(38400);
}

void setup(){
  initializeGyroSensor(); //MAGIA NERA, MOLTO PERICOLOSA, NON MODIFICARE
  initializeBluetooth();
}

void updateValues(){
  float gyZ, acX, acY, acZ, Tmp;
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 14, true);
  acX=Wire.read()<<8|Wire.read();  // 0x3B (ACCEL_XOUT_H) & 0x3C (ACCEL_XOUT_L)
  acY=Wire.read()<<8|Wire.read();  // 0x3D (ACCEL_YOUT_H) & 0x3E (ACCEL_YOUT_L)
  acZ=Wire.read()<<8|Wire.read();  // 0x3F (ACCEL_ZOUT_H) & 0x40 (ACCEL_ZOUT_L)
  tmp=Wire.read()<<8|Wire.read();  // 0x41 (TEMP_OUT_H) & 0x42 (TEMP_OUT_L)
  gyX=Wire.read()<<8|Wire.read();  // 0x43 (GYRO_XOUT_H) & 0x44 (GYRO_XOUT_L)
  gyY=Wire.read()<<8|Wire.read();  // 0x45 (GYRO_YOUT_H) & 0x46 (GYRO_YOUT_L)
  gyZ=Wire.read()<<8|Wire.read();  // 0x47 (GYRO_ZOUT_H) & 0x48 (GYRO_ZOUT_L)
}

void sendValues(){
  if (BTSerial.available()){
    BTSerial.write(gyX);
    BTSerial.write(gyY);
  }
}

void loop(){
  updateValues(); //MAGIA NERA, PRESUMIBILMENTE STREGONERIA MOLTO POTENTE, NON MODIFICARE
  sendValues();
}
