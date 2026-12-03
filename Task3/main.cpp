#include "data.h"

int main()
{
    std::clock_t start = std::clock();
    int size = 141;
    // czesc do liczenia bez obrotow
    boost::multiprecision::uint256_t check;
    int squares = 0;
    for (int pivotRow = 0; pivotRow < size - 1; pivotRow++) {
        for (int compareRow = pivotRow + 1; compareRow < size; compareRow++) {
            check = dane[pivotRow] & dane[compareRow];
            int sumOfOnes = 0;
            std::vector<int> matchPositions;
            matchPositions.clear();
            for (int x = 0; x < size; x++) {
                if ((check & (boost::multiprecision::uint256_t(1) << (size - 1 - x))) != 0) {
                    sumOfOnes++;
                    matchPositions.push_back(x);
                }
            }
            //            std::cout <<sumOfOnes << "\n";
            if (matchPositions.size() >= 2) {
                for (int x = 0; x < matchPositions.size() - 1; x++) {
                    for (int y = x + 1; y < matchPositions.size(); y++) {
                        int diff = matchPositions[y] - matchPositions[x];
                        if (diff == compareRow - pivotRow) squares++;
                    }
                }
            }
        }
    }
    std::cout << squares << "\n";
    // czesc do liczenia z obrotami
    int weirdSquares = 0;
    for (int pivotRow = 0; pivotRow < size - 1; pivotRow++) {
        for (int pos = 1; pos < size - 1; pos++) {
            if ((dane[pivotRow] & (boost::multiprecision::uint256_t(1) << (size - 1 - pos))) != 0) {
                for (int xOffset = 1; xOffset < size; xOffset++) {
                    for (int yOffset = 1; yOffset < size; yOffset++) {
                        if ((pivotRow + xOffset + yOffset >= size) || (pos - yOffset < 0) || (pos + xOffset >= size)) {
                            continue;
                        }
                        if (((dane[pivotRow + yOffset]
                              & (boost::multiprecision::uint256_t(1) << (size - 1 - (pos + xOffset))))
                             != 0)
                            && ((dane[pivotRow + xOffset]
                                 & (boost::multiprecision::uint256_t(1) << (size - 1 - (pos - yOffset))))
                                != 0)
                            && ((dane[pivotRow + xOffset + yOffset]
                                 & (boost::multiprecision::uint256_t(1) << (size - 1 - (pos + (xOffset - yOffset)))))
                                != 0)) {
                            weirdSquares++;
                        }
                    }
                }
            }
        }
    }
    std::cout << weirdSquares << "\n";
    std::cout << squares + weirdSquares << "\n";
    std::clock_t end = std::clock();
    double runtimeSecs = double(end - start) / CLOCKS_PER_SEC;

    std::cout << "runtime: " << runtimeSecs << " s\n";
    return 0;
}
