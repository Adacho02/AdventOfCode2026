#include <iostream>
#include <ctime>
#include <vector>
#include <functional>
#include <cstdint>
#include <cmath>
#include <unordered_set>

//[*8] [oct] [0->9] [*7] [/2] [1->9] [bksp] [3] [2]
uint32_t Times8(uint32_t num){
    return num*8;
}

uint32_t Oct(uint32_t num){
    uint32_t oct=0;
    int i=1;
    while(1){
        int mod=num%(int)(pow(8,i))/((int)pow(8,i-1));
        num-=mod*(int)pow(8,i-1); 
        oct+=(int)pow(10,i-1)*mod;
        if(num==0){
            return oct;
        }
        i++;
        
    }
}

uint32_t Replace0(uint32_t num){
    if(num==0){
        return 9;
    }
    for(int i=1; i<=(log10(num)+1);i++){
        if(num%((int)pow(10,i))-num%((int)pow(10,i-1))==0){
            num+=9*(int)pow(10,i-1);
        }
    }
    return num;
}

uint32_t Times7(uint32_t num){
    return num*7;
}

uint32_t Divide(uint32_t num){
    return num/2;
}

uint32_t Replace1(uint32_t num){
    if(num==0){
        return 0;
    }
    for(int i=1; i<=(log10(num)+1);i++){
        if(num%((int)pow(10,i))-num%((int)pow(10,i-1))==(int)pow(10,i-1)){
            num+=8*(int)pow(10,i-1);
        }
    }
    return num;
}

uint32_t Backspace(uint32_t num){
    return (num-(num%10))/10;
}

uint32_t Append3(uint32_t num){
    return num*10+3;
}

uint32_t Append2(uint32_t num){
    return num*10+2;
}

int main()
{
    std::clock_t start = std::clock();
    // pierwsza czesc
    std::unordered_set<uint32_t> list={0};
    std::vector<uint32_t> toAdd;
    uint32_t check;
    std::vector<std::function<uint32_t(uint32_t)>> buttons={Times8, Oct, Replace0, Times7,Divide,Replace1,Backspace,Append3,Append2};
    for(int i=0;i<3;i++){
        for(uint32_t num : list){
            for(std::function<uint32_t(uint32_t)> func : buttons){
                check=func(num);
                if(!list.contains(check)){
                    toAdd.push_back(check);
                }
            }
        }
        for(int j=0;j<toAdd.size();j++){
            if(!list.contains(toAdd[j])){
                    list.insert(toAdd[j]);
                }
        }
        toAdd.clear();
    }
    uint32_t sum=0;
    for(uint32_t num : list){
        sum+=num;
    }
    std::cout<<"sum part one: "<<sum<<"\n";

    std::clock_t first = std::clock();
    double runtimeFirst = double(first - start) / CLOCKS_PER_SEC;
    std::cout << "runtime first part: " << runtimeFirst << " s\n";
    // druga czesc
    bool somethingNew=true;
    while(somethingNew==true){
        somethingNew=false;
        for(uint32_t num : list){
            for(std::function<uint32_t(uint32_t)> func : buttons){
                check=func(num);
                if(check>9999){
                    continue;
                }
                if(!list.contains(check)){
                    somethingNew=true;
                    toAdd.push_back(check);
                }
            }
        }
        for(int j=0;j<toAdd.size();j++){
            if(!list.contains(toAdd[j])){
                    list.insert(toAdd[j]);
                }
        }
        toAdd.clear();
    }
    sum=0;
    for(uint32_t num : list){
        sum+=num;
    }
    std::cout<<"sum part two: "<<sum<<"\n";

    std::clock_t end = std::clock();
    double runtimeSecond = double(end - first) / CLOCKS_PER_SEC;
    std::cout << "runtime second part: " << runtimeSecond << " s\n";
    double runtimeSecs = double(end - start) / CLOCKS_PER_SEC;
    std::cout << "runtime: " << runtimeSecs << " s\n";
    return 0;
}