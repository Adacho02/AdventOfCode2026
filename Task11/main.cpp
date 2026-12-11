#include "data.h"

void preprocess(std::array<std::array<long long, 4>, 154>& daneNum)
{
    int size;
    long long number;
    for (int i = 0; i < dane.size(); i++) {
        size = dane[i].size();
        if (size >= 3) {
            daneNum[i][size - 1] = std::stoll(dane[i][size - 1]);
            if (dane[i][size - 2] == "<") {
                daneNum[i][size - 2] = 1;
            } else {
                daneNum[i][size - 2] = 2;
            }
        }
        if (dane[i][0] == "acc") {
            daneNum[i][0] = 0;
            daneNum[i][1] = std::stoll(dane[i][1]);
        } else {
            daneNum[i][0] = std::stoll(dane[i][0]);
        }
    }
}

long long check(long long seed, std::array<std::array<long long, 4>, 154>& daneNum)
{
    long long check = 0;
    long long result = seed;
    int size = 0;
    bool proceed = true;
    for (int i = 0; i < dane.size(); i++) {
        size = dane[i].size();
        proceed = true;
        if (size >= 3) {
            check = daneNum[i][size - 1];
            if (daneNum[i][size - 2] == 1) {
                if (result >= check) {
                    proceed = false;
                }
            } else {
                if (result <= check) {
                    proceed = false;
                }
            }
        }
        if (proceed == true) {
            if (daneNum[i][0] == 0) {
                result += daneNum[i][1];
            } else {
                result = daneNum[i][0] - result;
            }
        }
    }
    return result;
}

int main()
{
    auto start = std::chrono::high_resolution_clock::now();
    std::cout << std::fixed << std::setprecision(5);
    // pierwsza czesc
    long long seed = 2026;
    std::array<std::array<long long, 4>, 154> daneNum;
    preprocess(daneNum);
    std::cout << check(seed, daneNum) << "\n";

    auto first = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> runtimeFirst = first - start;
    std::cout << "runtime first part: " << runtimeFirst.count() << "\n";
    // druga czesc

//    auto end = std::chrono::high_resolution_clock::now();
//    std::chrono::duration<double> runtimeSecond = end - first;
//    std::cout << "runtime second part: " << runtimeSecond.count() << " s\n";
//    std::chrono::duration<double> runtimeSecs = end - start;
//    std::cout << "runtime: " << runtimeSecs.count() << "\n";
    return 0;
}
