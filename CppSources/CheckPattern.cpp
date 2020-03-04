#include <cmath>
#include <vector>
#include <iostream>
#include <fstream>
#define TRIGGER 0.8f
#define INPUT_N 12 //bias compreso
#define HIDDEN_N 18 //bias compreso
#define WEIGHTS0_FILE "Weights/weights0.dat"
#define WEIGHTS1_FILE "Weights/weights1.dat"
using namespace std;


float weights0[INPUT_N][HIDDEN_N];
float weights1[HIDDEN_N];
float outH[HIDDEN_N];
float netH[HIDDEN_N];
float netOut;
float outOut;
ifstream sourceFile;
string inputFile;
vector<float> input;
bool isFileFinished = false;
bool isInputFilled = false;
int recognised = 0;
int notRecognised = 0;

float activation(float n){
  return 1.0f / (1.0f + (float) exp(n * (-1)));;
}

void loadWeights(){
  ifstream weightsFile;
  if (ifstream(WEIGHTS0_FILE)){
    weightsFile.open(WEIGHTS0_FILE);
    for (int i = 0; i < INPUT_N; i++)
      for (int j = 0; j < HIDDEN_N - 1; j++)
        weightsFile >> weights0[i][j];
    weightsFile.close();
  }
  else
    for (int i = 0; i < INPUT_N; i++)
      for (int j = 0; j < HIDDEN_N; j++)
        weights0[i][j] = rand() / (RAND_MAX + 1.0f);
  if (ifstream(WEIGHTS1_FILE)) {
    weightsFile.open(WEIGHTS1_FILE);
    for (int i = 0; i < HIDDEN_N; i++){
      weightsFile >> weights1[i];
    }
  }
  else
    for (int i = 0; i < HIDDEN_N; i++)
      weights1[i] = rand() / (RAND_MAX + 1.0f);
  weightsFile.close();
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

void updateInput(){
  float temp, temp2;
  if (sourceFile >> temp >> temp2){
    input.erase(input.begin());
    input.push_back(temp);
  }
  else
    isFileFinished = true;
}

void checkInputFilling(){
  if(input.size() == INPUT_N)
    isInputFilled = true;
}

void initializeInput(){
  sourceFile.open(inputFile);
  input.push_back(0.0f);
  for (int i = 0; i < INPUT_N - 1; i++) {
    float toAppend, temp2;
    sourceFile >> toAppend >> temp2;
    input.push_back(toAppend);
  }
  input[INPUT_N - 1] = 1.0f;
}

void loop(){
  updateInput();
  if (!isInputFilled){
    checkInputFilling();
  }
  else{
    calcValues();
    if (outOut > TRIGGER)
      recognised++;
    else
      notRecognised++;
  }
}

int main(int argc, char** argv) {
  inputFile = argv[1];
  loadWeights();
  initializeInput();
  while (!isFileFinished)
    loop();
  cout << "recognised " << recognised << "\t notRecognised " << notRecognised << endl;
  sourceFile.close();
  return 0;
}
