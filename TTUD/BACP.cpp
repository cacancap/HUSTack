#include <iostream>
#include <vector>
#include <climits>
#include <numeric>
#include <algorithm>
using namespace std;

int N, M;
vector<int> credits;
vector<vector<int>> A;
vector<vector<bool>> assigned;   // Check if a course was assigned to a specific period or not
vector<bool> used;               // Check if a course was assigned or not
vector<int> load;
vector<int> courseList;             // Containing the sorted courses (by some greedy criterias)
vector<vector<int>> prerequisites;  // adjacent list: to know prerequisite courses of each course. 
vector<int> numberOfConstraints;    // count number of constraints of each course
int best_max_load = INT_MAX;

int getMaxLoad(int N, int M){
    int max_load = 0;
    // Loop through each period & courses => calculate load.
    for (int period = 1; period <= M; period++){
        int cur_load = 0;
        for (int course = 1; course <= N; course++){
            if (assigned[course][period]){
                cur_load += credits[course];
            }
        }
        max_load = max(max_load, cur_load);
    }
    return max_load;
}

void assignCourse(int courseNumber, int periodNumber){
    if (assigned[courseNumber][periodNumber]) return; // Assigned before
    assigned[courseNumber][periodNumber] = true;
    load[periodNumber] += credits[courseNumber];
    used[courseNumber] = true;
}

void undoAssign(int courseNumber, int periodNumber){
    if (!assigned[courseNumber][periodNumber]) return; // Haven't assigned yet
    assigned[courseNumber][periodNumber] = false;
    load[periodNumber] -= credits[courseNumber];
    used[courseNumber] = false;
}

int findAssignedPeriod(int courseNumber){
    for (int period = 1; period <= M; period++){
        if (assigned[courseNumber][period]){
            return period;
        }
    }
    return -1;   // Error
}

bool checkPrerequisite(int courseNumber, int periodNumber){
    if (prerequisites[courseNumber].size() == 0) return true;   // No prer => true
    for (int prer : prerequisites[courseNumber]){
        if (!used[prer]) return false;  // If prer wasn't assigned => skip
        int assigned_period = findAssignedPeriod(prer);
        if (assigned_period >= periodNumber) return false;  // If prer wasn assigned to inproper period => skip
    }
    return true;
}

bool canAssign(int u, int period) {
    for (int v = 1; v <= N; v++) {
        if (!used[v]) continue; 
        int pv = findAssignedPeriod(v);
        if (A[v][u] == 1 && pv >= period) return false; 
        if (A[u][v] == 1 && period >= pv) return false; 
    }
    return true;
}

// Backtrack: call through each course. Inside, traverse through periods => check constraints => assign

void Backtrack(int curIdx, int rem_course){
    // Check the finish status
    if (rem_course == 0){
        best_max_load = min(best_max_load, getMaxLoad(assigned.size() - 1, assigned[0].size() - 1));
        return;
    }
	
	int nextCourse = courseList[curIdx + 1];
    // Traverse
    for (int period = 1; period <= M; period ++){
        if (canAssign(nextCourse, period)){
            assignCourse(nextCourse, period);
            Backtrack(curIdx + 1, rem_course - 1);
            undoAssign(nextCourse, period);
        }
    }
}

int main(){
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    cin >> N >> M;
    credits = vector<int> (N + 1);
    A = vector<vector<int>> (N + 1, vector<int> (N + 1));
    assigned = vector<vector<bool>> (N + 1, vector<bool>(M + 1, false));
    load = vector<int> (M + 1, 0);
    prerequisites = vector<vector<int>> (N + 1);
    courseList = vector<int> (N + 1);
    numberOfConstraints = vector<int> (N + 1, 0);
    used = vector<bool> (N + 1);

    for (int i = 1; i <= N; i++){
        cin >> credits[i];
    }

    for (int i = 1; i <= N; i++){
        for (int j = 1; j <= N; j++){
            cin >> A[i][j];
            if (A[i][j] == 1){
                prerequisites[j].push_back(i);
                numberOfConstraints[i]++;
            }
        }
    }
    iota(courseList.begin() + 1, courseList.end(), 1);
    sort(courseList.begin() + 1, courseList.end(), [&](int courseA, int courseB){
        return numberOfConstraints[courseA] > numberOfConstraints[courseB];
    });
	
    Backtrack(0, N);
    cout << best_max_load << endl;

    return 0;
}