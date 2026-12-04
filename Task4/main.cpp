#include "data.h"

int main()
{
    // pierwsza czesc
    std::clock_t start = std::clock();
    int size = 3945;
    char check[100];
    int count = 0;
    bool correct;
    for (int i = 0; i < size; i++) {
        for (int mod = 1; mod <= dane[i].size(); mod++) {
            memset(check, 0, sizeof(check));
            correct = true;
            for (int x = 0; x < dane[i].size(); x++) {
                if (dane[i][x] != '?') {
                    if ((check[x % mod] == 0) || (dane[i][x] == check[x % mod])) {
                        check[x % mod] = dane[i][x];
                    } else {
                        correct = false;
                        break;
                    }
                }
            }
            if (correct == true) {
                count += mod;
                break;
            }
        }
    }
    std::cout << "count part one: " << count << "\n";

    std::clock_t first = std::clock();
    double runtimeFirst = double(first - start) / CLOCKS_PER_SEC;
    std::cout << "runtime first part: " << runtimeFirst << " s\n";
    // druga czesc
    char check2[3945];
    for (int mod = 1; mod <= dane2.size(); mod++) {
        memset(check2, 0, sizeof(check2));
        correct = true;
        for (int x = 0; x < dane2.size(); x++) {
            if (dane2[x] != '?') {
                if ((check2[x % mod] == 0) || (dane2[x] == check2[x % mod])) {
                    check2[x % mod] = dane2[x];
                } else {
                    correct = false;
                    break;
                }
            }
        }
        if (correct == true) {
            count = mod;
            break;
        }
    }
    std::cout << "count part two: " << count << "\n";
    std::clock_t end = std::clock();
    double runtimeSecond = double(end - first) / CLOCKS_PER_SEC;
    std::cout << "runtime second part: " << runtimeSecond << " s\n";
    double runtimeSecs = double(end - start) / CLOCKS_PER_SEC;
    std::cout << "runtime: " << runtimeSecs << " s\n";
    return 0;
}
