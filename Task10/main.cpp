#include "data.h"

void fill(std::vector<std::string>& region)
{
    int check = 0;
    int newWalls = 1;
    while (newWalls > 0) {
        newWalls = 0;
        for (int i = 0; i < region.size(); i++) {
            for (int j = 0; j < region[i].size(); j++) {
                if (region[i][j] == '.') {
                    check = 0;
                    if (region[i + 1][j] == '#') check++;
                    if (region[i - 1][j] == '#') check++;
                    if (region[i][j + 1] == '#') check++;
                    if (region[i][j - 1] == '#') check++;
                    if (check >= 3) {
                        region[i][j] = '#';
                        newWalls++;
                    }
                }
            }
        }
    }
}

int count(std::vector<std::string>& region)
{
    uint32_t result = 0;
    for (int i = 0; i < region.size(); i++) {
        for (int j = 0; j < region[i].size(); j++) {
            if (region[i][j] == '.' || region[i][j] == 'S') result++;
        }
    }
    return result;
}

int main()
{
    auto startTime = std::chrono::high_resolution_clock::now();
    std::vector<std::vector<std::string>> daneCopy = dane;
    // czesc pierwsza
    std::vector<uint32_t> results;
    for (std::vector<std::string>& region : daneCopy) {
        fill(region);
        results.push_back(count(region));
        std::cout << count(region) << "\n";
    }
    uint64_t fullResult = 1;
    for (uint32_t res : results) {
        fullResult *= res;
    }
    std::cout << fullResult << "\n";

    auto first = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> runtimeFirst = first - startTime;
    std::cout << "runtime first part: " << runtimeFirst.count() << "\n";

    // czesc druga
    for (int j = 0; j < dane.size(); j++) {
        for (int i = 0; i < dane[j].size(); i++) {
            std::cout << dane[j][i] << "\n";
        }
        for (int i = 0; i < dane[j].size(); i++) {
            std::cout << daneCopy[j][i] << "\n";
        }
    }
    // sprobowac napisac metode, ktora sprawdza sume odleglosci do S i liczbe ruchow, ktore moga co najmniej zachowac ja
    // rowna jesli jest wiecej niz jeden ruch, ktory zachowuje rownosc, to kazdy wchodzi glebiej w rekurencje (wyklucza
    // ruch przeciwny do wlasnie zrobionego) i liczy czy istnieje dobry ruch dalej. Liczenie odleglosci od S mozna
    // zrobic w tablicy, ktora zaczyna od S i wypelnia wszystkie kropki kolejnymi liczbami

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> runtimeSecond = endTime - first;
    std::cout << "runtime second part: " << runtimeSecond.count() << " s\n";
    std::chrono::duration<double> runtimeSecs = endTime - startTime;
    std::cout << "runtime: " << runtimeSecs.count() << "\n";
}
