#include <iostream>
#include <vector>
#include <climits>
#include <queue>
using namespace std;
#define MAXN 5001;

int n, m;
vector<int> prices;     // Price to enter the i-th bus
vector<int> maxReach;   // Furthest hop that the i-th bus can reach.
vector<vector<bool>> adj;
vector<vector<int>> dist;
vector<int> dist_from_start;
vector<bool> visited;
int bestPrice = INT_MAX;

void add_edge(int nodeA, int nodeB){
    adj[nodeA].push_back(nodeB);
    adj[nodeB].push_back(nodeA);
}

void Dijkstra(){
    auto cmp = [](const pair<int, int>& a, const pair<int, int>& b){
        if (a.first != b.first) return a.first < b.first;
    };
    priority_queue<pair<int, int>> pq;
    for (int i = 1; i <= n; i++){
        pq.push({dist_from_start[i], 0});
    }
    for (int i = 1; i <= n; i++){
        
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    cin >> n;
    visited = vector<bool> (n + 1, false);
    prices = vector<int> (n + 1);
    adj = vector<vector<bool>> (n + 1);
    dist = vector<vector<int>> (n + 1, vector<int> (n + 1, 0));
    dist_from_start = vector<int> (n + 1, INT_MAX); dist_from_start[1] = 0; visited[1] = true;
    for (int i = 0; i < m; i++){
        int nodeA, nodeB; cin >> nodeA >> nodeB;
        add_edge(nodeA, nodeB);
    }

    return 0;
}