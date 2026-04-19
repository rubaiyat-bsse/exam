#include <bits/stdc++.h>
using namespace std;

static const int INF = 1e9;

map<char, pair<int,int>> pos = {
    {'1',{0,0}}, {'2',{0,1}}, {'3',{0,2}},
    {'4',{1,0}}, {'5',{1,1}}, {'6',{1,2}},
    {'7',{2,0}}, {'8',{2,1}}, {'9',{2,2}},
    {'*',{3,0}}, {'0',{3,1}}, {'#',{3,2}}
};

double dist(char a, char b) {
    auto [x1,y1] = pos[a];
    auto [x2,y2] = pos[b];
    double d = sqrt((x1-x2)*(x1-x2) + (y1-y2)*(y1-y2));
    return round(d * 2.0) / 2.0;
}

double dp[105][12][12];
bool vis[105][12][12];
vector<char> digits;

vector<char> keys = {'0','1','2','3','4','5','6','7','8','9','*','#'};

double solve(int i, int l, int r) {
    if (i==digits.size()) return 0.0;
    if (vis[i][l][r]) return dp[i][l][r];

    vis[i][l][r]=true;
    dp[i][l][r]=1e18;

    char cur = digits[i];

    dp[i][l][r] = min(dp[i][l][r],dist(keys[l], cur) + solve(i+1, find(keys.begin(), keys.end(), cur)-keys.begin(), r));

    dp[i][l][r] = min(dp[i][l][r], dist(keys[r], cur) + solve(i+1, l, find(keys.begin(), keys.end(), cur) - keys.begin()));

    return dp[i][l][r];
}

double minEffort(string number) {
    digits.clear();
    for (char c : number) digits.push_back(c);

    memset(vis, false, sizeof(vis));

    int startL = find(keys.begin(), keys.end(), '*') - keys.begin();
    int startR = find(keys.begin(), keys.end(), '#') - keys.begin();

    return solve(0, startL, startR);
}

int main() {
    string number;
    cin>>number;
    cout<<minEffort(number)<<endl;
}
