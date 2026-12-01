#include <iostream>
#include <vector>

using namespace std;

int sliding_window(vector<int>& resources, int k){
	int total = 0;
	int curBlank = 0;
	// Initialize the window
	for (int i = 0; i < k; i++){
		if (resources[i] == 0) curBlank += 1;
	}
	// Traverse till the end
	int left_ptr = 0, right_ptr = k - 1;
	while (left_ptr < right_ptr && right_ptr < resources.size()){
		if (curBlank == k){
			total++;
		}
		// Check left ptr
		if (resources[left_ptr] == 0 && resources[left_ptr + 1] == 1) curBlank -= 1;
		
		
		// Check right ptr
		if (right_ptr + 1 < resources.size()){
			if (resources[right_ptr + 1] == 0){
				curBlank += 1;
			} else {
				if (curBlank > 0) curBlank -= 1;
			}
		}
		left_ptr += 1;
		right_ptr += 1;
	}
	// Return	
	return total;
}

int main(){
	int L, k; cin >> L >> k;
	cin.ignore();
	string line;
	getline(cin, line);
	vector<int> resources(L);
	for (int i = 0; i < L; i++){
		resources[i] = line[i] - '0';
	}
	cout << "result: " << sliding_window(resources, k) << endl;
	
	
	
	return 0;
}