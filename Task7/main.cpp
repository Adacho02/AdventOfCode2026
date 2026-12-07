#include "data.h"

std::array<int, 2> find(std::string toFind, int depth)
{
    std::array<int, 2> location = {0, 0};
    if (depth >= 100) return {1000000, 1000000};
    for (std::vector<std::string> thing : dane) {
        if (thing[0] == toFind) {
            if (thing[1] == "at") {
                location[0] = std::stoi(thing[2]);
                location[1] = std::stoi(thing[3]);
                return location;
            } else if (thing[1] == "between") {
                std::array<int, 2> location1 = find(thing[2], depth + 1);
                std::array<int, 2> location2 = find(thing[3], depth + 1);
                location[0] = (location1[0] + location2[0]) / 2;
                location[1] = (location1[1] + location2[1]) / 2;
                return location;
            } else {
                std::array<int, 2> location1 = find(thing[4], depth + 1);
                location[0] = location1[0] + std::stoi(thing[1]);
                location[1] = location1[1] + std::stoi(thing[2]);
                return location;
            }
        }
    }

    //    std::cout << "broken\n" << toFind << "\n";
    return {1000000, 1000000};
};

void preprocess(std::vector<std::vector<std::string>>& known, std::unordered_set<std::string>& symbolSet)
{
    std::vector<std::string> newKnown;
    std::array<int, 2> location = {0, 0};
    for (std::vector<std::string> thing : dane) {
        newKnown.clear();
        if (thing[1] == "at") {
            location[0] = std::stoi(thing[2]);
            location[1] = std::stoi(thing[3]);
            if ((location[0] < 100000) && (location[1] < 100000) && (symbolSet.count(thing[0]) == 0)) {
                newKnown.push_back(thing[0]);
                newKnown.push_back(std::to_string(location[0]));
                newKnown.push_back(std::to_string(location[1]));
                known.push_back(newKnown);
                symbolSet.insert(thing[0]);
            }
        } else if (thing[1] == "between") {
            std::array<int, 2> location1 = find(thing[2], 1);
            std::array<int, 2> location2 = find(thing[3], 1);
            location[0] = (location1[0] + location2[0]) / 2;
            location[1] = (location1[1] + location2[1]) / 2;
            if ((location1[0] < 100000) && (location1[1] < 100000) && (location2[0] < 100000) && (location2[1] < 100000)
                && (symbolSet.count(thing[0]) == 0)) {
                newKnown.push_back(thing[0]);
                newKnown.push_back(std::to_string(location[0]));
                newKnown.push_back(std::to_string(location[1]));
                known.push_back(newKnown);
                symbolSet.insert(thing[0]);
            }
        } else {
            std::array<int, 2> location1 = find(thing[4], 1);
            location[0] = location1[0] + std::stoi(thing[1]);
            location[1] = location1[1] + std::stoi(thing[2]);
            if ((location1[0] < 100000) && (location1[1] < 100000) && (symbolSet.count(thing[0]) == 0)) {
                newKnown.push_back(thing[0]);
                newKnown.push_back(std::to_string(location[0]));
                newKnown.push_back(std::to_string(location[1]));
                known.push_back(newKnown);
                symbolSet.insert(thing[0]);
            }
        }
    }
}

void lookFor(std::string toFind,
             std::vector<std::vector<std::string>>& known,
             std::unordered_set<std::string>& symbolSet,
             std::unordered_set<std::string>& needed)
{
    std::unordered_set<std::string> newSymbols = {};
    std::vector<std::string> newKnown;
    std::vector<std::vector<std::string>> knownAdd;
    std::array<int, 2> location = {0, 0};
    std::array<int, 2> location2 = {0, 0};
    bool check = false;
    while (symbolSet.size() < 306 /*symbolSet.count(toFind) == 0*/) {
        newSymbols.clear();
        knownAdd.clear();
        for (std::vector<std::string> thing : dane) {
            newKnown.clear();
            check = false;
            if (thing.size() == 5) {
                if ((symbolSet.count(thing[0]) != 0) && (symbolSet.count(thing[4]) == 0)) {
                    for (int i = 0; i < known.size(); i++) {
                        if (known[i][0] == thing[0]) {
                            newKnown.clear();
                            newKnown.push_back(thing[4]);
                            newKnown.push_back(std::to_string(std::stoi(known[i][1]) - std::stoi(thing[1])));
                            newKnown.push_back(std::to_string(std::stoi(known[i][2]) - std::stoi(thing[2])));
                            knownAdd.push_back(newKnown);
                            newSymbols.insert(thing[4]);
                            std::cout << "from4\n";
                        }
                    }
                } else if ((symbolSet.count(thing[4]) != 0) && (symbolSet.count(thing[0]) == 0)) {
                    for (int i = 0; i < known.size(); i++) {
                        if (known[i][0] == thing[4]) {
                            newKnown.clear();
                            newKnown.push_back(thing[0]);
                            newKnown.push_back(std::to_string(std::stoi(known[i][1]) + std::stoi(thing[1])));
                            newKnown.push_back(std::to_string(std::stoi(known[i][2]) + std::stoi(thing[2])));
                            knownAdd.push_back(newKnown);
                            newSymbols.insert(thing[0]);
                            std::cout << "from0\n";
                        }
                    }
                }
            } else if ((thing.size() == 4) && (thing[1] != "at")) {
                if (symbolSet.count(thing[3]) != 0 && symbolSet.count(thing[0]) != 0
                    && symbolSet.count(thing[2]) == 0) {
                    for (int i = 0; i < known.size(); i++) {
                        if (known[i][0] == thing[0]) {
                            location[0] = std::stoi(known[i][1]);
                            location[1] = std::stoi(known[i][2]);
                        }
                        if (known[i][0] == thing[3]) {
                            location2[0] = std::stoi(known[i][1]);
                            location2[1] = std::stoi(known[i][2]);
                        }
                    }
                    newKnown.clear();
                    newKnown.push_back(thing[2]);
                    newKnown.push_back(std::to_string((location[0] - location2[0]) + location[0]));
                    newKnown.push_back(std::to_string((location[1] - location2[1]) + location[1]));
                    knownAdd.push_back(newKnown);
                    newSymbols.insert(thing[2]);
                    std::cout << "between2\n";
                } else if ((symbolSet.count(thing[2]) != 0) && (symbolSet.count(thing[0]) != 0)
                           && (symbolSet.count(thing[3]) == 0)) {
                    for (int i = 0; i < known.size(); i++) {
                        if (known[i][0] == thing[0]) {
                            location[0] = std::stoi(known[i][1]);
                            location[1] = std::stoi(known[i][2]);
                        }
                        if (known[i][0] == thing[2]) {
                            location2[0] = std::stoi(known[i][1]);
                            location2[1] = std::stoi(known[i][2]);
                        }
                    }
                    newKnown.clear();
                    newKnown.push_back(thing[3]);
                    newKnown.push_back(std::to_string((location[0] - location2[0]) + location[0]));
                    newKnown.push_back(std::to_string((location[1] - location2[1]) + location[1]));
                    knownAdd.push_back(newKnown);
                    newSymbols.insert(thing[3]);
                    std::cout << "between3\n";
                } else if (symbolSet.count(thing[2]) != 0 && symbolSet.count(thing[3]) != 0
                           && symbolSet.count(thing[0]) == 0) {
                    for (int i = 0; i < known.size(); i++) {
                        if (known[i][0] == thing[2]) {
                            location[0] = std::stoi(known[i][1]);
                            location[1] = std::stoi(known[i][2]);
                        }
                        if (known[i][0] == thing[3]) {
                            location2[0] = std::stoi(known[i][1]);
                            location2[1] = std::stoi(known[i][2]);
                        }
                    }
                    newKnown.clear();
                    newKnown.push_back(thing[0]);
                    newKnown.push_back(std::to_string((location[0] + location2[0]) / 2));
                    newKnown.push_back(std::to_string((location[1] + location2[1]) / 2));
                    knownAdd.push_back(newKnown);
                    newSymbols.insert(thing[0]);
                    std::cout << "between0\n";
                }
            }
        }
        for (int i = 0; i < knownAdd.size(); i++) {
            known.push_back(knownAdd[i]);
        }
        symbolSet.merge(newSymbols);
        //        std::cout << symbolSet.size() << "\n";
    }
}

void neededForX(std::unordered_set<std::string>& needed)
{
    std::unordered_set<std::string> newSymbols = {};
    int oldSize = 0;
    int newSize = needed.size();
    while ((newSize - oldSize) > 0) {
        oldSize = needed.size();
        for (std::vector<std::string> thing : dane) {
            if (thing.size() == 5) {
                if (needed.count(thing[0]) != 0 || needed.count(thing[4]) != 0) {
                    newSymbols.insert(thing[0]);
                    newSymbols.insert(thing[4]);
                }
            }
            if (thing.size() == 4 && thing[1] != "at") {
                if (needed.count(thing[0]) != 0 || needed.count(thing[2]) != 0 || needed.count(thing[3]) != 0) {
                    newSymbols.insert(thing[0]);
                    newSymbols.insert(thing[2]);
                    newSymbols.insert(thing[3]);
                }
            }
        }
        needed.merge(newSymbols);
        newSize = needed.size();
    }
}

int main()
{
    auto startTime = std::chrono::high_resolution_clock::now();
    // pierwsza czesc
    std::array<int, 2> result = find("SHOVEL", 1);
    std::cout << "x " << result[0] << " y " << result[1] << "\n";

    auto first = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> runtimeFirst = first - startTime;
    std::cout << "runtime first part: " << runtimeFirst.count() << "\n";

    // czesc druga
    std::vector<std::vector<std::string>> known = {};
    std::unordered_set<std::string> symbolSet = {};
    std::unordered_set<std::string> needed = {"X"};
    neededForX(needed);
    preprocess(known, symbolSet);

    std::cout << known.size() << "\n";
    std::cout << symbolSet.size() << "\n";
    lookFor("X", known, symbolSet, needed);

    for (std::vector<std::string> symb : known) {
        if (symb[0] == "X") {
            std::cout << "x " << symb[1] << " y " << symb[2] << "\n";
        }
    }

    //        int count=0;
    //        for(std::string symb : needed){
    //        	for(int i =0; i <known.size();i++){
    //        		if(known[i][0]==symb){
    //        			std::cout<<symb<<" "<<known[i][1]<<" "<<known[i][2]<<"\n";
    //        			count++;
    //        			continue;
    //        		}
    //        	}
    //        }
    //        std::cout<<needed.size()<<" "<<count<<"\n";

    for (std::vector<std::string> thing : dane) {
        int count = 0;
        for (int i = 0; i < thing.size(); i++) {
            if (symbolSet.count(thing[i]) != 0) {
                count++;
            }
        }
        if (count == 1 && thing.size() == 5) {
            std::cout << thing[0] << " " << thing[1] << " " << thing[2] << " " << thing[3] << " " << thing[4] << "\n";
        }
        if (count == 2 && thing.size() == 4) {
            std::cout << thing[0] << " " << thing[1] << " " << thing[2] << " " << thing[3] << "\n";
        }
        if (count == 0 && thing.size() == 4) {
            std::cout << thing[0] << " " << thing[1] << " " << thing[2] << " " << thing[3] << "\n";
        }
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> runtimeSecond = endTime - first;
    std::cout << "runtime second part: " << runtimeSecond.count() << " s\n";
    std::chrono::duration<double> runtimeSecs = endTime - startTime;
    std::cout << "runtime: " << runtimeSecs.count() << "\n";
}
