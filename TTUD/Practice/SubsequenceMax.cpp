#include <iostream>
#include <vector>
using namespace std;

int MaxLeftMid(vector<int>& array, int left, int mid){
    int ans = array[mid], sum = 0;
    for (int i = mid; i >= left; i--){
        sum += array[i];
        ans = max(ans, sum);
    }
    return ans;
}

int MaxRightMid(vector<int>& array, int mid, int right){
    int ans = array[mid], sum = 0;
    for (int i = mid; i <= right; i++){
        sum += array[i];
        ans = max(ans, sum);
    }
    return ans;
}

int SubSeqMax(vector<int>& array, int left, int right){
    if (left == right) return array[left];
    int mid = (left + right) / 2;
    int wL = SubSeqMax(array, left, mid);
    int wR = SubSeqMax(array, mid + 1, right);
    int wM = MaxLeftMid(array, left, mid) + MaxRightMid(array, mid + 1, right);
    return max(max(wL, wR), wM);
}

int SubSeqMax_dp(vector<int>& array){
    vector<int> dp(array.size());
    dp[0] = array[0];
    int max_ans = 0;
    for (int i = 1; i < array.size(); i++){
        dp[i] = max(dp[i - 1] + array[i], array[i]);
        max_ans = max(max_ans, dp[i]);
    }
       
    return max_ans;
}

void printResult(vector<int>& array){
    for (int i : array) cout << i << " ";
    cout << endl;
}

int main(){
    // int n; cout << "Input your array size: "; cin >> n;
    vector<int> array = {-16, 7, -3, 0, -1, 5, -4};
    // for (int i = 0; i < n; i++){
    //     cin >> array[i];
    // }
    cout << "result1: " << SubSeqMax(array, 0, array.size() - 1) << endl;
    cout << "result2: " << SubSeqMax_dp(array) << endl;
    return 0;
}