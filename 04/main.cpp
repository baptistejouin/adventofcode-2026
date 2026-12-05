#include <cstddef>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

int min_instructions(const std::string &barcode) {
  // we assume here we already replaced unknown symbol by the best ones.
  if (barcode.contains('?')) {
    std::printf("Unexpected unknow '?' symbol given\n");
    return -1;
  };

  // the smallest repeatable pattern is 1
  for (size_t pattern_size = 1; pattern_size <= barcode.size(); pattern_size++) {

    std::string pattern = barcode.substr(0, pattern_size);

    // test the pattern against the barcode
    for (size_t x = pattern_size; x < barcode.size(); x++) {
      if (barcode.at(x) != barcode.at(x - pattern_size)) {
        // this pattern size is not valid against the rest of the barcode at some point
        break;

      } else {
        // did we tested the whole rest of the barcode ?
        if (x == barcode.size() - 1) {
          // minimal pattern found !
          return pattern_size;
        }
      }
    }
  }

  return barcode.size();
}

int main() {

  std::printf("4th of december /\\/\\n");
  std::printf("----------------\n");

  std::ifstream file("./input.txt");

  if (!file.is_open()) {
    printf("Error openning the file!");
    return 1;
  }

  std::string line;

  std::vector<std::string> barcodes;

  while (std::getline(file, line)) {
    barcodes.push_back(line);
  }

  int total_instructions = 0;

  const std::string test_barcode = "rgbrgbrgbr";

  total_instructions += min_instructions(test_barcode);

  // there is no "?"
  // > A.  then just calculate the minimum repetitive pattern

  // there is only one "?"
  // > B. find the best symbol then A.

  // there is more than one "?"
  // Repeat B. somehow

  // the whole barcode is "?"
  // just add one to the total

  std::printf("In this suits of barcodes there is a minimal of %d instructions", total_instructions);
}
