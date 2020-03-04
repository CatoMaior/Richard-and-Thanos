#include <cmath>
#include <vector>
#include <iostream>
#include <fstream>
#define INPUT_N 12 //bias compreso
#define HIDDEN_N 18 //bias compreso
#define LEARNING_RATE 0.5f
#define WEIGHTS0_FILE "Weights/weights0.dat"
#define WEIGHTS1_FILE "Weights/weights1.dat"
using namespace std;

float weights0[INPUT_N][HIDDEN_N];
float weights1[HIDDEN_N];
float outH[HIDDEN_N];
float netH[HIDDEN_N];
float netOut;
float outOut;
float target;
string inputFile;
ifstream sourceFile;
vector<float> input;
bool isFileFinished = false;
bool isInputFilled = false;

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

float activation(float n){
  return 1.0f / (1.0f + (float) exp(n * (-1)));;
}

void calcValues(){
  for (int i = 0; i < HIDDEN_N - 1; i++) {
    netH[i] = 0.0f;
    for (int j = 0; j < INPUT_N; j++)
      netH[i] -= input[j] * weights0[j][i];
    outH[i] = activation(netH[i]);
  }
  outH[HIDDEN_N] = 1.0f;
  netOut = 0.0f;
  for (int i = 0; i < HIDDEN_N; i++){
    netOut += (outH[i] * weights1[i]);
  }
  outOut = activation(netOut);
}

void train(float target){
  if (!isFileFinished){
    float delta = outOut * (target - outOut) * (1.0f - outOut);
    for (int i = 0; i < INPUT_N; i++)
      for (int j = 0; j < HIDDEN_N; j++){
        weights0[i][j] += LEARNING_RATE * delta * outH[j] * (1.0f - outH[j]) * input[i];
      }
    for (int i = 0; i < HIDDEN_N; i++)
      weights1[i] += LEARNING_RATE * delta * outH[i];
  }
}

void updateInput(){
  float temp;
  if (sourceFile >> temp && sourceFile >> target){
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
    float toAppend;
    sourceFile >> toAppend;
    sourceFile >> input[i];
    input.push_back(toAppend);
  }
  input[INPUT_N - 1] = 1.0f;
}

void saveWeights(){
  ofstream outputFile;
  outputFile.open(WEIGHTS0_FILE);
  for (int i = 0; i < INPUT_N; i++)
    for (int j = 0; j < HIDDEN_N -  1; j++)
      outputFile << weights0[i][j] << endl;
  outputFile.close();
  outputFile.open(WEIGHTS1_FILE);
  for (int i = 0; i < HIDDEN_N; i++)
    outputFile << weights1[i] << endl;
  outputFile.close();
}

void loop(){
  updateInput();
  calcValues();
  train(target);
}

int main(int argc, char** argv) {
  inputFile = argv[1];
  cout << "Training on file " << inputFile << endl;
  loadWeights();
  initializeInput();
  while (!isFileFinished)
    loop();
  sourceFile.close();
  saveWeights();
  return 0;
}
