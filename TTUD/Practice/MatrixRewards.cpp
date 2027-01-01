#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int M, N, Xs, Ys, Xt, Yt;
vector<vector<int>> matrix;
vector<vector<bool>> visited;
int max_total_reward = 0;
int dX[4] = {0, -1, 0, 1};
int dY[4] = {1, 0, -1, 0};

// Check if the move is valid or not (inside matrix, and not collide)
bool isValid(int nextX, int nextY){
	if (nextX < 1 || nextX > M || nextY < 1 || nextY > N) return false;
	if (matrix[nextX][nextY] == 0) return false;
	return true;
}

bool canReach(){
	queue<pair<int, int>> q;
	vector<vector<bool>> marked(M + 1, vector<bool>(N + 1, false));
	q.push({Xs, Ys}); marked[Xs][Ys] = true;
	
	while (!q.empty()){
		pair<int, int> front = q.front();
		q.pop();
		
		// Check the finish status
		if (front.first == Xt && front.second == Yt){
			return true;
		}
			
		for (int i = 0; i < 4; i++){
			
			pair<int, int> nextHop = make_pair(front.first + dX[i], front.second + dY[i]);
			if (isValid(nextHop.first, nextHop.second) && !marked[nextHop.first][nextHop.second]){
				q.push(nextHop);
				marked[nextHop.first][nextHop.second] = true;
			}
		}
	}
	return false;
}

void Backtrack(int curReward, int curX, int curY, int count){
	if (curX == Xt && curY == Yt){
		max_total_reward = max(max_total_reward, curReward + matrix[Xt][Yt]);
		return;
	}
	if (count >= N * M) return;
	
	curReward += matrix[curX][curY];
//	cout << "moved: " << curX << ", " << curY << endl;
	// Traverse
	for (int i = 0; i < 4; i++){
		int nextX = curX + dX[i], nextY = curY + dY[i];
		if (isValid(nextX, nextY) && !visited[nextX][nextY]){	// If valid => backtrack
			visited[nextX][nextY] = true;
			Backtrack(curReward, nextX, nextY, count + 1);
			visited[nextX][nextY] = false;
		}
	}	
}

int main(){
	cin >> M >> N;
	cin >> Xs >> Ys >> Xt >> Yt;
	matrix = vector<vector<int>> (M + 1, vector<int> (N + 1));
	visited = vector<vector<bool>> (M + 1, vector<bool> (N + 1, false));

	// Input
	for (int i = 1; i <= M; i++){
		for (int j = 1; j <= N; j++){
			cin >> matrix[i][j];
		}	
	}	
	
	bool possible = canReach();
	if (!possible) {
		cout << "-1" << endl; return 0;
	}
	
	
	visited[Xs][Ys] = true;
	Backtrack(0, Xs, Ys, 0);
	cout << max_total_reward << endl;
	
	return 0;
}