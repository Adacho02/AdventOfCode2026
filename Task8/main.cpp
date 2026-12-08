#include <iostream>
#include <chrono>
#include <cstring>
#include <iomanip>
#include <regex>
#include <array>
#include <unordered_set>

int main()
{
    auto startTime = std::chrono::high_resolution_clock::now();
    std::string fullPassword;
    std::string result = "";
    // pierwsza czesc
    std::string seed = "wfcvhqpj";
    uint64_t passStart = 1673;
    uint64_t passLength = 16;

    fullPassword = seed;
    uint64_t step = 0;
    while (fullPassword.size() < (passStart + passLength)) {
        for (uint64_t i = 0; i <= step; i++) {
            fullPassword.push_back(fullPassword[step + (step - i)]);
        }
        step++;
    }
    result.append(fullPassword, passStart - 1, passLength);
    std::cout << result << "\n";

    auto first = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> runtimeFirst = first - startTime;
    std::cout << "runtime first part: " << runtimeFirst.count() << "\n";

    // czesc druga
    passStart = 1673 + 100000000000000;
    result = "";
    fullPassword = seed;
    step = 0;
    uint64_t sum = 8;
    while (sum < (passStart + passLength)) {
        step++;
        sum += step;
    }
    uint64_t lastStep = step;
    uint64_t fullLength = sum;
    uint64_t diff;
    for (uint64_t end = passStart; end < passStart + passLength; end++) {
        uint64_t position = end;
        sum = fullLength;
        step = lastStep;
        while (position > 8) {
            if (position > (sum - step)) {
                diff = sum - position;
                position = step + diff;
            }
            sum -= step;
            step--;
        }
        result.push_back(seed[position - 1]);
    }
    std::cout << result << "\n";

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> runtimeSecond = endTime - first;
    std::cout << "runtime second part: " << runtimeSecond.count() << " s\n";
    std::chrono::duration<double> runtimeSecs = endTime - startTime;
    std::cout << "runtime: " << runtimeSecs.count() << "\n";
}
