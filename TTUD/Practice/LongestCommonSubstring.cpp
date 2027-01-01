#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

string X = "abcb";
string Y = "bdcab";
vector<vector<int>> mem(X.size() + 1, vector<int> (Y.size() + 1, -1));

int LCS(int i, int j){
    if (i == 0 || j == 0) return 0;
    if (mem[i][j] != -1) return mem[i][j];
    int res = 0;
    if (X[i - 1] == Y[j - 1]){  // Last element is common => recurse to (i-1, j-1)
        res = max(res, 1 + LCS(i - 1, j - 1));
    } else {
        res = max(res, LCS(i - 1, j));
        res = max(res, LCS(i, j - 1));
    }
    mem[i][j] = res;
    return res;
}

int main(){
    cout << "Result: " << LCS(X.size(), Y.size()) << endl;


    return 0;
}