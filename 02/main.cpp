#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

int main() {

  std::printf("Second day :))\n");
  std::print("----------------\n");

  std::ifstream file("./input.txt");

  if (!file.is_open()) {
    printf("Error openning the file!");
    return 1;
  }

  std::string program;
  std::getline(file, program);
  // std::println("{}", program);

  // can be visualize as a clockwise
  std::vector<char> waypoint_pattern = {'r', 'o', 'y', 'g', 'b', 'v'};

  std::string test_program = "vbgyor"; // should give 30

  size_t program_location = 0;
  size_t total_distance = 0;
  int current_index = 0; // start on r

  while (program_location < program.size()) {
    // we get the next action of the program to get the next movement on the pattern
    char movement_action = program.at(program_location);
    // printf("movement in program %c\n", movement_action);

    auto found_next_action = std::find(waypoint_pattern.begin(), waypoint_pattern.end(), movement_action);

    int target_index = std::distance(waypoint_pattern.begin(), found_next_action);
    // printf("target indx %d\n", target_index);

    // add 6 to allow searching the target in n+1 lap and 6 to remove any extra lap
    int distance = (target_index - current_index + 6) % 6;

    if (distance == 0) {
      distance = 6;
    }

    // can be simplified in one line :
    // int distance = (target_index - current_index + 5) % 6 + 1;

    total_distance += distance;

    current_index = target_index;

    // we move to the next program action for the next iteration
    program_location += 1;
  };

  std::printf("The total traveled for this program is %zu\n", total_distance);
}

// char movement = test_program.at(program_location);
// // find index of the value in the pattern
// auto movement_index = std::find(waypoint_pattern.begin(), waypoint_pattern.end(), movement);

// if (movement_index == waypoint_pattern.end()) {
//   std::print("The program contain an illegal movement!\n");
//   break;
// }

// // between 1 and 6
// int travel_distance = std::distance(waypoint_pattern.begin(), movement_index);

// program_location += 1;
// robot_location += travel_distance;

// // evaluate if the next position will go outside of the range, and if yes find where to place it (repetitive
// // pattern)
// if (robot_location > waypoint_pattern.size()) {
//   robot_location = robot_location - waypoint_pattern.size();
// }
