#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int INF = 1e9;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<vector<int>> grid(m, vector<int>(n));
    int start_r = -1, start_c = -1;
    int end_r = -1, end_c = -1;
    vector<pair<int, int>> shops;

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> grid[i][j];
            if (grid[i][j] == 2) {
                start_r = i;
                start_c = j;
            } else if (grid[i][j] == 3) {
                end_r = i;
                end_c = j;
            } else if (grid[i][j] == 4) {
                shops.push_back({i, j});
            }
        }
    }

    auto bfs = [&](int sr, int sc) {
        vector<vector<int>> dist(m, vector<int>(n, INF));
        queue<pair<int, int>> q;
        q.push({sr, sc});
        dist[sr][sc] = 0;

        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();

            for (int i = 0; i < 4; ++i) {
                int nr = r + dx[i];
                int nc = c + dy[i];

                if (nr >= 0 && nr < m && nc >= 0 && nc < n && grid[nr][nc] != 1) {
                    if (dist[nr][nc] == INF) {
                        dist[nr][nc] = dist[r][c] + 1;
                        q.push({nr, nc});
                    }
                }
            }
        }
        return dist;
    };

    vector<vector<int>> dist2 = bfs(start_r, start_c);
    vector<vector<int>> dist3 = bfs(end_r, end_c);

    int min_dist = INF;
    for (auto shop : shops) {
        int r = shop.first;
        int c = shop.second;
        if (dist2[r][c] != INF && dist3[r][c] != INF) {
            min_dist = min(min_dist, dist2[r][c] + dist3[r][c]);
        }
    }

    cout << min_dist << "\n";

    return 0;
}
