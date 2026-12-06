#include <bits/stdc++.h>

#define INF (long long)(1e18)

using namespace std;

struct jelly {  // candies
    int k;
    long long m;
    int c;

    bool operator<(const jelly& o) {    // needed for sorting
        return k < o.k;
    }
};

int N, K;
long long M;
vector<jelly> jellies;

long long dp[7005][7005]; // prefix over colours and remainders: min cost of reaching the remainder in this colour
bool exist[7005];
long long cost[7005];

int main() {
    cin.tie(0);
    ios::sync_with_stdio(0);

    cin >> N >> K >> M;
    for (int i = 0; i < N; ++i) {
        int k, m, c;
        cin >> k >> m >> c;
        jellies.push_back({k,m,c}); // add candies
    }

    sort(jellies.begin(), jellies.end());   // sort by colour

    for (int i = 0; i <= K; ++i)
        for (int j = 0; j <= M; ++j)
            dp[i][j] = INF;     // fill dp with the largest values
    dp[0][0]=0;

    int prev_k = -1;
    int cur_k = 0;
    for (auto jelly : jellies) {
        if (jelly.k != prev_k) {    // split into colours
            cur_k++;
            prev_k = jelly.k;
        }
        for (int r = 0; r < M; ++r) {   // for every single candy value
            int new_r = (r+jelly.m)%M;  // add the candy and compute % M

            dp[cur_k][new_r] = min(dp[cur_k][new_r], dp[cur_k-1][r]+jelly.c); // min of adding the candy to the set or swapping it for another one
        }
    }

    // find and minimise remainders
    vector<int> rest;
    for (int i = 0; i < M; ++i) {
        if(dp[K][i] != INF){
            rest.push_back(i);  // add remainder indices
            exist[i] = 1;
            cost[i] = dp[K][i]; // add the cost of candies
        }else{
            cost[i] = INF;
        }
    }
    cost[0]=0;

    bool changer = true;
    while(changer){
        changer = false;
        int basic_size = rest.size();   // to avoid exceeding the time limit

        for(int i = 0; i < basic_size; ++i)
            for(int j = 0; j < basic_size; ++j){

                int new_rest = (rest[i] + rest[j])%M;   // remainder built by adding different numbers of sets

                if(!exist[new_rest]){   // not seen before
                    rest.push_back(new_rest);
                    changer = true;
                    exist[new_rest] = 1;
                }
                else if(cost[rest[i]]+cost[rest[j]] < cost[new_rest])   // lower cost
                    changer = true;

                cost[new_rest] = min(cost[new_rest],cost[rest[i]]+cost[rest[j]]);   // min of old and new
            }
    }

    for(int i =0 ;i<M;++i){
        if(cost[i] == INF)  // not found
            cost[i]=-1;
        cout << cost[i]<<"\n";
    }

    return 0;
}
