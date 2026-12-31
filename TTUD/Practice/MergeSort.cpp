#include <iostream>
#include <vector>
using namespace std;

void Merge(vector<int>& array, vector<int>& temp, int left, int mid, int right){
    int p1 = left, p2 = mid + 1, p = left;
    
    while (p1 <= mid && p2 <= right){
        if (array[p2] < array[p1]){
            temp[p++] = array[p2++];
        } else {
            temp[p++] = array[p1++];
        }
    }

    while (p1 <= mid){
        temp[p++] = array[p1++];
    }
    while (p2 <= right){
        temp[p++] = array[p2++];
    }

    for (int i = left; i <= right; i++){
        array[i] = temp[i];
    }
}

void MergeSort(vector<int>& array, vector<int>& temp, int left, int right){
    if (left < right){
        int mid = (left + right) / 2;
        MergeSort(array, temp, left, mid);
        MergeSort(array, temp, mid + 1, right);
        Merge(array, temp, left, mid, right);
    }
}

void printResult(vector<int>& array){
    for (int i : array) cout << i << " ";
    cout << endl;
}

int main(){
    int n; cout << "input array size: "; cin >> n;
    vector<int> array(n);
    for (int i = 0; i < n; i++){
        cin >> array[i];
    }
    vector<int> temp(array.size());
    MergeSort(array, temp, 0, array.size() - 1);
    printResult(array);
    return 0;
}