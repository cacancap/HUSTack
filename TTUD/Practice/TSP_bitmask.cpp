#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
const int INF = 1e9;

int n = 5;
vector<vector<int>> cost;
vector<vector<int>> mem;

bool belongsTo(int hop, int mask){
    return ((mask >> hop) & 1); 
}

void visitHop(int hop, int& mask){  // If the hop isn't visited, and want to insert to mask
    if ((mask >> hop) & 1 == 1) return;
    mask = mask | (1 << hop);
}

void undovisitHop(int hop, int& mask){  // If the hop is visited, and want to drop from mask
    if ((mask >> hop) & 1 == 0) return;
    mask = mask & ~(1 << hop);
}

int tsp_bitmask(int curHop, int mask){
    if (mask == (1 << n) - 1) return mem[curHop][mask] = cost[curHop][0];
    if (mem[curHop][mask] != -1) return mem[curHop][mask];
    int res = INF;
    for (int nextHop = 1; nextHop < n; nextHop++){
        if (!belongsTo(nextHop, mask)){
            res = min(res, tsp_bitmask(nextHop, mask | (1 << nextHop)) + cost[curHop][nextHop]);
        }
    }
    mem[curHop][mask] = res;
    return res;
}

void Trace(int curHop, int mask){
    cout << curHop << " -> ";
    if (mask == (1 << n) - 1) {
        cout << "0" << endl;
        return;
    }
    for (int nextHop = 1; nextHop < n; nextHop++){
        if (belongsTo(nextHop, mask)) continue;
        if (mem[curHop][mask] == mem[nextHop][mask | (1 << nextHop)] + cost[curHop][nextHop]){
            Trace(nextHop, mask | (1 << nextHop));
            break;
        }
    }
}

int main(){
    cout << "Input number of cities: "; cin >> n;
    cost = vector<vector<int>> (n, vector<int> (n, 0));
    mem = vector<vector<int>> (n, vector<int> (1 << n, -1));
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            cin >> cost[i][j];
        }
    }

    cout << "result: " << tsp_bitmask(0, 1) << endl;
    cout << "Optimal path: " << endl;
    Trace(0, 1);
    return 0;
}