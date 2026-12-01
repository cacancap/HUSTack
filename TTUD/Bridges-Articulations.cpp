#include <iostream>
#include <vector>

using namespace std;

int N, M;
vector<vector<int>> adj;
vector<int> num;
vector<int> low;
vector<bool> isJoint;
int timer = 1;
int bridges = 0;

void DFS(int u, int parent){
    num[u] = low[u] = timer; timer++;
    int children = 0;

    // Traverse through each child node
    for (int v : adj[u]){
        if (v == parent) continue;  // Skip the direct back edge

        if (num[v]){
            low[u] = min(low[u], num[v]);   // v was visited => (u -> v) is a back edge 
        } else {                            // v wasn't visited => u-> v is a tree edge
            children ++;
            DFS(v, u);
            low[u] = min(low[u], low[v]);

            if (low[v] > num[u]){
                bridges++;
            }

            // Check articulation (if u is not root)
            if (parent != 0 && low[v] >= num[u]){
                isJoint[u] = true;
            }
        }
    }
    // Check articulation (if u is root)
    if (parent == 0 && children >= 2){
        isJoint[u] = true;
    }
}

void add_edge(int nodeA, int nodeB){
    adj[nodeA].push_back(nodeB);
    adj[nodeB].push_back(nodeA);
}

int main(){
    cin >> N >> M;
    adj = vector<vector<int>> (N + 1);
    num = vector<int> (N + 1);
    low = vector<int> (N + 1);
    isJoint = vector<bool> (N + 1);
    for (int i = 0; i < M; i++){
        int nodeA, nodeB; cin >> nodeA >> nodeB;
        add_edge(nodeA, nodeB);
    }

    for (int i = 1; i <= N; i++){
        if (!num[i]){
            DFS(i, 0);
        }
    }

    int joints = 0; 
    for (int i = 1; i <= N; i++){
        if (isJoint[i]) joints++;
    }

    cout << joints << " " << bridges << endl;
    return 0;
}