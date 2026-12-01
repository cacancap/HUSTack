#include <iostream>
#include <vector>
using namespace std;

int main(){
	int N; cin >> N;
	vector<int> groupSizes(N);
	// Input
	for (int i = 0; i < N; i++){
		cin >> groupSizes[i];
	}
	int t; cin >> t;
	
	int result = 0;
	for (int i = 0; i < N; i++){
		if (groupSizes[i] == t){
			result++;
		}
	}
	cout << result << endl;
	return 0;	
}