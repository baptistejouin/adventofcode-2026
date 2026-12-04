#include <cstddef>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

void display_x_in_row(std::string &row) {
  int count = 0;
  for (size_t x = 0; x < row.size(); ++x) {
    if (row[x] == '#') {
      std::printf("found a x in position %zu\n", x);
      count++;
    }
  }

  std::printf("%d x found in this row!", count);
}

int main() {

  std::printf("thirddd dayyy\n");
  std::printf("----------------\n");

  std::ifstream file("./input.txt");
  // std::ifstream file("./input_2.txt");

  if (!file.is_open()) {
    printf("Error openning the file!");
    return 1;
  }

  std::string line;

  std::vector<std::string> rows;

  while (std::getline(file, line)) {
    rows.push_back(line);
  }

  std::vector<std::string> cols(rows[0].size());

  for (const auto &row : rows) {
    for (size_t x = 0; x < row.size(); ++x) {
      cols[x].push_back(row[x]);
    }
  }

  // display the pattern
  // for (auto row : rows) {
  //   std::printf("%s\n", row.c_str());
  // }

  std::printf("Number of cols %zu\n", cols.size());
  std::printf("Number of rows %zu\n", rows.size());
  // display_x_in_row(rows[0]);

  std::printf("----------------\n");

  int square_count = 0;

  for (size_t y = 0; y < rows.size(); ++y) {
    const auto &row = rows.at(y);

    for (size_t x = 0; x < row.size(); ++x) {
      size_t distance;

      if (row.at(x) == '#') {
        // 1/4
        // check for all next possible '#' in this row (can be more than one)
        for (size_t c = x + 1; c < row.size(); c++) {

          // we found in this line a '#'
          if (row.at(c) == '#') {
            distance = y + (c - x);
            // we are in the bounds
            if (distance < rows.size()) {
              // 2/3 and 3/4 so by definition 4/4 is found, a square is found
              if (cols.at(x).at(distance) == '#' && cols.at(c).at(distance) == '#') {
                square_count++;
              }
            }
          }
        }
      }
    }
  }

  std::printf("%d square found in total\n", square_count);

  // int x = 0;
  // int y = 0;
  // std::printf("on x:%d y:%d --> %c\n", x, y, rows[x][y]);

  // std::printf("row %d\n%s\n", x, rows[x].c_str());
  // std::printf("col %d\n%s\n", y, cols[y].c_str());
}
