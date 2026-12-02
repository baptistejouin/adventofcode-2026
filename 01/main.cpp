#include <algorithm>
#include <cstdio>
#include <fstream>
#include <map>
#include <string>
#include <utility>
#include <vector>

int main() {
  std::printf("Hello World, first advent of code !\n");

  std::vector<int> test_ids = {57, 57, 55, 57, 76, 78, 57, 45, 43, 78, 43,
                               76, 43, 78, 57, 45, 57, 76, 43, 43, 76};

  std::vector<int> ids;

  // File reading
  std::ifstream file("./input.txt");

  if (!file.is_open()) {
    printf("Error openning the file!");
    return 1;
  }

  std::string line;
  while (std::getline(file, line)) {
    // do its best to parse to int a string ("123bac" will give "123")
    // not the best but for this exercise its good enough
    int id = std::stoi(line);
    ids.push_back(id);
  }

  // End for file reading

  std::map<int, int> count_map;

  for (int id : ids) {

    //  If the key is missing, it inserts the key with a value-initialized
    //  value, then returns a reference to it. (the .at() is safer but here its
    //  conciser to use the [] operator)
    count_map[id] = count_map[id] + 1;
  }

  // for (auto id : count_map) {
  //   printf("ID: %d ---> %d \n", id.first, id.second);
  // }

  // std::map cannot be sorted by definition
  std::vector<std::pair<int, int>> result_vect(count_map.begin(),
                                               count_map.end());

  const int sort_k = 3;

  // using partial_sort is O(n log k) and normal sort is O(n log n)
  std::partial_sort(
      result_vect.begin(), result_vect.begin() + sort_k, result_vect.end(),
      [](const std::pair<int, int> &a, const std::pair<int, int> &b) {
        // the comparator function, just invert this to '<' to find the most
        // "uncommon" (part2)
        return a.second > b.second;
      });

  std::printf("-----------------------------------\n");

  int result = 1;

  for (int i = 0; i < sort_k; i++) {
    printf("%d: ID: %d ---> %d \n", i, result_vect[i].first,
           result_vect[i].second);

    // first is the ID
    result *= result_vect[i].first;
  }

  printf("The number is: %d\n", result);
}
