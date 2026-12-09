#include "data.h"

// przerzucic normalne przeszukiwanie do funkcji void &dane i zrobic na zmiane sprawdzenie czy mozna dodac trikiem cos
// nowego i czy mozna dodac zwyklym cos nowego
int totalEndings;
void find(int x, int y, int i, int (&endings)[140][140])
{
    switch (dane[x][y]) {
    case '-':
        if (dane[x][y - 1] != '.' && dane[x][y + 1] != '.') {
            endings[x][y] = 3;
            if (endings[x][y - 1] != 3) {
                find(x, y - 1, i, endings);
            }
            if (endings[x][y + 1] != 3) {
                find(x, y + 1, i, endings);
            }
        } else {
            endings[x][y] = i;
            totalEndings++;
            if (endings[x][y - 1] == 0) {
                find(x, y - 1, i, endings);
            }
            if (endings[x][y + 1] == 0) {
                find(x, y + 1, i, endings);
            }
        }
        break;
    case '|':
        if (dane[x - 1][y] != '.' && dane[x + 1][y] != '.') {
            endings[x][y] = 3;
            if (endings[x - 1][y] != 3) {
                find(x - 1, y, i, endings);
            }
            if (endings[x + 1][y] != 3) {
                find(x + 1, y, i, endings);
            }
        } else {
            endings[x][y] = i;
            totalEndings++;
            if (endings[x - 1][y] == 0) {
                find(x - 1, y, i, endings);
            }
            if (endings[x + 1][y] == 0) {
                find(x + 1, y, i, endings);
            }
        }
        break;
    case 'F':
        if (dane[x + 1][y] != '.' && dane[x][y + 1] != '.') {
            endings[x][y] = 3;
            if (endings[x + 1][y] != 3) {
                find(x + 1, y, i, endings);
            }
            if (endings[x][y + 1] != 3) {
                find(x, y + 1, i, endings);
            }
        } else {
            endings[x][y] = i;
            totalEndings++;
            if (endings[x + 1][y] == 0) {
                find(x + 1, y, i, endings);
            }
            if (endings[x][y + 1] == 0) {
                find(x, y + 1, i, endings);
            }
        }
        break;
    case '7':
        if (dane[x][y - 1] != '.' && dane[x + 1][y] != '.') {
            endings[x][y] = 3;
            if (endings[x][y - 1] != 3) {
                find(x, y - 1, i, endings);
            }
            if (endings[x + 1][y] != 3) {
                find(x + 1, y, i, endings);
            }
        } else {
            endings[x][y] = i;
            totalEndings++;
            if (endings[x][y - 1] == 0) {
                find(x, y - 1, i, endings);
            }
            if (endings[x + 1][y] == 0) {
                find(x + 1, y, i, endings);
            }
        }
        break;
    case 'J':
        if (dane[x][y - 1] != '.' && dane[x - 1][y] != '.') {
            endings[x][y] = 3;
            if (endings[x][y - 1] != 3) {
                find(x, y - 1, i, endings);
            }
            if (endings[x - 1][y] != 3) {
                find(x - 1, y, i, endings);
            }
        } else {
            endings[x][y] = i;
            totalEndings++;
            if (endings[x][y - 1] == 0) {
                find(x, y - 1, i, endings);
            }
            if (endings[x - 1][y] == 0) {
                find(x - 1, y, i, endings);
            }
        }
        break;
    case 'L':
        if (dane[x][y + 1] != '.' && dane[x - 1][y] != '.') {
            endings[x][y] = 3;
            if (endings[x][y + 1] != 3) {
                find(x, y + 1, i, endings);
            }
            if (endings[x - 1][y] != 3) {
                find(x - 1, y, i, endings);
            }
        } else {
            endings[x][y] = i;
            totalEndings++;
            if (endings[x][y + 1] == 0) {
                find(x, y + 1, i, endings);
            }
            if (endings[x - 1][y] == 0) {
                find(x - 1, y, i, endings);
            }
        }
        break;
    }
}

int main()
{
    auto startTime = std::chrono::high_resolution_clock::now();
    bool addedConnection = true;
    int dataLength = dane.size() - 1;
    std::unordered_set<char> right = {'-', 'F', 'L'};
    std::unordered_set<char> left = {'-', 'J', '7'};
    std::unordered_set<char> up = {'|', 'J', 'L'};
    std::unordered_set<char> down = {'|', 'F', '7'};
    std::unordered_set<int> edge = {0, dataLength};
    // czesc pierwsza
    while (addedConnection == true) {
        addedConnection = false;
        for (int i = 0; i < dane.size(); i++) {
            for (int j = 0; j < dane[i].size(); j++) {
                if (dane[i][j] != '.') {
                    //                	std::cout<<'.'<<"\n";
                    continue;
                }
                if ((edge.count(j) == 0 && right.count(dane[i][j - 1]) != 0 && left.count(dane[i][j + 1]) != 0)
                    || (i == 0 && edge.count(j) == 0 && dane[i + 1][j] != '.'
                        && (up.count(dane[i + 1][j]) == 0 || dane[i + 1][j] == '#'))
                    || (i == dataLength && edge.count(j) == 0 && dane[i - 1][j] != '.'
                        && (down.count(dane[i - 1][j]) == 0 || dane[i - 1][j] == '#'))
                    || (edge.count(i) == 0 && edge.count(j) == 0 && dane[i + 1][j] != '.' && dane[i - 1][j] != '.'
                        && (up.count(dane[i + 1][j]) == 0 || dane[i + 1][j] == '#')
                        && (down.count(dane[i - 1][j]) == 0 || dane[i - 1][j] == '#'))) {
                    dane[i][j] = '-';
                    addedConnection = true;
                    //                    std::cout<<'.';
                    continue;
                }
                if ((edge.count(i) == 0 && down.count(dane[i - 1][j]) != 0 && up.count(dane[i + 1][j]) != 0)
                    || (j == 0 && edge.count(i) == 0 && dane[i][j + 1] != '.'
                        && (left.count(dane[i][j + 1]) == 0 || dane[i][j + 1] == '#'))
                    || (j == dataLength && edge.count(i) == 0 && dane[i][j - 1] != '.'
                        && (right.count(dane[i][j - 1]) == 0 || dane[i][j - 1] == '#'))
                    || (edge.count(i) == 0 && edge.count(j) == 0 && dane[i][j + 1] != '.' && dane[i][j - 1] != '.'
                        && (left.count(dane[i][j + 1]) == 0 || dane[i][j + 1] == '#')
                        && (right.count(dane[i][j - 1]) == 0 || dane[i][j - 1] == '#'))) {
                    dane[i][j] = '|';
                    addedConnection = true;
                    //                    std::cout<<'.';
                    continue;
                }
                if ((i != dataLength && j != dataLength && left.count(dane[i][j + 1]) != 0
                     && up.count(dane[i + 1][j]) != 0)
                    || (i == 0 && j == 0)
                    || (i != dataLength && j == 0 && dane[i - 1][j] != '.'
                        && (down.count(dane[i - 1][j]) == 0 || dane[i - 1][j] == '#'))
                    || (i == 0 && j != dataLength && dane[i][j - 1] != '.'
                        && (right.count(dane[i][j - 1]) == 0 || dane[i][j - 1] == '#'))
                    || (edge.count(i) == 0 && edge.count(j) == 0 && dane[i - 1][j] != '.' && dane[i][j - 1] != '.'
                        && (down.count(dane[i - 1][j]) == 0 || dane[i - 1][j] == '#')
                        && (right.count(dane[i][j - 1]) == 0 || dane[i][j - 1] == '#'))) {
                    dane[i][j] = 'F';
                    addedConnection = true;
                    //                    std::cout<<'.';
                    continue;
                }
                if ((i != dataLength && j != 0 && right.count(dane[i][j - 1]) != 0 && up.count(dane[i + 1][j]) != 0)
                    || (i == 0 && j == dataLength)
                    || (i != dataLength && j == dataLength && dane[i - 1][j] != '.'
                        && (down.count(dane[i - 1][j]) == 0 || dane[i - 1][j] == '#'))
                    || (i == 0 && j != 0 && dane[i][j + 1] != '.'
                        && (left.count(dane[i][j + 1]) == 0 || dane[i][j + 1] == '#'))
                    || (edge.count(i) == 0 && edge.count(j) == 0 && dane[i - 1][j] != '.' && dane[i][j + 1] != '.'
                        && (down.count(dane[i - 1][j]) == 0 || dane[i - 1][j] == '#')
                        && (left.count(dane[i][j + 1]) == 0 || dane[i][j + 1] == '#'))) {
                    dane[i][j] = '7';
                    addedConnection = true;
                    //                    std::cout<<'.';
                    continue;
                }
                if ((i != 0 && j != 0 && right.count(dane[i][j - 1]) != 0 && down.count(dane[i - 1][j]) != 0)
                    || (i == dataLength && j == dataLength)
                    || (i != 0 && j == dataLength && dane[i + 1][j] != '.'
                        && (up.count(dane[i + 1][j]) == 0 || dane[i + 1][j] == '#'))
                    || (i == dataLength && j != 0 && dane[i][j + 1] != '.'
                        && (left.count(dane[i][j + 1]) == 0 || dane[i][j + 1] == '#'))
                    || (edge.count(i) == 0 && edge.count(j) == 0 && dane[i + 1][j] != '.' && dane[i][j + 1] != '.'
                        && (up.count(dane[i + 1][j]) == 0 || dane[i + 1][j] == '#')
                        && (left.count(dane[i][j + 1]) == 0 || dane[i][j + 1] == '#'))) {
                    dane[i][j] = 'J';
                    addedConnection = true;
                    //                    std::cout<<'.';
                    continue;
                }
                if ((i != 0 && j != dataLength && left.count(dane[i][j + 1]) != 0 && down.count(dane[i - 1][j]) != 0)
                    || (i == dataLength && j == 0)
                    || (i == dataLength && j != dataLength && dane[i][j - 1] != '.'
                        && (right.count(dane[i][j - 1]) == 0 || dane[i][j - 1] == '#'))
                    || (i != 0 && j == 0 && dane[i + 1][j] != '.'
                        && (up.count(dane[i + 1][j]) == 0 || dane[i + 1][j] == '#'))
                    || (edge.count(i) == 0 && edge.count(j) == 0 && dane[i + 1][j] != '.' && dane[i][j - 1] != '.'
                        && (up.count(dane[i + 1][j]) == 0 || dane[i + 1][j] == '#')
                        && (right.count(dane[i][j - 1]) == 0 || dane[i][j - 1] == '#'))) {
                    dane[i][j] = 'L';
                    addedConnection = true;
                    //                    std::cout<<'.';
                    continue;
                }
            }
        }
    }
    int dots = 0;
    for (int i = 0; i < dane.size(); i++) {
        std::cout << dane[i] << "\n";
        for (int j = 0; j < dane[i].size(); j++) {
            if (dane[i][j] == '.') dots++;
        }
    }
    std::cout << dots << "\n";
    uint64_t count = 0;
    for (int i = 0; i < dane.size(); i++) {
        for (int j = 0; j < dane.size(); j++) {
            if (dane[i][j] != '.' && dane[i][j] != '#') {
                switch (dane[i][j]) {
                case '|':
                    count += 2 * (1 + i + 1000 * j);
                    break;
                case '-':
                    count += 3 * (1 + i + 1000 * j);
                    break;
                case 'F':
                    count += 5 * (1 + i + 1000 * j);
                    break;
                case '7':
                    count += 7 * (1 + i + 1000 * j);
                    break;
                case 'L':
                    count += 11 * (1 + i + 1000 * j);
                    break;
                case 'J':
                    count += 13 * (1 + i + 1000 * j);
                    break;
                }
            }
        }
    }
    std::cout << count << "\n";

    auto first = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> runtimeFirst = first - startTime;
    std::cout << "runtime first part: " << runtimeFirst.count() << "\n";

    // czesc druga
    int endings[140][140];
    memset(endings, 0, sizeof(endings));
    int endingNum = 3;
    for (int i = 0; i < 140; i++) {
        for (int j = 0; j < 140; j++) {
            if (dane[i][j] == '.') {
                endings[i][j] = 1;
            } else if (dane[i][j] == '#') {
                endings[i][j] = 2;
            } else {
                if (endings[i][j] == 0) {
                    find(i, j, endingNum, endings);
                    endingNum++;
                }
            }
        }
    }
    for (int i = 0; i < 140; i++) {
        for (int j = 0; j < 140; j++) {
            std::cout << std::setw(4) << endings[i][j];
        }
        std::cout << "\n";
    }
    std::cout << (endingNum - 3) * 2 << " " << totalEndings << "\n";

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> runtimeSecond = endTime - first;
    std::cout << "runtime second part: " << runtimeSecond.count() << " s\n";
    std::chrono::duration<double> runtimeSecs = endTime - startTime;
    std::cout << "runtime: " << runtimeSecs.count() << "\n";
}
