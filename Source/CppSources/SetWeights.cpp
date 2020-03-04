#include <fstream>
#include <cstring>
#define INPUT_FILE0 "Weights/weights0.dat"
#define INPUT_FILE1 "Weights/weights1.dat"
#define RICHARD_INO_FILE "ToRunOnRichard/ToRunOnRichard.ino"
using namespace std;

int main(int argc, char const *argv[]) {
  ifstream inputFile;
  inputFile.open(INPUT_FILE0);
  string toWrite = "const float weights0 = {";
  string temp;
  while(getline(inputFile, temp))
    toWrite += (temp + ", ");
  toWrite += "0.0};\n";
  inputFile.close();
  inputFile.open(INPUT_FILE1);
  toWrite += "const float weights1 = {";
  while(getline(inputFile, temp))
    toWrite += (temp + ", ");
  toWrite += "0.0};\n";
  inputFile.close();
  inputFile.open(RICHARD_INO_FILE);
  while (getline(inputFile, temp)){
    if(!strstr(temp.c_str(), "const float weights")){
      toWrite += (temp + "\n");
    }
  }
  inputFile.close();
  ofstream inoFile;
  inoFile.open(RICHARD_INO_FILE);
  inoFile << toWrite;
  inoFile.close();
  return 0;
}
