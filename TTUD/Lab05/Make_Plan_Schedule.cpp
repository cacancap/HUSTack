#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    // Tối ưu tốc độ nhập xuất (M lên tới 200,000)
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<int> d(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> d[i];
    }

    vector<vector<int>> adj(n + 1);
    vector<int> indeg(n + 1, 0);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v); // Cạnh có hướng: u xong mới được làm v
        indeg[v]++;          // Tăng số công việc mà v phải chờ
    }

    vector<int> start_time(n + 1, 0);
    queue<int> q;

    // Đưa tất cả các công việc không bị ràng buộc vào hàng đợi trước
    for (int i = 1; i <= n; i++) {
        if (indeg[i] == 0) {
            q.push(i);
        }
    }

    int ans = 0;

    // Sắp xếp Topo (Kahn) kết hợp Quy hoạch động
    while (!q.empty()) {
        int u = q.front();
        q.pop();

        int finish_u = start_time[u] + d[u];
        ans = max(ans, finish_u);

        for (int v : adj[u]) {
            // v chỉ được bắt đầu sau khi u hoàn thành
            start_time[v] = max(start_time[v], finish_u);
            indeg[v]--;

            // Khi mọi điều kiện tiên quyết của v đều đã xong
            if (indeg[v] == 0) {
                q.push(v);
            }
        }
    }

    cout << ans << "\n";

    return 0;
}