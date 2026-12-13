#include "data.h"

void preprocess(std::array<std::array<int, 15>, 15>& heatLoss) {
  for (int i = 0; i < 14; i++) {
    for (int j = 0; j < 14; j++) {
      if (i != 0 && j != 0) {
        heatLoss[i][j] = (int)(test[i - 1][j - 1] - '0');
      }
    }
  }
}

int fill0(std::array<std::array<std::array<int, 4>, 15>, 15>& cumulative,
          std::array<std::array<int, 15>, 15>& heatLoss) {
  std::array<int, 4> check = {0, 0, 0, 200000};
  bool newVal;
  int changesMade = 0;
  for (int i = 1; i < 14; i++) {
    for (int j = 1; j < 14; j++) {
      check = {0, 0, 0, 200000};
      newVal = false;
      if (cumulative[i][j][0] == 0) {
        if (cumulative[i][j - 1][0] > 0 &&
            (cumulative[i][j - 1][3] < check[3])) {
          if (cumulative[i][j - 1][1] != 2) {
            check = cumulative[i][j - 1];
            check[1] = 2;
            check[2] = 1;
            newVal = true;
          } else if (cumulative[i][j - 1][2] < 3) {
            check = cumulative[i][j - 1];
            check[2]++;
            newVal = true;
          }
        }
        if (cumulative[i][j + 1][0] > 0 && cumulative[i][j + 1][3] < check[3])
          if (cumulative[i][j + 1][1] != 0) {
            check = cumulative[i][j + 1];
            check[1] = 0;
            check[2] = 1;
            newVal = true;
          } else if (cumulative[i][j + 1][2] < 3) {
            check = cumulative[i][j + 1];
            check[2]++;
            newVal = true;
          }
        if (cumulative[i - 1][j][0] > 0 && cumulative[i - 1][j][3] < check[3])
          if (cumulative[i - 1][j][1] != 3) {
            check = cumulative[i - 1][j];
            check[1] = 3;
            check[2] = 1;
            newVal = true;
          } else if (cumulative[i - 1][j][2] < 3) {
            check = cumulative[i - 1][j];
            check[2]++;
            newVal = true;
          }
        if (cumulative[i + 1][j][0] > 0 && cumulative[i + 1][j][3] < check[3])
          if (cumulative[i + 1][j][1] != 1) {
            check = cumulative[i + 1][j];
            check[1] = 1;
            check[2] = 1;
            newVal = true;
          } else if (cumulative[i + 1][j][2] < 3) {
            check = cumulative[i + 1][j];
            check[2]++;
            newVal = true;
          }
      }
      if (newVal == true) {
        check[0] = 1;
        check[3] += heatLoss[i][j];
        cumulative[i][j] = check;
        changesMade++;
      }
    }
  }
  return changesMade;
}
int fill1(std::array<std::array<std::array<int, 4>, 15>, 15>& cumulative,
          std::array<std::array<int, 15>, 15>& heatLoss) {
  std::array<int, 4> check = {0, 0, 0, 200000};
  bool newVal;
  int changesMade = 0;
  for (int i = 1; i < 14; i++) {
    for (int j = 1; j < 14; j++) {
      check = cumulative[i][j];
      newVal = false;
      if (cumulative[i][j][0] == 1) {
        if (cumulative[i][j - 1][0] > 0 &&
            (cumulative[i][j - 1][3] + heatLoss[i][j]) < check[3])
          if (cumulative[i][j - 1][1] != 2) {
            check = cumulative[i][j - 1];
            check[1] = 2;
            check[2] = 1;
            check[3] += heatLoss[i][j];
            newVal = true;
          } else if (cumulative[i][j - 1][2] < 3) {
            check = cumulative[i][j - 1];
            check[2]++;
            check[3] += heatLoss[i][j];
            newVal = true;
          }
        if (cumulative[i][j + 1][0] > 0 &&
            (cumulative[i][j + 1][3] + heatLoss[i][j]) < check[3])
          if (cumulative[i][j + 1][1] != 0) {
            check = cumulative[i][j + 1];
            check[1] = 0;
            check[2] = 1;
            check[3] += heatLoss[i][j];
            newVal = true;
          } else if (cumulative[i][j + 1][2] < 3) {
            check = cumulative[i][j + 1];
            check[2]++;
            check[3] += heatLoss[i][j];
            newVal = true;
          }
        if (cumulative[i - 1][j][0] > 0 &&
            (cumulative[i - 1][j][3] + heatLoss[i][j]) < check[3])
          if (cumulative[i - 1][j][1] != 3) {
            check = cumulative[i - 1][j];
            check[1] = 3;
            check[2] = 1;
            check[3] += heatLoss[i][j];
            newVal = true;
          } else if (cumulative[i - 1][j][2] < 3) {
            check = cumulative[i - 1][j];
            check[2]++;
            check[3] += heatLoss[i][j];
            newVal = true;
          }
        if (cumulative[i + 1][j][0] > 0 &&
            (cumulative[i + 1][j][3] + heatLoss[i][j]) < check[3])
          if (cumulative[i + 1][j][1] != 1) {
            check = cumulative[i + 1][j];
            check[1] = 1;
            check[2] = 1;
            check[3] += heatLoss[i][j];
            newVal = true;
          } else if (cumulative[i + 1][j][2] < 3) {
            check = cumulative[i + 1][j];
            check[2]++;
            check[3] += heatLoss[i][j];
            newVal = true;
          }
      }
      if (newVal == true) {
        check[0] = 1;
        cumulative[i][j] = check;
        changesMade++;
      }
    }
  }
  return changesMade;
}

int main() {
  auto start = std::chrono::high_resolution_clock::now();
  std::cout << std::fixed << std::setprecision(5);
  // pierwsza czesc
  std::array<std::array<int, 15>, 15> heatLoss;

  std::array<std::array<std::array<int, 4>, 15>, 15> cumulative;
  for (int i = 0; i < 15; i++) {
    for (int j = 0; j < 15; j++) {
      if (i == 0 || j == 0 || i == 14 || j == 14) {
        heatLoss[i][j] = 0;
        cumulative[i][j] = {-1, 5, 4, 9};
      } else {
        cumulative[i][j] = {0, 0, 0, 0};
      }
    }
  }
  preprocess(heatLoss);
  //{noValue/open/locked,left/up/right/down,steps,cumulative heat loss}
  cumulative[1][1] = {2, 0, 0, 0};
  int changes = 1;
  while (changes > 0) {
    changes = fill0(cumulative, heatLoss);
    std::cout << "changes0: " << changes << "\n";
  }

  changes = 1;
  while (changes > 0) {
    changes = fill1(cumulative, heatLoss);
    std::cout << "changes1: " << changes << "\n";
  }
  for (int i = 0; i < 15; i++) {
    for (int j = 0; j < 15; j++) {
      std::cout << cumulative[i][j][3] << ",";
    }
    std::cout << "\n";
  }
  std::cout << cumulative[13][13][3] << "\n";

  auto first = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> runtimeFirst = first - start;
  std::cout << "runtime first part: " << runtimeFirst.count() << "\n";
  // druga czesc

  //    auto end = std::chrono::high_resolution_clock::now();
  //    std::chrono::duration<double> runtimeSecond = end - first;
  //    std::cout << "runtime second part: " << runtimeSecond.count() << "
  //    s\n"; std::chrono::duration<double> runtimeSecs = end - start;
  //    std::cout << "runtime: " << runtimeSecs.count() << "\n";
  return 0;
}
