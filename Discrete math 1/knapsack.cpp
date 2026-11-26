#include <bits/stdc++.h>
using namespace std;
#define ll long long

int n, k, cnt = 1;
vector<ll> w(105), v(105);
vector<int> choose(25), best(25);
ll maxSum = -1;
vector<vector<int>> bestPick;

void Try(int pos, ll cur_sum, ll cur_weight) {
    if(pos > n) {
        vector<int> path(choose.begin() + 1, choose.begin() + n + 1);
        if(cur_sum > maxSum) {
            maxSum = cur_sum;

            bestPick.clear();
            bestPick.push_back(path);
        }
        else if(cur_sum == maxSum) {
            cnt++;
            bestPick.push_back(path);
        }
        return;
    }

    // Option 1: Pick the current item (if it fits)
    if(cur_weight + w[pos] <= k) {
        choose[pos] = 1;
        Try(pos + 1, cur_sum + v[pos], cur_weight + w[pos]);
    }

    // Option 2: Skip the current item
    choose[pos] = 0;
    Try(pos + 1, cur_sum, cur_weight);
}

int main()
{
    cin >> n >> k;
    for(int i = 1; i <= n; i++) {
        cin >> w[i] >> v[i];
    }

    Try(1, 0, 0);

    cout << maxSum << " " << cnt << "\n";
    // for(int i = 1; i <= n; i++) {
    //     cout << best[i] << " ";
    // }

    for(int i = 0; i < (int)bestPick.size(); i++) {
        for(int j = 0; j < (int)bestPick[i].size(); j++) {
            cout << bestPick[i][j] << " ";
        }
        cout << "\n";
    }
    return 0;
}
