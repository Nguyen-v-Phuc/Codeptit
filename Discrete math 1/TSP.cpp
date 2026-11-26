#include <bits/stdc++.h>
using namespace std;
#define ll long long

int n, min_cost = INT_MAX;
int cnt = 1;
vector<ll> choose(105), best(105);
vector<vector<int>> mat(105, vector<int>(105, 0));
bool vis[105];
vector<vector<int>> bestPath;
void Try(int i, int cur_cost)
{
    if(cur_cost >= min_cost) return;
    if(i > n) {
        vector<int> path(choose.begin() + 1, choose.begin() + n + 1);
        ll total = cur_cost + mat[choose[n]][1];
        if(total < min_cost) {
            min_cost = total;
            for(int j = 1; j <= n; j++) { // don't need this
                best[j] = choose[j]; // don't need this
            }
            bestPath.clear();
            bestPath.push_back(path);
        }
        else if(total == min_cost) {
            cnt++;
            bestPath.push_back(path);
        }
        return;
    }

    for(int j = 2; j <= n; j++) {
        if(!vis[j]) {
            vis[j] = true;
            choose[i] = j;
            Try(i + 1, cur_cost + mat[choose[i-1]][j]);
            vis[j] = false;
        }
    }
}

int main() 
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n;
    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= n; j++) {
            cin >> mat[i][j];
        }
    }
    choose[1] = 1;
    vis[1] = true;

    Try(2, 0);

    cout << min_cost << " " << cnt << "\n";
    // for(int i = 1; i <= n; i++) {
    //     cout << best[i] << " ";
    // }

    for(int i = 0; i < (int)bestPath.size(); i++) {
        for(int j = 0; j < (int)bestPath[i].size(); j++) {
            cout << bestPath[i][j] << " ";
        }
        cout << "\n";
    }

    return 0;
}
