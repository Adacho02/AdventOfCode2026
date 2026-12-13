#include "data.h"

void preprocess(std::array<uint32_t, 187>& goalsBin,
                std::vector<std::vector<uint32_t>>& buttonsBin) {
  int size = 0;
  uint32_t temp;
  for (int i = 0; i < dane.size(); i++) {
    temp = 0;
    size = dane[i].goal.size();
    for (int j = 0; j < size; j++) {
      if (dane[i].goal[j] == '#') {
        temp ^= (uint32_t)1 << (size - 1 - j);
      }
    }
    goalsBin[i] = temp;
    for (int j = 0; j < dane[i].buttons.size(); j++) {
      temp = 0;
      for (int k = 0; k < dane[i].buttons[j].size(); k++) {
        temp ^= (uint32_t)1 << (size - 1 - (int)(dane[i].buttons[j][k] - '0'));
      }
      buttonsBin[i].push_back(temp);
    }
  }
}
int count(std::array<uint32_t, 187>& goalsBin,
          std::vector<std::vector<uint32_t>>& buttonsBin) {
  std::unordered_set<uint32_t> values;
  std::unordered_set<uint32_t> newValues;
  uint32_t fullCount = 0;
  uint32_t count = 0;
  for (int i = 0; i < 187; i++) {
    values = {0};
    count = 0;
    while (values.count(goalsBin[i]) == 0) {
      count++;
      newValues.clear();
      for (uint32_t num : values) {
        for (int j = 0; j < buttonsBin[i].size(); j++) {
          newValues.insert(num ^ buttonsBin[i][j]);
        }
      }
      values = newValues;
    }
    fullCount += count;
  }
  return fullCount;
}

void divideButtons(std::vector<std::vector<uint32_t>>& buttonsBin,
                   std::vector<std::vector<uint32_t>>& specialButtons) {
  int size = 0;
  std::vector<uint32_t> buttonsCopy;
  bool alreadyAdded;
  for (int i = 0; i < 187; i++) {
    size = buttonsBin[i].size();
    buttonsCopy = buttonsBin[i];
    for (int j = 0; j < size; j++) {
      for (int k = 0; k < size; k++) {
        if (j != k &&
            ((buttonsBin[i][j] & buttonsBin[i][k]) == buttonsBin[i][j])) {
          std::erase(buttonsCopy, buttonsBin[i][j]);
          alreadyAdded = false;
          for (int x = 0; x < specialButtons[i].size(); x++) {
            if (specialButtons[i][x] == buttonsBin[i][j]) alreadyAdded = true;
          }
          if (alreadyAdded == false) {
            specialButtons[i].push_back(buttonsBin[i][j]);
          }
        }
      }
    }
    buttonsBin[i] = buttonsCopy;
    // std::cout << size << " " << buttonsBin[i].size() << " "
    //           << size - buttonsBin[i].size() << "\n";
  }
}

int count2(std::vector<std::vector<uint32_t>>& buttonsBin,
           std::vector<std::vector<uint32_t>>& specialButtons) {
  std::set<std::vector<int>> values;
  std::set<std::vector<int>> newValues;
  uint32_t fullCount = 0;
  uint32_t count = 0;
  std::vector<int> goal;
  std::vector<int> temp;
  std::vector<int> joltageTemp;
  int size;
  bool insert = true;
  std::vector<bool> deleteIndex;
  std::vector<bool> deleted;
  int alreadyDeleted = 0;
  int deleteCount;
  std::vector<uint32_t> buttonsCopy;
  for (int i = 0; i < 20; i++) {
    auto it = std::min_element(dane[i].joltage.begin(), dane[i].joltage.end());
    int minVal = std::distance(it, dane[i].joltage.end());
    values = {dane[i].joltage};
    count = 0;
    goal.clear();
    for (int j = 0; j < dane[i].joltage.size(); j++) {
      goal.push_back(0);
    }
    size = goal.size();
    for (int j = 0; j < dane[i].joltage.size(); j++) {
      deleteIndex.push_back(true);
      deleted.push_back(false);
    }
    alreadyDeleted = 0;
    while (values.count(goal) == 0) {
      deleteIndex.assign(deleteIndex.size(), true);
      count++;
      newValues.clear();
      for (std::vector<int> nums : values) {
        for (int j = 0; j < buttonsBin[i].size(); j++) {
          if (((buttonsBin[i][j] & ((uint32_t)1 << (minVal - 1))) == 0)) {
            insert = false;
            continue;
          }
          temp = nums;
          insert = true;
          for (int k = 0; k < size; k++) {
            if ((buttonsBin[i][j] & ((uint32_t)1 << k)) != 0) {
              temp[size - 1 - k]--;
              if (temp[size - 1 - k] < 0) {
                insert = false;
                break;
              }
            }
          }
          if (insert == true) {
            newValues.insert(temp);
          }
        }
      }

      for (auto it = values.begin(); it != values.end();) {
        if ((*it)[size - minVal] != 0) {
          it = values.erase(it);
        } else {
          ++it;
        }
      }
      values.merge(newValues);

      for (std::vector<int> nums : values) {
        if (nums[size - minVal] != 0 && deleteIndex[size - minVal] == true) {
          deleteIndex[size - minVal] = false;
        }
      }
      // buttonsCopy = buttonsBin[i];

      if (values.count(goal) == 0 && deleteIndex[size - minVal] == true &&
          deleted[size - minVal] == false) {
        alreadyDeleted++;
        deleted[size - minVal] = true;
        //     for (int k = 0; k < buttonsBin[i].size(); k++)
        //       if (((buttonsBin[i][k] & ((uint32_t)1 << (size - 1 - j)))
        //       != 0)) {
        //         std::erase(buttonsCopy, buttonsBin[i][k]);
        //       }
        // std::cout << count << " " << buttonsCopy.size() << " " << values.size()<< "\n";
        joltageTemp = dane[i].joltage;
        std::vector<int> idx(joltageTemp.size());
        std::iota(idx.begin(), idx.end(), 0);
        std::nth_element(idx.begin(), idx.begin() + alreadyDeleted, idx.end(),
                         [&joltageTemp](int a, int b) {
                           return joltageTemp[a] < joltageTemp[b];
                         });
        minVal = joltageTemp.size() - idx[alreadyDeleted];
        // std::cout << minVal << "\n";
        for (int k = 0; k < buttonsBin[i].size(); k++) {
          // std::cout << buttonsBin[i][k] << " ";
        }
        // std::cout << "\n";
      }

      // buttonsBin[i] = buttonsCopy;
    }

    std::cout << i << " " << count << " " << values.size() << "\n";
    fullCount += count;
  }
  return fullCount;
}

int main() {
  auto start = std::chrono::high_resolution_clock::now();
  std::cout << std::fixed << std::setprecision(5);
  // pierwsza czesc
  std::array<uint32_t, 187> goalsBin;
  std::vector<std::vector<uint32_t>> buttonsBin(187);
  preprocess(goalsBin, buttonsBin);
  int result = count(goalsBin, buttonsBin);
  std::cout << result << "\n";
  // for(int i=0;i<3;i++){
  //   std::cout<<goalsBin[i]<<"\n";
  //   for(int j=0;j<buttonsBin[i].size();j++){
  //     std::cout<<buttonsBin[i][j]<<"\n";
  //   }
  //   std::cout<<"\n";
  // }

  auto first = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> runtimeFirst = first - start;
  std::cout << "runtime first part: " << runtimeFirst.count() << "\n";
  // druga czesc
  std::vector<std::vector<uint32_t>> specialButtons(187);
  // divideButtons(buttonsBin,specialButtons);
  result = count2(buttonsBin, specialButtons);

  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> runtimeSecond = end - first;
  std::cout << "runtime second part: " << runtimeSecond.count() << "s\n ";
  std::chrono::duration<double> runtimeSecs = end - start;
  std::cout << "runtime: " << runtimeSecs.count() << "\n";

  return 0;
}
