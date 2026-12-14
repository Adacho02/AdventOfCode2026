#include "data.h"

std::vector<std::string> fill(std::vector<std::string> &region)
{
  std::vector<std::string> newRegion = {"###", "###", "###"};
  int check = 0;
  int newWalls = 1;
  int size = region.size() - 1;
  while (newWalls > 0)
  {
    newWalls = 0;
    for (int i = 1; i < size; i++)
    {
      for (int j = 1; j < region[i].size() - 1; j++)
      {
        if (region[i][j] == '.')
        {
          check = 0;
          if (region[i + 1][j] == '#')
            check++;
          if (region[i - 1][j] == '#')
            check++;
          if (region[i][j + 1] == '#')
            check++;
          if (region[i][j - 1] == '#')
            check++;
          if (check >= 3)
          {
            region[i][j] = '#';
            newWalls++;
          }
        }
      }
    }
  }
  check = 0;
  int mid = size / 2;
  if (region[0][mid - 1] == '#' && region[0][mid + 1] == '#' &&
      region[1][mid] == '#')
  {
    region[0][mid] = '#';
  }

  if (region[size][mid - 1] == '#' && region[size][mid + 1] == '#' &&
      region[size - 1][mid] == '#')
  {
    region[size][mid] = '#';
  }
  if (region[mid - 1][0] == '#' && region[mid + 1][0] == '#' &&
      region[mid][1] == '#')
  {
    region[mid][0] = '#';
  }
  if (region[mid - 1][size] == '#' && region[mid + 1][size] == '#' &&
      region[mid][size - 1] == '#')
  {
    region[mid][size] = '#';
  }
  if (region[1][mid] == '.')
  {
    newRegion[1][1] = '.';
    newRegion[0][1] = '.';
    check++;
  }
  if (region[size - 1][mid] == '.')
  {
    newRegion[1][1] = '.';
    newRegion[2][1] = '.';
    check++;
  }
  if (region[mid][1] == '.')
  {
    newRegion[1][1] = '.';
    newRegion[1][0] = '.';
    check++;
  }
  if (region[mid][size - 1] == '.')
  {
    newRegion[1][1] = '.';
    newRegion[1][2] = '.';
    check++;
  }
  // if(check==2){
  //   std::cout<<"-\n";
  // }else if(check==3){
  //   std::cout<<"T\n";
  // }else if(check==4){
  //   std::cout<<"X\n";
  // }
  return newRegion;
}
uint64_t partialCount(std::vector<std::string> &region, int x, int y, int lastx, int lasty)
{
  uint64_t count = 1;
  int check = 0;
  int i = x;
  int j = y;
  int tempi;
  int tempj;
  int lasti = lastx;
  int lastj = lasty;

  while (check < 2)
  {
    check = 0;
    tempi = i;
    tempj = j;
    if (region[i + 1][j] == '.' && !(i + 1 == lasti && j == lastj))
    {
      check++;
      tempi++;
    }
    if (region[i - 1][j] == '.' && !(i - 1 == lasti && j == lastj))
    {
      check++;
      tempi--;
    }
    if (region[i][j + 1] == '.' && !(i == lasti && j + 1 == lastj))
    {
      check++;
      tempj++;
    }
    if (region[i][j - 1] == '.' && !(i == lasti && j - 1 == lastj))
    {
      check++;
      tempj--;
    }
    lasti = i;
    lastj = j;
    i = tempi;
    j = tempj;
    count++;
    if (count > 100)
      check = 2;
  }
  return count;
}

void count(std::vector<std::vector<std::string>> regions,
           std::array<std::array<std::array<uint64_t, 8>, 36>, 8> &dist,
           int recursionCount)
{
  int count = 0;
  int check = 0;
  int addedDirections[4] = {0};
  for (int i = 0; i < 36; i++)
  {
    std::vector<std::string> &region = regions[i];
    int size = region.size() - 1;
    int mid = size / 2;
    check = 0;
    count = 0;
    for(int j=0;j<4;j++){
      addedDirections[j]=0;
    }
    if (region[1][mid] == '.')
      check++;
    if (region[size - 1][mid] == '.')
      check++;
    if (region[mid][1] == '.')
      check++;
    if (region[mid][size - 1] == '.')
      check++;

    if (check == 2)
    {
      for (int x = 0; x <= size; x++)
      {
        for (int y = 0; y <= size; y++)
        {
          if (region[x][y] == '.')
            count++;
        }
      }
      dist[recursionCount][i][0] = count;
    }
    if (check == 3)
    {
      if (region[mid][1] == '.')
      {
        addedDirections[0] = partialCount(region, mid, 1, mid, 0);
      }
      if (region[1][mid] == '.')
      {
        addedDirections[1] = partialCount(region, 1, mid, 0, mid);
      }
      if (region[mid][size - 1] == '.')
      {
        addedDirections[2] = partialCount(region, mid, size - 1, mid, size);
      }
      if (region[size - 1][mid] == '.')
      {
        addedDirections[3] = partialCount(region, size - 1, mid, size, mid);
      }
      // kolejnosc=J,-,7,|,L,F
      if (addedDirections[0] != 0 && addedDirections[1] != 0)
        dist[recursionCount][i][0] = addedDirections[0] + addedDirections[1];
      if (addedDirections[0] != 0 && addedDirections[2] != 0)
        dist[recursionCount][i][1] = addedDirections[0] + addedDirections[2];
      if (addedDirections[0] != 0 && addedDirections[3] != 0)
        dist[recursionCount][i][2] = addedDirections[0] + addedDirections[3];
      if (addedDirections[1] != 0 && addedDirections[2] != 0)
        dist[recursionCount][i][3] = addedDirections[1] + addedDirections[2];
      if (addedDirections[1] != 0 && addedDirections[3] != 0)
        dist[recursionCount][i][4] = addedDirections[1] + addedDirections[3];
      if (addedDirections[2] != 0 && addedDirections[3] != 0)
        dist[recursionCount][i][5] = addedDirections[2] + addedDirections[2];
    }
    std::cout << dane[i].key << "\n";
  }
}

void recursion(int k, std::vector<std::vector<std::string>> &newRegions)
{
  maps &region = dane[k];

  int sizeM = region.mundane.size();
  int sizeR = region.recursive.size();
  std::vector<std::string> newRegion(sizeM * sizeR);
  for (int x = 0; x < sizeR; x++)
  {
    for (int y = 0; y < sizeR; y++)
    {
      std::string c = std::string(1, region.recursive[x][y]);
      for (int i = 0; i < dane.size(); i++)
      {
        if (dane[i].key == c)
        {
          for (int j = 0; j < dane[i].mundane.size(); j++)
          {
            newRegion[sizeM * x + j].append(dane[i].mundane[j]);
          }
        }
      }
    }
  }
  newRegions.push_back(fill(newRegion));
  // std::cout<<k<<"\n";
  // for (int j = 0; j < newRegion.size(); j++) {
  //     std::cout << newRegion[j] << "\n";
  //   }
}

int main()
{
  auto start = std::chrono::high_resolution_clock::now();
  std::cout << std::fixed << std::setprecision(5);
  // pierwsza czesc
  std::vector<std::vector<std::string>> newRegions;
  std::vector<std::vector<std::string>> startRegions(dane.size());
  std::array<std::array<std::array<uint64_t, 8>, 36>, 8> dist = {0};
  for (int i = 0; i < dane.size(); i++)
  {
    newRegions.push_back(fill(dane[i].mundane));
  }
  for (int i = 0; i < dane.size(); i++)
  {
    startRegions[i] = dane[i].mundane;
    dane[i].mundane = newRegions[i];
  }
  for (int recursionCount = 0; recursionCount < 1; recursionCount++)
  {
    newRegions.clear();
    for (int i = 0; i < dane.size(); i++)
    {
      recursion(i, newRegions);
    }
    for (int i = 0; i < dane.size(); i++)
    {
      dane[i].mundane = newRegions[i];
    }
  }
  // dla kazdego symbolu policzyc dlugosc startowa i dlugosc po jednej rekursji

  count(startRegions, dist, 0);

  // pojedyncza rekursja

  // maps &region = dane[32];//T=21 /X: P=6, V=31, v=32

  // int sizeM = region.mundane.size();
  // int sizeR = region.recursive.size();
  // std::vector<std::string> newRegion(sizeM * sizeR);
  // for (int x = 0; x < sizeR; x++) {
  //   for (int y = 0; y < sizeR; y++) {
  //     std::string c = std::string(1, region.recursive[x][y]);
  //     for (int i = 0; i < dane.size(); i++) {
  //       if (dane[i].key == c) {
  //         for (int j = 0; j < dane[i].mundane.size(); j++) {
  //           newRegion[sizeM * x + j].append(dane[i].mundane[j]);
  //         }
  //       }
  //     }
  //   }
  // }
  // fill(newRegion);
  // for (int j = 0; j < newRegion.size(); j++) {
  //   std::cout << newRegion[j] << "\n";
  // }
  // for(int i = 1; i<newRegion.size();i+=3){
  //   for(int j=1;j<newRegion.size();j+=3){
  //     if(newRegion[i][j]=='.'){
  //       std::cout<<dane[32].recursive[(i-1)/3][(j-1)/3];
  //     }
  //   }
  // }

  // wypisanie regionow i countow

  for (int i = 0; i < dane.size(); i++)
  {
    std::cout << dane[i].key << "\n";
    for (int j = 0; j < startRegions[i].size(); j++)
    {
      std::cout << startRegions[i][j] << "\n";
    }
    int j = 0;
    while (j<6)
    {
      std::cout << dist[0][i][j] << " ";
      j++;
    }
    std::cout << "\n";
  }
  auto first = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> runtimeFirst = first - start;
  std::cout << "runtime first part: " << runtimeFirst.count() << "\n";
  // druga czesc

  //    auto end = std::chrono::high_resolution_clock::now();
  //    std::chrono::duration<double> runtimeSecond = end - first;
  //    std::cout << "runtime second part: " << runtimeSecond.count() << "
  //    s\n"; std::chrono::duration<double> runtimeSecs = end - start;
  //    std::cout << "runtime: " << runtimeSecs.count() << "\n";
  return 0;
}
