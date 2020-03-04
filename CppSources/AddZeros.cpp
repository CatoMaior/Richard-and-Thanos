#include <fstream>
#include <vector>
using namespace std;

int main(int argc, char const *argv[]) {
  ifstream inputFile;
  ofstream outputFile;
  vector<float> data;
  float temp;
  for (size_t i = 1; i < argc; i++) {
    data.empty();
    inputFile.open(argv[i]);
    while(inputFile >> temp)
      data.push_back(temp);
    inputFile.close();
    outputFile.open(argv[i]);
    for (size_t j = 0; j < data.size(); j++) {
      outputFile << data[j] << endl << 0.0f << endl;
    }
    outputFile.close();
  }
  return 0;
}
