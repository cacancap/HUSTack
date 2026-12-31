#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> D = {0, 1, 2, 5, 10};;
vector<vector<int>> mem;
const int INF = 1e9;

// Initialize mem values
void preprocess(int n, int x){
    for (int val = 0; val <= x; val++){
        mem[0][val] = INF;
    }
    for (int i = 0; i <= n; i++){
        mem[i][0] = 0;
    }
    
}

int MinCoin(int i, int x){
    if (x == 0) return 0;
    if (i == 0 || x < 0) return INF;
    if (mem[i][x] != -1) return mem[i][x];
    int res = min(MinCoin(i - 1, x), 1 + MinCoin(i, x - D[i])); 
    return mem[i][x] = res;
}

void Trace(int i, int x){
    if (x <= 0 || i == 0) return;
    if (x - D[i] >= 0 && mem[i][x] == 1 + mem[i][x - D[i]]){
        cout << D[i] << " ";
        Trace(i, x - D[i]);
    } else {
        Trace(i - 1, x);
    }
}

int main(){
    int n = 4;

    int x; cout << "Input your coin value x: "; cin >> x;
    mem = vector<vector<int>> (n + 1, vector<int>(x + 1, -1));
    preprocess(n, x);   
    cout << "Result: " << MinCoin(n, x) << endl;
    Trace(n, x);
    return 0;
}