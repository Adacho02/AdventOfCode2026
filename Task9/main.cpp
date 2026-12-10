#include "data.h"

int dataLength = dane.size() - 1;

void fill()
{
    bool addedConnection = true;
    std::unordered_set<char> right = {'-', 'F', 'L'};
    std::unordered_set<char> left = {'-', 'J', '7'};
    std::unordered_set<char> up = {'|', 'J', 'L'};
    std::unordered_set<char> down = {'|', 'F', '7'};
    std::unordered_set<int> edge = {0, dataLength};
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
}

int totalEndings = 0;
void scout(int x, int y, int i, int (&endings)[140][140])
{
    switch (dane[x][y]) {
    case '-':
        if (dane[x][y - 1] != '.' && dane[x][y + 1] != '.') {
            endings[x][y] = 3;
            if (endings[x][y - 1] != 3) {
                scout(x, y - 1, i, endings);
            }
            if (endings[x][y + 1] != 3) {
                scout(x, y + 1, i, endings);
            }
        } else {
            endings[x][y] = i;
            totalEndings++;
            if (endings[x][y - 1] == 0) {
                scout(x, y - 1, i, endings);
            }
            if (endings[x][y + 1] == 0) {
                scout(x, y + 1, i, endings);
            }
        }
        break;
    case '|':
        if (dane[x - 1][y] != '.' && dane[x + 1][y] != '.') {
            endings[x][y] = 3;
            if (endings[x - 1][y] != 3) {
                scout(x - 1, y, i, endings);
            }
            if (endings[x + 1][y] != 3) {
                scout(x + 1, y, i, endings);
            }
        } else {
            endings[x][y] = i;
            totalEndings++;
            if (endings[x - 1][y] == 0) {
                scout(x - 1, y, i, endings);
            }
            if (endings[x + 1][y] == 0) {
                scout(x + 1, y, i, endings);
            }
        }
        break;
    case 'F':
        if (dane[x + 1][y] != '.' && dane[x][y + 1] != '.') {
            endings[x][y] = 3;
            if (endings[x + 1][y] != 3) {
                scout(x + 1, y, i, endings);
            }
            if (endings[x][y + 1] != 3) {
                scout(x, y + 1, i, endings);
            }
        } else {
            endings[x][y] = i;
            totalEndings++;
            if (endings[x + 1][y] == 0) {
                scout(x + 1, y, i, endings);
            }
            if (endings[x][y + 1] == 0) {
                scout(x, y + 1, i, endings);
            }
        }
        break;
    case '7':
        if (dane[x][y - 1] != '.' && dane[x + 1][y] != '.') {
            endings[x][y] = 3;
            if (endings[x][y - 1] != 3) {
                scout(x, y - 1, i, endings);
            }
            if (endings[x + 1][y] != 3) {
                scout(x + 1, y, i, endings);
            }
        } else {
            endings[x][y] = i;
            totalEndings++;
            if (endings[x][y - 1] == 0) {
                scout(x, y - 1, i, endings);
            }
            if (endings[x + 1][y] == 0) {
                scout(x + 1, y, i, endings);
            }
        }
        break;
    case 'J':
        if (dane[x][y - 1] != '.' && dane[x - 1][y] != '.') {
            endings[x][y] = 3;
            if (endings[x][y - 1] != 3) {
                scout(x, y - 1, i, endings);
            }
            if (endings[x - 1][y] != 3) {
                scout(x - 1, y, i, endings);
            }
        } else {
            endings[x][y] = i;
            totalEndings++;
            if (endings[x][y - 1] == 0) {
                scout(x, y - 1, i, endings);
            }
            if (endings[x - 1][y] == 0) {
                scout(x - 1, y, i, endings);
            }
        }
        break;
    case 'L':
        if (dane[x][y + 1] != '.' && dane[x - 1][y] != '.') {
            endings[x][y] = 3;
            if (endings[x][y + 1] != 3) {
                scout(x, y + 1, i, endings);
            }
            if (endings[x - 1][y] != 3) {
                scout(x - 1, y, i, endings);
            }
        } else {
            endings[x][y] = i;
            totalEndings++;
            if (endings[x][y + 1] == 0) {
                scout(x, y + 1, i, endings);
            }
            if (endings[x - 1][y] == 0) {
                scout(x - 1, y, i, endings);
            }
        }
        break;
    }
}
void resetEndings(int (&endings)[140][140])
{
    memset(endings, 0, sizeof(endings));
    int endingNum = 4;
    totalEndings = 0;
    for (int i = 0; i < 140; i++) {
        for (int j = 0; j < 140; j++) {
            if (dane[i][j] == '.') {
                endings[i][j] = 1;
            } else if (dane[i][j] == '#') {
                endings[i][j] = 2;
            } else {
                if (endings[i][j] == 0) {
                    scout(i, j, endingNum, endings);
                    endingNum++;
                }
            }
        }
    }
}
void fillTricky(int (&endings)[140][140])
{
    std::unordered_set<char> right = {'-', 'F', 'L', '.'};
    std::unordered_set<char> left = {'-', 'J', '7', '.'};
    std::unordered_set<char> up = {'|', 'J', 'L', '.'};
    std::unordered_set<char> down = {'|', 'F', '7', '.'};
    std::unordered_set<int> edge = {0, dataLength};
    std::unordered_set<int> wideEdge = {0, dataLength, 1, dataLength - 1};
    std::unordered_set<int> gigaEdge = {0, dataLength, 1, dataLength - 1, 2, dataLength - 2};
    for (int i = 0; i < dane.size(); i++) {
        for (int j = 0; j < dane[i].size(); j++) {
            if (endings[i][j] > 3) {
                if (gigaEdge.count(i) == 0 && gigaEdge.count(j) == 0) {
                    if (endings[i][j + 3] == endings[i][j]) {
                        if (right.count(dane[i][j]) != 0 && left.count(dane[i][j + 3]) != 0 && endings[i][j + 1] == 1
                            && endings[i][j + 2] == 1) {
                            if (down.count(dane[i - 1][j + 1]) == 0 && down.count(dane[i - 1][j + 2]) == 0) {
                                dane[i][j + 1] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 1][j + 1]) == 0 && up.count(dane[i + 1][j + 2]) == 0) {
                                dane[i][j + 1] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i + 3][j] == endings[i][j]) {
                        if (down.count(dane[i][j]) != 0 && up.count(dane[i + 3][j]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 2][j] == 1) {
                            if (left.count(dane[i + 1][j + 1]) == 0 && left.count(dane[i + 2][j + 1]) == 0) {
                                dane[i + 1][j] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i + 1][j - 1]) == 0 && right.count(dane[i + 2][j - 1]) == 0) {
                                dane[i + 1][j] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i][j - 3] == endings[i][j]) {
                        if (left.count(dane[i][j]) != 0 && right.count(dane[i - 3][j]) != 0 && endings[i][j - 1] == 1
                            && endings[i][j - 2] == 1) {
                            if (down.count(dane[i - 1][j - 1]) == 0 && down.count(dane[i - 1][j - 2]) == 0) {
                                dane[i][j - 1] = 'F';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 1][j - 1]) == 0 && up.count(dane[i + 1][j - 2]) == 0) {
                                dane[i][j - 1] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i - 3][j] == endings[i][j]) {
                        if (up.count(dane[i][j]) != 0 && down.count(dane[i - 3][j]) != 0 && endings[i - 1][j] == 1
                            && endings[i - 2][j] == 1) {
                            if (left.count(dane[i - 1][j + 1]) == 0 && left.count(dane[i - 2][j + 1]) == 0) {
                                dane[i - 1][j] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i - 1][j - 1]) == 0 && right.count(dane[i - 2][j - 1]) == 0) {
                                dane[i + 1][j] = 'F';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                }
                if (wideEdge.count(i) == 0 && wideEdge.count(j) == 0) {
                    if (endings[i + 1][j] == endings[i][j]) {
                        if (right.count(dane[i][j]) != 0 && right.count(dane[i + 1][j]) != 0 && endings[i][j + 1] == 1
                            && endings[i + 1][j + 1] == 1) {
                            if (down.count(dane[i - 1][j + 1]) == 0) {
                                dane[i][j + 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 2][j + 1]) == 0) {
                                dane[i + 1][j + 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (left.count(dane[i][j + 2]) == 0) {
                                dane[i][j + 1] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (left.count(dane[i + 1][j + 2]) == 0) {
                                dane[i + 1][j + 1] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (left.count(dane[i][j]) != 0 && left.count(dane[i + 1][j]) != 0 && endings[i][j - 1] == 1
                            && endings[i + 1][j - 1] == 1) {
                            if (down.count(dane[i - 1][j - 1]) == 0) {
                                dane[i][j - 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 2][j - 1]) == 0) {
                                dane[i + 1][j - 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i][j - 2]) == 0) {
                                dane[i][j - 1] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i + 1][j - 2]) == 0) {
                                dane[i + 1][j - 1] = 'F';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i][j] == endings[i][j + 1]) {
                        if (down.count(dane[i][j]) != 0 && down.count(dane[i][j + 1]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 1][j + 1] == 1) {
                            if (left.count(dane[i + 1][j + 2]) == 0) {
                                dane[i + 1][j + 1] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i + 1][j - 1]) == 0) {
                                dane[i + 1][j] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 2][j]) == 0) {
                                dane[i + 1][j] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 2][j + 1]) == 0) {
                                dane[i + 1][j + 1] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (up.count(dane[i][j]) != 0 && up.count(dane[i][j + 1]) != 0 && endings[i - 1][j] == 1
                            && endings[i - 1][j + 1] == 1) {
                            if (right.count(dane[i - 1][j - 1]) == 0) {
                                dane[i - 1][j] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (left.count(dane[i - 1][j + 2]) == 0) {
                                dane[i - 1][j + 1] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (down.count(dane[i - 2][j]) == 0) {
                                dane[i - 1][j] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (down.count(dane[i - 2][j + 1]) == 0) {
                                dane[i - 1][j + 1] = 'F';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i][j] == endings[i + 1][j + 2]) {
                        if (right.count(dane[i][j]) != 0 && up.count(dane[i + 1][j + 2]) != 0 && endings[i][j + 1] == 1
                            && endings[i][j + 2] == 1) {
                            if (up.count(dane[i + 1][j + 1]) == 0) {
                                dane[i][j + 1] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (down.count(dane[i][j]) != 0 && left.count(dane[i + 1][j + 2]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 1][j + 1] == 1) {
                            if (down.count(dane[i][j + 1]) == 0) {
                                dane[i + 1][j + 1] = 'F';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i][j] == endings[i + 2][j + 1]) {
                        if (down.count(dane[i][j]) != 0 && left.count(dane[i + 2][j + 1]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 2][j] == 1) {
                            if (left.count(dane[i + 1][j + 1]) == 0) {
                                dane[i + 1][j] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (right.count(dane[i][j]) != 0 && up.count(dane[i + 2][j + 1]) != 0 && endings[i][j + 1] == 1
                            && endings[i + 1][j + 1] == 1) {
                            if (right.count(dane[i + 1][j]) == 0) {
                                dane[i + 1][j + 1] = 'F';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i][j] == endings[i + 2][j - 1]) {
                        if (down.count(dane[i][j]) != 0 && right.count(dane[i + 2][j - 1]) != 0
                            && endings[i + 1][j] == 1 && endings[i + 2][j] == 1) {
                            if (right.count(dane[i + 1][j - 1]) == 0) {
                                dane[i + 1][j] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (left.count(dane[i][j]) != 0 && up.count(dane[i + 2][j - 1]) != 0 && endings[i][j - 1] == 1
                            && endings[i + 1][j - 1] == 1) {
                            if (left.count(dane[i + 1][j]) == 0) {
                                dane[i + 1][j - 1] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i][j] == endings[i + 1][j - 2]) {
                        if (left.count(dane[i][j]) != 0 && up.count(dane[i + 1][j - 2]) != 0 && endings[i][j - 1] == 1
                            && endings[i][j - 2] == 1) {
                            if (up.count(dane[i + 1][j - 1]) == 0) {
                                dane[i][j - 1] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (down.count(dane[i][j]) != 0 && right.count(dane[i + 1][j - 2]) != 0
                            && endings[i + 1][j] == 1 && endings[i + 1][j - 1] == 1) {
                            if (down.count(dane[i][j - 1]) == 0) {
                                dane[i + 1][j - 1] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i - 1][j] == endings[i][j]) {
                        if (right.count(dane[i][j]) != 0 && right.count(dane[i - 1][j]) != 0 && endings[i][j + 1] == 1
                            && endings[i - 1][j + 1] == 1) {
                            if (up.count(dane[i + 1][j + 1]) == 0) {
                                dane[i][j + 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (down.count(dane[i - 2][j + 1]) == 0) {
                                dane[i - 1][j + 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (left.count(dane[i][j + 2]) == 0) {
                                dane[i][j + 1] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (left.count(dane[i - 1][j + 2]) == 0) {
                                dane[i - 1][j + 1] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (left.count(dane[i][j]) != 0 && left.count(dane[i - 1][j]) != 0 && endings[i][j - 1] == 1
                            && endings[i - 1][j - 1] == 1) {
                            if (up.count(dane[i + 1][j - 1]) == 0) {
                                dane[i][j - 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (down.count(dane[i - 2][j - 1]) == 0) {
                                dane[i - 1][j - 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i][j - 2]) == 0) {
                                dane[i][j - 1] = 'F';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i - 1][j - 2]) == 0) {
                                dane[i - 1][j - 1] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i][j] == endings[i][j - 1]) {
                        if (down.count(dane[i][j]) != 0 && down.count(dane[i][j - 1]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 1][j - 1] == 1) {
                            if (right.count(dane[i + 1][j - 2]) == 0) {
                                dane[i + 1][j - 1] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (left.count(dane[i + 1][j + 1]) == 0) {
                                dane[i + 1][j] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 2][j]) == 0) {
                                dane[i + 1][j] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 2][j - 1]) == 0) {
                                dane[i + 1][j - 1] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (up.count(dane[i][j]) != 0 && up.count(dane[i][j - 1]) != 0 && endings[i - 1][j] == 1
                            && endings[i - 1][j - 1] == 1) {
                            if (left.count(dane[i - 1][j + 1]) == 0) {
                                dane[i - 1][j] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i - 1][j - 2]) == 0) {
                                dane[i - 1][j - 1] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (down.count(dane[i - 2][j]) == 0) {
                                dane[i - 1][j] = 'F';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (down.count(dane[i - 2][j - 1]) == 0) {
                                dane[i - 1][j - 1] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i][j] == endings[i - 1][j + 2]) {
                        if (right.count(dane[i][j]) != 0 && down.count(dane[i - 1][j + 2]) != 0
                            && endings[i][j + 1] == 1 && endings[i][j + 2] == 1) {
                            if (down.count(dane[i - 1][j + 1]) == 0) {
                                dane[i][j + 1] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (up.count(dane[i][j]) != 0 && left.count(dane[i - 1][j + 2]) != 0 && endings[i - 1][j] == 1
                            && endings[i - 1][j + 1] == 1) {
                            if (up.count(dane[i][j + 1]) == 0) {
                                dane[i - 1][j + 1] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i][j] == endings[i - 2][j + 1]) {
                        if (up.count(dane[i][j]) != 0 && left.count(dane[i - 2][j + 1]) != 0 && endings[i - 1][j] == 1
                            && endings[i - 2][j] == 1) {
                            if (left.count(dane[i - 1][j + 1]) == 0) {
                                dane[i - 1][j] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (right.count(dane[i][j]) != 0 && down.count(dane[i - 2][j + 1]) != 0
                            && endings[i][j + 1] == 1 && endings[i - 1][j + 1] == 1) {
                            if (right.count(dane[i - 1][j]) == 0) {
                                dane[i - 1][j + 1] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i][j] == endings[i - 2][j - 1]) {
                        if (up.count(dane[i][j]) != 0 && right.count(dane[i - 2][j - 1]) != 0 && endings[i - 1][j] == 1
                            && endings[i - 2][j] == 1) {
                            if (right.count(dane[i - 1][j - 1]) == 0) {
                                dane[i - 1][j] = 'F';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (left.count(dane[i][j]) != 0 && down.count(dane[i - 2][j - 1]) != 0 && endings[i][j - 1] == 1
                            && endings[i - 1][j - 1] == 1) {
                            if (left.count(dane[i - 1][j]) == 0) {
                                dane[i - 1][j - 1] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i][j] == endings[i - 1][j - 2]) {
                        if (left.count(dane[i][j]) != 0 && down.count(dane[i - 1][j - 2]) != 0 && endings[i][j - 1] == 1
                            && endings[i][j - 2] == 1) {
                            if (down.count(dane[i - 1][j - 1]) == 0) {
                                dane[i][j - 1] = 'F';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (up.count(dane[i][j]) != 0 && right.count(dane[i - 1][j - 2]) != 0 && endings[i - 1][j] == 1
                            && endings[i - 1][j - 1] == 1) {
                            if (up.count(dane[i][j - 1]) == 0) {
                                dane[i - 1][j - 1] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                }
                //////////////
                if (i == 0) {
                    if (j < dataLength - 2 && endings[i][j] == endings[i][j + 3]) {
                        dane[i][j + 1] = '7';
                        fill();
                        resetEndings(endings);
                        continue;
                    }
                    if (endings[i + 1][j] == endings[i][j]) {
                        if (right.count(dane[i][j]) != 0 && right.count(dane[i + 1][j]) != 0 && j != dataLength
                            && endings[i][j + 1] == 1) {
                            dane[i][j + 1] = '-';
                            fill();
                            resetEndings(endings);
                            continue;
                        }
                        if (left.count(dane[i][j]) != 0 && left.count(dane[i + 1][j]) != 0 && j != 0
                            && endings[i][j - 1] == 1) {
                            dane[i][j - 1] = '-';
                            fill();
                            resetEndings(endings);
                            continue;
                        }
                    }
                    if (j != dataLength && endings[i][j] == endings[i][j + 1]) {
                        if (down.count(dane[i][j]) != 0 && down.count(dane[i][j + 1]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 1][j + 1] == 1) {
                            if (j == 0) {
                                dane[i + 1][j] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            } else if (j == dataLength - 1) {
                                dane[i + 1][j + 1] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            } else {
                                if (left.count(dane[i + 1][j + 2]) == 0) {
                                    dane[i + 1][j + 1] = '|';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (right.count(dane[i + 1][j - 1]) == 0) {
                                    dane[i + 1][j] = '|';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (up.count(dane[i + 2][j]) == 0) {
                                    dane[i + 1][j] = 'J';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (up.count(dane[i + 2][j + 1]) == 0) {
                                    dane[i + 1][j + 1] = 'L';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                            }
                        }
                    }
                }
                //////
                if (i == dataLength - 1) {
                    if (j < dataLength - 2) {
                        if (endings[i][j + 3] == endings[i][j]) {
                            if (right.count(dane[i][j]) != 0 && left.count(dane[i + 3][j]) != 0
                                && endings[i][j + 1] == 1 && endings[i][j + 2] == 1) {
                                if (down.count(dane[i - 1][j + 1]) == 0 && down.count(dane[i - 1][j + 2]) == 0) {
                                    dane[i][j + 1] = '7';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (up.count(dane[i + 1][j + 1]) == 0 && up.count(dane[i + 1][j + 2]) == 0) {
                                    dane[i][j + 1] = 'J';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                            }
                        }
                    }
                    if (endings[i + 1][j] == endings[i][j]) {
                        if (right.count(dane[i][j]) != 0 && right.count(dane[i + 1][j]) != 0 && j != dataLength
                            && endings[i][j + 1] == 1 && endings[i + 1][j + 1] == 1) {
                            dane[i + 1][j + 1] = '-';
                            fill();
                            resetEndings(endings);
                            continue;
                        }
                        if (left.count(dane[i][j]) != 0 && left.count(dane[i + 1][j]) != 0 && j != 0
                            && endings[i][j - 1] == 1 && endings[i + 1][j - 1] == 1) {
                            dane[i + 1][j - 1] = '-';
                            fill();
                            resetEndings(endings);
                            continue;
                        }
                    }
                    if (j != dataLength && endings[i][j] == endings[i][j + 1]) {
                        if (up.count(dane[i][j]) != 0 && up.count(dane[i][j + 1]) != 0 && endings[i - 1][j] == 1
                            && endings[i - 1][j + 1] == 1) {
                            if (j == 0) {
                                dane[i - 1][j] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            } else if (j == dataLength - 1) {
                                dane[i - 1][j + 1] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            } else {
                                if (right.count(dane[i - 1][j - 1]) == 0) {
                                    dane[i - 1][j] = '|';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (left.count(dane[i - 1][j + 2]) == 0) {
                                    dane[i - 1][j + 1] = '|';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (down.count(dane[i - 2][j]) == 0) {
                                    dane[i - 1][j] = '7';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (down.count(dane[i - 2][j + 1]) == 0) {
                                    dane[i - 1][j + 1] = 'F';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                            }
                        }
                    }
                }
                if (i == dataLength) {
                    if (j < dataLength - 2 && endings[i][j] == endings[i][j + 3]) {
                        dane[i][j + 1] = 'J';
                        fill();
                        resetEndings(endings);
                        continue;
                    }
                    if (j != dataLength && endings[i][j] == endings[i][j + 1]) {
                        if (j == 0) {
                            dane[i - 1][j] = '|';
                            fill();
                            resetEndings(endings);
                            continue;
                        } else if (j == dataLength - 1) {
                            dane[i - 1][j + 1] = '|';
                            fill();
                            resetEndings(endings);
                            continue;
                        } else {
                            if (up.count(dane[i][j]) != 0 && up.count(dane[i][j + 1]) != 0 && endings[i - 1][j] == 1
                                && endings[i - 1][j + 1] == 1) {
                                if (right.count(dane[i - 1][j - 1]) == 0) {
                                    dane[i - 1][j] = '|';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (left.count(dane[i - 1][j + 2]) == 0) {
                                    dane[i - 1][j + 1] = '|';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (down.count(dane[i - 2][j]) == 0) {
                                    dane[i - 1][j] = '7';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (down.count(dane[i - 2][j + 1]) == 0) {
                                    dane[i - 1][j + 1] = 'F';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                            }
                        }
                    }
                }
                if (i == 1) {
                    if (j < dataLength - 2 && endings[i][j + 3] == endings[i][j]) {
                        if (right.count(dane[i][j]) != 0 && left.count(dane[i + 3][j]) != 0 && endings[i][j + 1] == 1
                            && endings[i][j + 2] == 1) {
                            if (down.count(dane[i - 1][j + 1]) == 0 && down.count(dane[i - 1][j + 2]) == 0) {
                                dane[i][j + 1] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 1][j + 1]) == 0 && up.count(dane[i + 1][j + 2]) == 0) {
                                dane[i][j + 1] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (j < dataLength - 1 && endings[i + 1][j] == endings[i][j]) {
                        if (right.count(dane[i][j]) != 0 && right.count(dane[i + 1][j]) != 0 && endings[i][j + 1] == 1
                            && endings[i + 1][j + 1] == 1) {
                            if (down.count(dane[i - 1][j + 1]) == 0) {
                                dane[i][j + 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 2][j + 1]) == 0) {
                                dane[i + 1][j + 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (left.count(dane[i][j + 2]) == 0) {
                                dane[i][j + 1] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (left.count(dane[i + 1][j + 2]) == 0) {
                                dane[i + 1][j + 1] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (j > 1 && left.count(dane[i][j]) != 0 && left.count(dane[i + 1][j]) != 0
                            && endings[i][j - 1] == 1 && endings[i + 1][j - 1] == 1) {
                            if (down.count(dane[i - 1][j - 1]) == 0) {
                                dane[i][j - 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 2][j - 1]) == 0) {
                                dane[i + 1][j - 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i][j - 2]) == 0) {
                                dane[i][j - 1] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i + 1][j - 2]) == 0) {
                                dane[i + 1][j - 1] = 'F';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (j != dataLength && endings[i][j] == endings[i][j + 1]) {
                        if (j == 0) {
                            dane[i + 1][j] = '|';
                            fill();
                            resetEndings(endings);
                            continue;
                        } else if (j == dataLength - 1) {
                            dane[i + 1][j + 1] = '|';
                            fill();
                            resetEndings(endings);
                            continue;
                        } else {
                            if (down.count(dane[i][j]) != 0 && down.count(dane[i][j + 1]) != 0 && endings[i + 1][j] == 1
                                && endings[i + 1][j + 1] == 1) {
                                if (left.count(dane[i + 1][j + 2]) == 0) {
                                    dane[i + 1][j + 1] = '|';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (right.count(dane[i + 1][j - 1]) == 0) {
                                    dane[i + 1][j] = '|';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (up.count(dane[i + 2][j]) == 0) {
                                    dane[i + 1][j] = 'J';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (up.count(dane[i + 2][j + 1]) == 0) {
                                    dane[i + 1][j + 1] = 'L';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                            }
                        }
                    }
                }
                if (j == 0) {
                    if (i < dataLength - 2 && endings[i + 3][j] == endings[i][j]) {
                        if (down.count(dane[i][j]) != 0 && up.count(dane[i + 3][j]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 2][j] == 1) {
                            dane[i + 1][j] = 'L';
                            fill();
                            resetEndings(endings);
                            continue;
                        }
                    }
                    if (i != dataLength && endings[i + 1][j] == endings[i][j]) {
                        if (right.count(dane[i][j]) != 0 && right.count(dane[i + 1][j]) != 0 && endings[i][j + 1] == 1
                            && endings[i + 1][j + 1] == 1) {
                            if (i == 0) {
                                dane[i][j + 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            } else if (i == dataLength - 1) {
                                dane[i + 1][j + 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            } else {
                                if (down.count(dane[i - 1][j + 1]) == 0) {
                                    dane[i][j + 1] = '-';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (up.count(dane[i + 2][j + 1]) == 0) {
                                    dane[i + 1][j + 1] = '-';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (left.count(dane[i][j + 2]) == 0) {
                                    dane[i][j + 1] = 'J';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (left.count(dane[i + 1][j + 2]) == 0) {
                                    dane[i + 1][j + 1] = '7';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                            }
                        }
                    }
                    if (i != dataLength && endings[i][j] == endings[i][j + 1]) {
                        if (down.count(dane[i][j]) != 0 && down.count(dane[i][j + 1]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 1][j + 1] == 1) {
                            dane[i + 1][j] = '|';
                            fill();
                            resetEndings(endings);
                            continue;
                        }
                        if (i != 0 && up.count(dane[i][j]) != 0 && up.count(dane[i][j + 1]) != 0
                            && endings[i - 1][j] == 1 && endings[i - 1][j + 1] == 1) {
                            dane[i - 1][j] = '|';
                            fill();
                            resetEndings(endings);
                            continue;
                        }
                    }
                }
                /////
                if (j == 1) {
                    if (i < dataLength - 2 && endings[i + 3][j] == endings[i][j]) {
                        if (down.count(dane[i][j]) != 0 && up.count(dane[i + 3][j]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 2][j] == 1) {
                            if (left.count(dane[i + 1][j + 1]) == 0 && left.count(dane[i + 2][j + 1]) == 0) {
                                dane[i + 1][j] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i + 1][j - 1]) == 0 && right.count(dane[i + 2][j - 1]) == 0) {
                                dane[i + 1][j] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (i != dataLength && endings[i + 1][j] == endings[i][j]) {
                        if (right.count(dane[i][j]) != 0 && right.count(dane[i + 1][j]) != 0 && endings[i][j + 1] == 1
                            && endings[i + 1][j + 1] == 1) {
                            if (down.count(dane[i - 1][j + 1]) == 0) {
                                dane[i][j + 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 2][j + 1]) == 0) {
                                dane[i + 1][j + 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (left.count(dane[i][j + 2]) == 0) {
                                dane[i][j + 1] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (left.count(dane[i + 1][j + 2]) == 0) {
                                dane[i + 1][j + 1] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (endings[i][j] == endings[i][j + 1]) {
                        if (i < dataLength - 1 && down.count(dane[i][j]) != 0 && down.count(dane[i][j + 1]) != 0
                            && endings[i + 1][j] == 1 && endings[i + 1][j + 1] == 1) {
                            if (left.count(dane[i + 1][j + 2]) == 0) {
                                dane[i + 1][j + 1] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i + 1][j - 1]) == 0) {
                                dane[i + 1][j] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 2][j]) == 0) {
                                dane[i + 1][j] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 2][j + 1]) == 0) {
                                dane[i + 1][j + 1] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                        if (i > 1 && up.count(dane[i][j]) != 0 && up.count(dane[i][j + 1]) != 0
                            && endings[i - 1][j] == 1 && endings[i - 1][j + 1] == 1) {
                            if (right.count(dane[i - 1][j - 1]) == 0) {
                                dane[i - 1][j] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (left.count(dane[i - 1][j + 2]) == 0) {
                                dane[i - 1][j + 1] = '|';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (down.count(dane[i - 2][j]) == 0) {
                                dane[i - 1][j] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (down.count(dane[i - 2][j + 1]) == 0) {
                                dane[i - 1][j + 1] = 'F';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                }
                /////
                if (j == dataLength - 1) {
                    if (i < dataLength - 2 && endings[i + 3][j] == endings[i][j]) {
                        if (down.count(dane[i][j]) != 0 && up.count(dane[i + 3][j]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 2][j] == 1) {
                            if (left.count(dane[i + 1][j + 1]) == 0 && left.count(dane[i + 2][j + 1]) == 0) {
                                dane[i + 1][j] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i + 1][j - 1]) == 0 && right.count(dane[i + 2][j - 1]) == 0) {
                                dane[i + 1][j] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (i < dataLength - 1 && endings[i + 1][j] == endings[i][j]) {
                        if (left.count(dane[i][j]) != 0 && left.count(dane[i + 1][j]) != 0 && endings[i][j - 1] == 1
                            && endings[i + 1][j - 1] == 1) {
                            if (down.count(dane[i - 1][j - 1]) == 0) {
                                dane[i][j - 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 2][j - 1]) == 0) {
                                dane[i + 1][j - 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i][j - 2]) == 0) {
                                dane[i][j - 1] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i + 1][j - 2]) == 0) {
                                dane[i + 1][j - 1] = 'F';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                    if (i < dataLength && endings[i][j] == endings[i][j + 1]) {
                        if (down.count(dane[i][j]) != 0 && down.count(dane[i][j + 1]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 1][j + 1] == 1) {
                            dane[i + 1][j + 1] = '|';
                            fill();
                            resetEndings(endings);
                            continue;
                        }
                        if (i != 0 && up.count(dane[i][j]) != 0 && up.count(dane[i][j + 1]) != 0
                            && endings[i - 1][j] == 1 && endings[i - 1][j + 1] == 1) {
                            dane[i - 1][j + 1] = '|';
                            fill();
                            resetEndings(endings);
                            continue;
                        }
                    }
                }
                /////
                if (j == dataLength) {
                    if (i < dataLength - 2 && endings[i + 3][j] == endings[i][j]) {
                        if (down.count(dane[i][j]) != 0 && up.count(dane[i + 3][j]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 2][j] == 1) {
                            dane[i + 1][j] = 'J';
                            fill();
                            resetEndings(endings);
                            continue;
                        }
                    }
                    if (i != dataLength && endings[i + 1][j] == endings[i][j]) {
                        if (left.count(dane[i][j]) != 0 && left.count(dane[i + 1][j]) != 0 && endings[i][j - 1] == 1
                            && endings[i + 1][j - 1] == 1) {
                            if (i == 0) {
                                dane[i][j - 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            } else if (i == dataLength - 1) {
                                dane[i + 1][j - 1] = '-';
                                fill();
                                resetEndings(endings);
                                continue;
                            } else {
                                if (down.count(dane[i - 1][j - 1]) == 0) {
                                    dane[i][j - 1] = '-';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (up.count(dane[i + 2][j - 1]) == 0) {
                                    dane[i + 1][j - 1] = '-';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (right.count(dane[i][j - 2]) == 0) {
                                    dane[i][j - 1] = 'L';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                                if (right.count(dane[i + 1][j - 2]) == 0) {
                                    dane[i + 1][j - 1] = 'F';
                                    fill();
                                    resetEndings(endings);
                                    continue;
                                }
                            }
                        }
                    }
                }
                if (j == dataLength - 2) {
                    if (i < dataLength - 2 && endings[i + 3][j] == endings[i][j]) {
                        if (down.count(dane[i][j]) != 0 && up.count(dane[i + 3][j]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 2][j] == 1) {
                            if (left.count(dane[i + 1][j + 1]) == 0 && left.count(dane[i + 2][j + 1]) == 0) {
                                dane[i + 1][j] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i + 1][j - 1]) == 0 && right.count(dane[i + 2][j - 1]) == 0) {
                                dane[i + 1][j] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                }
                if (j == 2) {
                    if (i < dataLength - 2 && endings[i + 3][j] == endings[i][j]) {
                        if (down.count(dane[i][j]) != 0 && up.count(dane[i + 3][j]) != 0 && endings[i + 1][j] == 1
                            && endings[i + 2][j] == 1) {
                            if (left.count(dane[i + 1][j + 1]) == 0 && left.count(dane[i + 2][j + 1]) == 0) {
                                dane[i + 1][j] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (right.count(dane[i + 1][j - 1]) == 0 && right.count(dane[i + 2][j - 1]) == 0) {
                                dane[i + 1][j] = 'L';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                }
                if (i == 2) {
                    if (j < dataLength - 2 && endings[i][j + 3] == endings[i][j]) {
                        if (right.count(dane[i][j]) != 0 && left.count(dane[i + 3][j]) != 0 && endings[i][j + 1] == 1
                            && endings[i][j + 2] == 1) {
                            if (down.count(dane[i - 1][j + 1]) == 0 && down.count(dane[i - 1][j + 2]) == 0) {
                                dane[i][j + 1] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 1][j + 1]) == 0 && up.count(dane[i + 1][j + 2]) == 0) {
                                dane[i][j + 1] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                }
                if (i == dataLength - 2) {
                    if (j < dataLength - 2 && endings[i][j + 3] == endings[i][j]) {
                        if (right.count(dane[i][j]) != 0 && left.count(dane[i + 3][j]) != 0 && endings[i][j + 1] == 1
                            && endings[i][j + 2] == 1) {
                            if (down.count(dane[i - 1][j + 1]) == 0 && down.count(dane[i - 1][j + 2]) == 0) {
                                dane[i][j + 1] = '7';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                            if (up.count(dane[i + 1][j + 1]) == 0 && up.count(dane[i + 1][j + 2]) == 0) {
                                dane[i][j + 1] = 'J';
                                fill();
                                resetEndings(endings);
                                continue;
                            }
                        }
                    }
                }
                //////////////
                // if (endings[i + 1][j] == endings[i][j]) {
                //   if (right.count(dane[i][j]) != 0 &&
                //       right.count(dane[i + 1][j]) != 0 && endings[i][j + 1] == 1 &&
                //       endings[i + 1][j + 1] == 1) {
                //     if (down.count(dane[i - 1][j + 1]) == 0) {
                //       dane[i][j + 1] = '-';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //     if (up.count(dane[i + 2][j + 1]) == 0) {
                //       dane[i + 1][j + 1] = '-';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //     if (left.count(dane[i][j + 2]) == 0) {
                //       dane[i][j + 1] = 'J';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //     if (left.count(dane[i + 1][j + 2]) == 0) {
                //       dane[i + 1][j + 1] = '7';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //   }
                //   if (left.count(dane[i][j]) != 0 && left.count(dane[i + 1][j]) !=
                //   0
                //   &&
                //       endings[i][j - 1] == 1 && endings[i + 1][j - 1] == 1) {
                //     if (down.count(dane[i - 1][j - 1]) == 0) {
                //       dane[i][j - 1] = '-';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //     if (up.count(dane[i + 2][j - 1]) == 0) {
                //       dane[i + 1][j - 1] = '-';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //     if (right.count(dane[i][j - 2]) == 0) {
                //       dane[i][j - 1] = 'L';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //     if (right.count(dane[i + 1][j - 2]) == 0) {
                //       dane[i + 1][j - 1] = 'F';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //   }
                // }
                // if (endings[i][j] == endings[i][j + 1]) {
                //   if (down.count(dane[i][j]) != 0 && down.count(dane[i][j + 1]) !=
                //   0
                //   &&
                //       endings[i + 1][j] == 1 && endings[i + 1][j + 1] == 1) {
                //     if (left.count(dane[i + 1][j + 2]) == 0) {
                //       dane[i + 1][j + 1] = '|';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //     if (right.count(dane[i + 1][j - 1]) == 0) {
                //       dane[i + 1][j] = '|';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //     if (up.count(dane[i + 2][j]) == 0) {
                //       dane[i + 1][j] = 'J';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //     if (up.count(dane[i + 2][j + 1]) == 0) {
                //       dane[i + 1][j + 1] = 'L';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //   }
                //   if (up.count(dane[i][j]) != 0 && up.count(dane[i][j + 1]) != 0 &&
                //       endings[i - 1][j] == 1 && endings[i - 1][j + 1] == 1) {
                //     if (right.count(dane[i - 1][j - 1]) == 0) {
                //       dane[i - 1][j] = '|';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //     if (left.count(dane[i - 1][j + 2]) == 0) {
                //       dane[i - 1][j + 1] = '|';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //     if (down.count(dane[i - 2][j]) == 0) {
                //       dane[i - 1][j] = '7';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //     if (down.count(dane[i - 2][j + 1]) == 0) {
                //       dane[i - 1][j + 1] = 'F';
                //       fill();
                //       resetEndings(endings);
                //       continue;
                //     }
                //   }
                // }
                /////
            }
        }
    }
}

int main()
{
    auto startTime = std::chrono::high_resolution_clock::now();
    // czesc pierwsza
    fill();
    // for (int i = 0; i < dane.size(); i++) {
    //   std::cout << dane[i] << "\n";
    // }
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
    resetEndings(endings);
    int oldEndings = 1;
    while (oldEndings != totalEndings) {
        oldEndings = totalEndings;
        fillTricky(endings);
        std::cout << totalEndings << "\n";
    }
    dane[1][30] = 'F';
    fill();
    resetEndings(endings);
    oldEndings = 1;
    while (oldEndings != totalEndings) {
        oldEndings = totalEndings;
        fillTricky(endings);
        std::cout << totalEndings << "\n";
    }
    dane[1][43] = '7';
    fill();
    resetEndings(endings);
    oldEndings = 1;
    while (oldEndings != totalEndings) {
        oldEndings = totalEndings;
        fillTricky(endings);
        std::cout << totalEndings << "\n";
    }
    dane[2][3] = 'J';
    fill();
    resetEndings(endings);
    dane[70][138] = '-';
    fill();
    resetEndings(endings);
    oldEndings = 1;
    while (oldEndings != totalEndings) {
        oldEndings = totalEndings;
        fillTricky(endings);
        std::cout << totalEndings << "\n";
    }

    for (int i = 0; i < dane.size(); i++) {
        std::cout << dane[i] << "\n";
    }

    // for (int i = 0; i < 140; i++) {
    //   for (int j = 0; j < 140; j++) {
    //     if (dane[i][j] == '7' && dane[i + 1][j] == '#') {
    //       std::cout << i << " " << j << "\n";
    //     }
    //   }
    // }
    //     for (int i = 0; i < 140; i++) {
    //       for (int j = 0; j < 140; j++) {
    //         std::cout << endings[i][j] << ",";
    //       }
    //       std::cout << "\n";
    //     }

    count = 0;
    uint64_t lastCount = 0;
    for (uint64_t i = 0; i < dane.size(); i++) {
        // lastCount=count;
        for (uint64_t j = 0; j < dane.size(); j++) {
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
                default:
                    std::cout << "broken\n";
                }
            }
        }
        // std::cout<<count-lastCount<<"\n";
    }
    std::cout << totalEndings << "\n";
    std::cout << count << "\n";

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> runtimeSecond = endTime - first;
    std::cout << "runtime second part: " << runtimeSecond.count() << " s\n";
    std::chrono::duration<double> runtimeSecs = endTime - startTime;
    std::cout << "runtime: " << runtimeSecs.count() << "\n";
}
