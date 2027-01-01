#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int LongestIncSubseq(vector<int>& array){
    vector<int> maxlen_mem(array.size());
    // Initialize values
    for (int i = 0; i < array.size(); i++){
        maxlen_mem[i] = 1;
    }

    for (int i = 1; i < array.size(); i++){
        for (int j = 0; j < i; j++){
            if (array[j] < array[i]){
                maxlen_mem[i] = max(maxlen_mem[i], 1 + maxlen_mem[j]);
            }
        }
    }
    int ans = 1;
    for (int i = 0; i < array.size(); i++){
        ans = max(ans, maxlen_mem[i]);
    }
    return ans;
}

int main(){
    vector<int> array = {10, 20, 30, 40, 50, 25, 30, 35, 0, 1, 2, 3, 4, 5, 4};

    cout << "Result: " << LongestIncSubseq(array) << endl;
    return 0;
}