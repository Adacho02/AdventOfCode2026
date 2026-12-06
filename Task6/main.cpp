#include "data.h"

int main()
{
    auto startTime = std::chrono::high_resolution_clock::now();
    std::cout << std::fixed << std::setprecision(5);

    //czesc pierwsza
    std::vector<int> cleanData[2027];
    std::regex pattern(R"(\d+)");
    std::unordered_set<int> remainingNumbers;
    for(int i=0;i<dane.size();i++){
        auto begin = std::sregex_iterator(dane[i].begin(), dane[i].end(), pattern);
        auto end = std::sregex_iterator();
        int pivot = std::stod(begin->str());
        remainingNumbers.insert(pivot);

        for (std::sregex_iterator j = ++begin; j != end; j++) {
            int x=std::stod(j->str());
            cleanData[pivot].push_back(x);       
            cleanData[x].push_back(pivot);
            remainingNumbers.insert(x);
        }
    }
    std::unordered_set<int> toRemove;
    std::unordered_set<int> nextRemove;
    std::unordered_set<int> numbers=remainingNumbers;
    for(int i=0;i<2027;i++){
        if(cleanData[i].size()==2){
            toRemove.insert(i);
        }
    }
    while(remainingNumbers.size()>1){
        for(int num : toRemove){
            remainingNumbers.erase(num);
            for(int i=0;i<cleanData[num].size();i++){
                if(remainingNumbers.contains(cleanData[num][i])){
                    nextRemove.insert(cleanData[num][i]);
                }                
            }
        }
        toRemove=nextRemove;
        nextRemove.clear();
    }
    for(int num:remainingNumbers){
        std::cout<<"number in the middle: "<<num<<"\n";
    }
    
    auto first = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> runtimeFirst = first - startTime;
    std::cout << "runtime first part: " << runtimeFirst << "\n";

    //czesc druga
    int result[2];
    int numberToFind=2026;
    int distances[3]={1,1,1};
    std::vector<std::vector<int>> known = {{1,47,30},{2,29,59},{3,56,35}};
    std::vector<int> nextKnown;
    std::unordered_set<int> currentNeighbors;
    std::unordered_set<int> nextNeighbors;
    int possibilities=0;
    int minimum_known_size=3;
    while(1){
        possibilities=0;
        for(int number:numbers){
            for(int x=1;x<=3;x++){
                currentNeighbors.clear();
                nextNeighbors.clear();
                for(int i=0;i<cleanData[x].size();i++){
                    currentNeighbors.insert(cleanData[x][i]);
                }
                while(1){
                    distances[x-1]++;
                    for(int num : currentNeighbors){
                        for(int i=0;i<cleanData[num].size();i++){
                            nextNeighbors.insert(cleanData[num][i]);
                        }
                    }
                    if(nextNeighbors.contains(number)) break;
                    currentNeighbors=nextNeighbors;
                    nextNeighbors.clear();
                };
            }
            nextKnown.clear();
            for(int x=0;x<100;x++){
                for(int y=0;y<100;y++){
                    if(((std::abs(x-47)+std::abs(y-30))==distances[0])&&((std::abs(x-29)+std::abs(y-59))==distances[1])&&((std::abs(x-56)+std::abs(y-35))==distances[2])){
                        nextKnown.push_back(number);
                        nextKnown.push_back(x);
                        nextKnown.push_back(y);
                    }
                }
            }      
            if(nextKnown.size()==3&&number>3){
                known.push_back(nextKnown);
            }
            for(int i=0;i<3;i++){
                distances[i]=1;
            }
            if(known.size()==minimum_known_size)break;
        }
        
        int distanceToNumber=1;

        for(int x=0;x<known.size();x++){
            distanceToNumber=1;
            currentNeighbors.clear();
            nextNeighbors.clear();
            for(int i=0;i<cleanData[known[x][0]].size();i++){
                currentNeighbors.insert(cleanData[known[x][0]][i]);
            }
            while(1){
                distanceToNumber++;
                for(int num : currentNeighbors){
                    for(int i=0;i<cleanData[num].size();i++){
                        nextNeighbors.insert(cleanData[num][i]);
                    }
                }
                if(nextNeighbors.contains(numberToFind)) break;
                currentNeighbors=nextNeighbors;
                nextNeighbors.clear();
            };
            known[x].push_back(distanceToNumber);
        }

        bool possible=false;
        for(int x=0;x<100;x++){
            for(int y=0;y<100;y++){
                possible=true;
                for(std::vector check : known){
                    if((std::abs(x-check[1])+std::abs(y-check[2]))!=check[3]){
                        possible=false;
                        continue;
                    }
                }
                if(possible==true){
                    possibilities++;
                    result[0]=x;
                    result[1]=y;
                }
            }
        }
        if(possibilities==1)break;
        minimum_known_size++;
    }
    std::cout<<"Location of "<<numberToFind<<": "<<result[0]<<" "<<result[1]<<"\n";
    

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> runtimeSecond = endTime - first;
    std::cout << "runtime second part: " << runtimeSecond << " s\n";
    std::chrono::duration<double> runtimeSecs = endTime - startTime;
    std::cout << "runtime: " << runtimeSecs << "\n";
}