/*
--- Day 3: Foggy Forest ---
The train comes to a stop in a large, misty forest. The Elves are here for
petrichor, and they need the highest quality petrichor possible. The best
petrichor comes from natural forests, but the Elves are having trouble
remembering whether this part of the forest is natural or artificial.

The local afforestation protocols call for trees in artificial forests to be
somewhat evenly spaced, causing them to sometimes appear in predictable
arrangements. Even if the forest has been left unattended for a while, these
predictable arrangements can sometimes still be detected.

That's where you come in. The Elves hand you a map of all of the trees in the
area (your puzzle input).

The map is a grid where each position either contains a tree (#) or just ground
(.). Your job is to count the number of times that four trees occur exactly at
the four corners of a grid-aligned square.

For example, each of these small maps contains one square:

#...#
.....
.....
.....
#...#
.#..#
.....
.....
.#..#
.....
.....
.....
.##..
.##..
.....
#.###
.##.#
##.##
.#.#.
.##.#
These maps each contain two squares:

#..#
.##.
.##.
#..#
#...#
.....
..#.#
.....
#.#.#
#...#..
.......
..#...#
.......
#...#..
.......
..#...#
.##..
.##.#
.....
#.##.
..##.
This map contains 5 squares (four small and one large):

#.#.#
.....
#.#.#
.....
#.#.#
This map contains 30 squares:

#####
#####
#####
#####
#####
Analyze your map of all the trees in the area. How many squares does the map
contain?

Your puzzle answer was 427.

--- Part Two ---
As you're finishing your analysis, one of the Elves points out that the local
afforestation protocols don't actually require that the trees be planted in a
grid-aligned way. The resulting squares might be rotated!

Your job is once again to count squares, but now, you'll need to include squares
at any rotation. For example, these maps each contain one square:

#...#
.....
.....
.....
#...#
.#...
....#
.....
#....
...#.
..#..
.....
#...#
.....
..#..
....#..
.......
#......
.......
......#
.......
..#....
These maps each contain 6 squares (four small squares, a medium square, and a
large square):

#..#..#
.......
.......
#..#..#
.......
.......
#..#..#
..#....
....#..
.#....#
...#...
#....#.
..#....
....#..
This map contains 5 squares:

#.###
.##.#
##.##
.#.#.
.##.#
This map contains 196 squares:

#######
#######
#######
#######
#######
#######
#######
Analyze your map again. Allowing for rotated squares, how many squares does the
map contain?

Your puzzle answer was 2675.
*/
#include <fstream>
#include <iostream>
#include <vector>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " path/to/input/file\n";
    return 1;
  }
  std::ifstream file(argv[1]);
  if (!file.is_open()) {
    std::cerr << "Error: could not open file '" << argv[1] << "'\n";
    return 1;
  }

  std::vector<std::vector<int>> matrix;
  std::vector<int> currLine;
  char ch;

  while (file.get(ch)) {
    if (ch == '\r')
      continue;

    if (ch == '\n') {
      matrix.push_back(std::move(currLine));
      currLine.clear();
    } else {
      if (ch == '#') {
        currLine.push_back(1);
      } else {
        currLine.push_back(0);
      }
    }
  }

  long long part1 = 0;
  long long part2 = 0;
  int rows = matrix.size();
  int cols = matrix[0].size();

  for (int r = 0; r < rows; ++r) {
    for (int c = 0; c < cols; ++c) {
      if (!matrix[r][c])
        continue;

      for (int d = 1; r + d < rows && c + d < cols; ++d) {
        if (matrix[r + d][c] && matrix[r][c + d] && matrix[r + d][c + d])
          part1++;
      }
    }
  }

  std::cout << "part 1: " << part1 << '\n';

  part2 = part1;
  for (int r = 0; r < rows; ++r) {
    for (int c = 0; c < cols; ++c) {
      for (int d = 1; r + d < rows && c + d < cols; ++d) {
        for (int k = 1; k < d; ++k) {
          if (matrix[r][c + k] && matrix[r + k][c + d] &&
              matrix[r + d][c + d - k] && matrix[r + d - k][c]) {
            part2++;
          }
        }
      }
    }
  }
  std::cout << "part 2: " << part2 << '\n';

  return 0;
}
