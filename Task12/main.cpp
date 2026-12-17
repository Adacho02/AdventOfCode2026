#include "data.h"
std::unordered_set<std::string> Zero = {"f", "C", "H"};
std::unordered_set<std::string> Two = {"J", "k", "r", "t", "d", "W", "S", "B", "M", "h", "F", "T", "G", "s", "q", "N", "2", "b"};
std::unordered_set<std::string> Three = {"m", "p", "9", "D", "K", "w", "c", "n", "Q", "g", "R", "j"};
std::unordered_set<std::string> Four = {"P", "V", "v"};

std::vector<std::string> compress(std::vector<std::string> &region)
{
  std::vector<std::string> newRegion = {"###", "###", "###"};
  int size = region.size() - 1;
  int check = 0;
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
  return newRegion;
}

void fill(std::vector<std::string> &region)
{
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

  // if (check == 0)
  // {
  //   std::cout << "#\n";
  // }
  // else if (check == 2)
  // {
  //   std::cout << "-\n";
  // }
  // else if (check == 3)
  // {
  //   std::cout << "T\n";
  // }
  // else if (check == 4)
  // {
  //   std::cout << "X\n";
  // }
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
  }
  return count;
}

void count(std::vector<std::vector<std::string>> &regions,
           std::array<std::array<std::array<uint64_t, 8>, 36>, 20> &dist)
{
  int count = 0;
  for (int i = 0; i < 36; i++)
  {
    std::string key = dane[i].key;
    std::vector<std::string> &region = regions[i];
    int size = region.size() - 1;
    int mid = size / 2;
    count = 0;

    if (Two.count(key) != 0)
    {
      for (int x = 0; x <= size; x++)
      {
        for (int y = 0; y <= size; y++)
        {
          if (region[x][y] == '.')
            count++;
        }
      }
      dist[0][i][0] = count;
    }
    if (Three.count(key) != 0 || Four.count(key) != 0)
    {
      if (region[mid][1] == '.')
      {
        dist[0][i][1] = partialCount(region, mid, 1, mid, 0);
      }
      if (region[1][mid] == '.')
      {
        dist[0][i][2] = partialCount(region, 1, mid, 0, mid);
      }
      if (region[mid][size - 1] == '.')
      {
        dist[0][i][3] = partialCount(region, mid, size - 1, mid, size);
      }
      if (region[size - 1][mid] == '.')
      {
        dist[0][i][4] = partialCount(region, size - 1, mid, size, mid);
      }
      if (key == "P")
        dist[0][i][5] = 2;
      if (key == "V")
        dist[0][i][5] = 4;
      // kolejnosc=J,-,7,|,L,F
      // if (addedDirections[0] != 0 && addedDirections[1] != 0)
      //   dist[recursionCount][i][0] = addedDirections[0] + addedDirections[1];
      // if (addedDirections[0] != 0 && addedDirections[2] != 0)
      //   dist[recursionCount][i][1] = addedDirections[0] + addedDirections[2];
      // if (addedDirections[0] != 0 && addedDirections[3] != 0)
      //   dist[recursionCount][i][2] = addedDirections[0] + addedDirections[3];
      // if (addedDirections[1] != 0 && addedDirections[2] != 0)
      //   dist[recursionCount][i][3] = addedDirections[1] + addedDirections[2];
      // if (addedDirections[1] != 0 && addedDirections[3] != 0)
      //   dist[recursionCount][i][4] = addedDirections[1] + addedDirections[3];
      // if (addedDirections[2] != 0 && addedDirections[3] != 0)
      //   dist[recursionCount][i][5] = addedDirections[2] + addedDirections[2];
    }
  }
}

uint64_t partialCountRecursion(std::vector<std::string> &region, int x, int y, int lastx, int lasty, int idr, std::array<std::array<std::array<uint64_t, 8>, 36>, 20> &dist, int recursionCount)
{

  uint64_t count = 0;
  int check = 0;
  int i = x;
  int j = y;
  int tempi;
  int tempj;
  int lasti = lastx;
  int lastj = lasty;
  std::string symb;
  int id;

  while (check < 2)
  {
    symb = dane[idr].recursive[(i - 1) / 3][(j - 1) / 3];
    check = 0;
    tempi = i;
    tempj = j;
    for (int j = 0; j < 36; j++)
    {
      if (dane[j].key == symb)
      {
        id = j;
        break;
      }
    }
    if (region[i + 1][j] == '.' && !(i + 1 == lasti && j == lastj))
    {
      check++;
      tempi += 3;
    }
    if (region[i - 1][j] == '.' && !(i - 1 == lasti && j == lastj))
    {
      check++;
      tempi -= 3;
    }
    if (region[i][j + 1] == '.' && !(i == lasti && j + 1 == lastj))
    {
      check++;
      tempj += 3;
    }
    if (region[i][j - 1] == '.' && !(i == lasti && j - 1 == lastj))
    {
      check++;
      tempj -= 3;
    }
    if (check < 2)
    {
      if (region[i][j - 1] == '.')
      {
        if (region[i - 1][j] == '.')
        {
          if (dist[recursionCount - 1][id][0] != 0)
          {
            count += dist[recursionCount - 1][id][0];
            // std::cout << "J " << count << "\n";
          }
          else if (symb == "V" && recursionCount > 1)
          {
            count += dist[recursionCount - 1][id][1] + dist[recursionCount - 1][id][2] + dist[recursionCount - 1][id][5] - 1;
          }
          else
          {
            count += dist[recursionCount - 1][id][1] + dist[recursionCount - 1][id][2] - 1;
            // std::cout << "J " << count << "\n";
          }
        }
        else if (region[i][j + 1] == '.')
        {
          if (dist[recursionCount - 1][id][0] != 0)
          {
            count += dist[recursionCount - 1][id][0];
            // std::cout << "- " << count << "\n";
          }
          else if (dist[recursionCount - 1][id][5] != 0)
          {
            count += dist[recursionCount - 1][id][1] + dist[recursionCount - 1][id][3] + dist[recursionCount - 1][id][5] - 1;
          }
          else
          {
            count += dist[recursionCount - 1][id][1] + dist[recursionCount - 1][id][3] - 1;
            // std::cout << "- " << count << "\n";
          }
        }
        else
        {
          if (dist[recursionCount - 1][id][0] != 0)
          {
            count += dist[recursionCount - 1][id][0];
            // std::cout << "7 " << count << "\n";
          }
          else if (dist[recursionCount - 1][id][5] != 0 && !(symb == "V" && recursionCount > 1))
          {
            count += dist[recursionCount - 1][id][1] + dist[recursionCount - 1][id][4] + dist[recursionCount - 1][id][5] - 1;
          }
          else
          {
            count += dist[recursionCount - 1][id][1] + dist[recursionCount - 1][id][4] - 1;
            // std::cout << "7 " << count << "\n";
          }
        }
      }
      else if (region[i - 1][j] == '.')
      {
        if (region[i][j + 1] == '.')
        {
          if (dist[recursionCount - 1][id][0] != 0)
          {
            count += dist[recursionCount - 1][id][0];
            // std::cout << "L " << count << "\n";
          }
          else if (dist[recursionCount - 1][id][5] != 0 && !(symb == "V" && recursionCount > 1))
          {
            count += dist[recursionCount - 1][id][2] + dist[recursionCount - 1][id][3] + dist[recursionCount - 1][id][5] - 1;
          }
          else
          {
            count += dist[recursionCount - 1][id][2] + dist[recursionCount - 1][id][3] - 1;
            // std::cout << "L " << count << "\n";
          }
        }
        else
        {
          if (dist[recursionCount - 1][id][0] != 0)
          {
            count += dist[recursionCount - 1][id][0];
            // std::cout << "| " << count << "\n";
          }
          else if (dist[recursionCount - 1][id][5] != 0)
          {
            count += dist[recursionCount - 1][id][2] + dist[recursionCount - 1][id][4] + dist[recursionCount - 1][id][5] - 1;
          }
          else
          {
            count += dist[recursionCount - 1][id][2] + dist[recursionCount - 1][id][4] - 1;
            // std::cout << "| " << count << "\n";
          }
        }
      }
      else
      {
        if (dist[recursionCount - 1][id][0] != 0)
        {
          count += dist[recursionCount - 1][id][0];
          // std::cout << "F " << count << "\n";
        }
        else if (symb == "V" && recursionCount > 1)
        {
          count += dist[recursionCount - 1][id][3] + dist[recursionCount - 1][id][4] + dist[recursionCount - 1][id][5] - 1;
        }
        else
        {
          count += dist[recursionCount - 1][id][3] + dist[recursionCount - 1][id][4] - 1;
          // std::cout << "F " << count << "\n";
        }
      }
    }
    else
    {
      if (lasti == i && lastj == j - 1)
        count += dist[recursionCount - 1][id][1];
      else if (lasti == i - 1 && lastj == j)
        count += dist[recursionCount - 1][id][2];
      else if (lasti == i && lastj == j + 1)
        count += dist[recursionCount - 1][id][3];
      else if (lasti == i + 1 && lastj == j)
        count += dist[recursionCount - 1][id][4];
    }
    lasti = tempi - ((tempi - i) / 3);
    lastj = tempj - ((tempj - j) / 3);
    i = tempi;
    j = tempj;
  }
  return count;
}

void countRecursion(int recursionCount, std::vector<std::vector<std::string>> &regions, std::array<std::array<std::array<uint64_t, 8>, 36>, 20> &dist)
{
  uint64_t count = 0;
  int id = 0;
  std::string check;
  for (int i = 0; i < 36; i++)
  {
    std::string key = dane[i].key;
    std::vector<std::string> &region = regions[i];
    int size = region.size() - 1;
    int mid = size / 2;
    count = 0;

    if (Two.count(key) != 0)
    {
      for (int x = 1; x <= size; x += 3)
      {
        for (int y = 1; y <= size; y += 3)
        {
          if (region[x][y] == '.')
          {
            check = dane[i].recursive[(x - 1) / 3][(y - 1) / 3];
            for (int j = 0; j < 36; j++)
            {
              if (dane[j].key == check)
              {
                id = j;
                break;
              }
            }
            if (region[x][y - 1] == '.')
            {
              if (region[x - 1][y] == '.')
              {
                if (dist[recursionCount - 1][id][0] != 0)
                {
                  count += dist[recursionCount - 1][id][0];
                  // std::cout << "J " << count << "\n";
                }
                else if (check == "V" && recursionCount > 1)
                {
                  count += dist[recursionCount - 1][id][1] + dist[recursionCount - 1][id][2] + dist[recursionCount - 1][id][5] - 1;
                }
                else
                {
                  count += dist[recursionCount - 1][id][1] + dist[recursionCount - 1][id][2] - 1;
                  // std::cout << "J " << count << "\n";
                }
              }
              else if (region[x][y + 1] == '.')
              {
                if (dist[recursionCount - 1][id][0] != 0)
                {
                  count += dist[recursionCount - 1][id][0];
                  // std::cout << "- " << count << "\n";
                }
                else if (dist[recursionCount - 1][id][5] != 0)
                {
                  count += dist[recursionCount - 1][id][1] + dist[recursionCount - 1][id][3] + dist[recursionCount - 1][id][5] - 1;
                }
                else
                {
                  count += dist[recursionCount - 1][id][1] + dist[recursionCount - 1][id][3] - 1;
                  // std::cout << "- " << count << "\n";
                }
              }
              else
              {
                if (dist[recursionCount - 1][id][0] != 0)
                {
                  count += dist[recursionCount - 1][id][0];
                  // std::cout << "7 " << count << "\n";
                }
                else if (dist[recursionCount - 1][id][5] != 0 && !(check == "V" && recursionCount > 1))
                {
                  count += dist[recursionCount - 1][id][1] + dist[recursionCount - 1][id][4] + dist[recursionCount - 1][id][5] - 1;
                }
                else
                {
                  count += dist[recursionCount - 1][id][1] + dist[recursionCount - 1][id][4] - 1;
                  // std::cout << "7 " << count << "\n";
                }
              }
            }
            else if (region[x - 1][y] == '.')
            {
              if (region[x][y + 1] == '.')
              {
                if (dist[recursionCount - 1][id][0] != 0)
                {
                  count += dist[recursionCount - 1][id][0];
                  // std::cout << "L " << count << "\n";
                }
                else if (dist[recursionCount - 1][id][5] != 0 && !(check == "V" && recursionCount > 1))
                {
                  count += dist[recursionCount - 1][id][2] + dist[recursionCount - 1][id][3] + dist[recursionCount - 1][id][5] - 1;
                }
                else
                {
                  count += dist[recursionCount - 1][id][2] + dist[recursionCount - 1][id][3] - 1;
                  // std::cout << "L " << count << "\n";
                }
              }
              else
              {
                if (dist[recursionCount - 1][id][0] != 0)
                {
                  count += dist[recursionCount - 1][id][0];
                  // std::cout << "| " << count << "\n";
                }
                else if (dist[recursionCount - 1][id][5] != 0)
                {
                  count += dist[recursionCount - 1][id][2] + dist[recursionCount - 1][id][4] + dist[recursionCount - 1][id][5] - 1;
                }
                else
                {
                  count += dist[recursionCount - 1][id][2] + dist[recursionCount - 1][id][4] - 1;
                  // std::cout << "| " << count << "\n";
                }
              }
            }
            else
            {
              if (dist[recursionCount - 1][id][0] != 0)
              {
                count += dist[recursionCount - 1][id][0];
                // std::cout << "F " << count << "\n";
              }
              else if (check == "V" && recursionCount > 1)
              {
                count += dist[recursionCount - 1][id][3] + dist[recursionCount - 1][id][4] + dist[recursionCount - 1][id][5] - 1;
              }
              else
              {
                count += dist[recursionCount - 1][id][3] + dist[recursionCount - 1][id][4] - 1;
                // std::cout << "F " << count << "\n";
              }
            }
            // std::cout<<check<<" "<<count<<" ";
          }
        }
      }
      // std::cout<<"\n";
      dist[recursionCount][i][0] = count;
    }
    if (Three.count(key) != 0 || Four.count(key) != 0)
    {
      if (region[mid][1] == '.')
      {
        dist[recursionCount][i][1] = partialCountRecursion(region, mid, 1, mid, 0, i, dist, recursionCount);
      }
      if (region[1][mid] == '.')
      {
        dist[recursionCount][i][2] = partialCountRecursion(region, 1, mid, 0, mid, i, dist, recursionCount);
      }
      if (region[mid][size - 1] == '.')
      {
        dist[recursionCount][i][3] = partialCountRecursion(region, mid, size - 1, mid, size, i, dist, recursionCount);
      }
      if (region[size - 1][mid] == '.')
      {
        dist[recursionCount][i][4] = partialCountRecursion(region, size - 1, mid, size, mid, i, dist, recursionCount);
      }
      if (key == "P")
        dist[recursionCount][i][5] = dist[recursionCount - 1][18][4] + dist[recursionCount - 1][33][0] + dist[recursionCount - 1][12][1] + dist[recursionCount - 1][12][3] + dist[recursionCount - 1][18][1] - 2; // c4+20+w1+w3+c1
      if (key == "V")
      {
        dist[recursionCount][i][4] += dist[recursionCount - 1][6][5];
        dist[recursionCount][i][3] += dist[recursionCount - 1][6][5];
        dist[recursionCount][i][5] = dist[recursionCount - 1][6][2] + dist[recursionCount - 1][7][4] + dist[recursionCount - 1][7][3] + dist[recursionCount - 1][27][1] + dist[recursionCount - 1][27][3] + dist[recursionCount - 1][8][1] + dist[recursionCount - 1][8][3] + dist[recursionCount - 1][21][0] + dist[recursionCount - 1][6][1] - 4; // P2+D4+D3+R1+R3+K1+K3+T0+P1
      }
      if (key == "p")
        dist[recursionCount][i][4] += dist[recursionCount - 1][6][5];
      if (key == "D" || key == "c")
        dist[recursionCount][i][1] += dist[recursionCount - 1][6][5];
      if (key == "w")
        dist[recursionCount][i][3] += dist[recursionCount - 1][6][5];
      if (key == "v")
        dist[recursionCount][i][5] = dist[recursionCount - 1][6][5];
      if (key == "9")
        dist[recursionCount][i][2] += dist[recursionCount - 1][32][5];
      if (key == "j")
        dist[recursionCount][i][1] += dist[recursionCount - 1][32][5];
    }
  }
}

void recursion(int recursionCount, std::vector<std::vector<std::string>> &newRegions, std::array<std::array<std::array<uint64_t, 8>, 36>, 20> &dist)
{
  std::vector<std::vector<std::string>> tempRegions;
  for (int k = 0; k < dane.size(); k++)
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
    fill(newRegion);
    tempRegions.push_back(newRegion);
  }
  countRecursion(recursionCount, tempRegions, dist);

  for (int i = 0; i < dane.size(); i++)
  {
    // if (dane[i].key == "T")
    // {
    //   std::cout << dane[i].key << " ";
    //   for (int j = 0; j < tempRegions[i].size(); j++)
    //   {
    //     std::cout << tempRegions[i][j] << "\n";
    //   }
    //   int j = 0;
    //   while (j < 6)
    //   {
    //     std::cout << dist[recursionCount][i][j] << " ";
    //     j++;
    //   }
    //   std::cout << "\n";
    // }

    newRegions.push_back(compress(tempRegions[i]));
  }
}

int main()
{
  auto start = std::chrono::high_resolution_clock::now();
  std::cout << std::fixed << std::setprecision(5);
  // pierwsza czesc
  std::vector<std::vector<std::string>> newRegions;
  std::vector<std::vector<std::string>> startRegions(dane.size());
  std::array<std::array<std::array<uint64_t, 8>, 36>, 20> dist = {0};
  for (int i = 0; i < dane.size(); i++)
  {
    fill(dane[i].mundane);
    newRegions.push_back(compress(dane[i].mundane));
  }
  for (int i = 0; i < dane.size(); i++)
  {
    startRegions[i] = dane[i].mundane;
    dane[i].mundane = newRegions[i];
  }
  count(startRegions, dist);
  //  for (int i = 0; i < dane.size(); i++)
  // {
  //   std::cout << dane[i].key << "\n";
  //   for (int j = 0; j < dane[i].mundane.size(); j++)
  //   {
  //     std::cout << dane[i].mundane[j] << "\n";
  //   }
  //   int j = 0;
  //   while (j < 6)
  //   {
  //     std::cout << dist[0][i][j] << " ";
  //     j++;
  //   }
  //   std::cout << "\n";
  // }
  for (int recursionCount = 1; recursionCount < 10; recursionCount++)
  {
    newRegions.clear();

    recursion(recursionCount, newRegions, dist);

    for (int i = 0; i < dane.size(); i++)
    {
      dane[i].mundane = newRegions[i];
    }
  }

  // dla kazdego symbolu policzyc dlugosc startowa i dlugosc po jednej rekursji

  // pojedyncza rekursja
  int symb = 29;
  maps &region = dane[symb]; // T=21 /X: P=6, V=31, v=32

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
  fill(newRegion);
  for (int i = 1; i < newRegion.size(); i += 3)
  {
    for (int j = 1; j < newRegion.size(); j += 3)
    {
      if (newRegion[i][j] == '.')
      {
        newRegion[i][j] = dane[symb].recursive[(i - 1) / 3][(j - 1) / 3];
      }
    }
  }
  for (int j = 0; j < newRegion.size(); j++)
  {
    std::cout << newRegion[j] << "\n";
  }

  // wypisanie regionow i countow

  for (int i = 0; i < dane.size(); i++)
  {
    std::cout << dane[i].key << " ";
    // for (int j = 0; j < startRegions[i].size(); j++)
    // {
    //   std::cout << startRegions[i][j] << "\n";
    // }
    int j = 0;
    while (j < 6)
    {
      std::cout << dist[9][i][j] << " ";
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
