#include <iostream>
#include <vector>
#include <utility>

using namespace std;

vector<pair<int, int>> commands;
int K[35];
char state[35];
int n, m;

void find_only_possible_interval() {
    bool inRun = false;
    int start = -1;
    int lastOne = -1;
    int end_ = n;

    for (int i = 0; i < n; ++i) {
        if(state[i] == '1' && !inRun){
            if(start == -1) {
                start = i;
                inRun = true;
            }
            else
                return;
        }else if(state[i] =='0' && inRun){
            inRun = false;
            end_ = i - 1;
        }else if(state[i] == '1' && inRun){
            lastOne = i;
        }
    }
    int firstUnknown = start;

    for( int i = start - 1;i>=0;i++){
        if(state[i] !='?')
            i = -1;
        firstUnknown--;
    }
    int k = lastOne - start + 1;
    for(int i=0;i<start - firstUnknown;i++){
        for(int j = 0;j<end_ - lastOne;j++){
            K[k+i+j]++;
        }
    }
}

void recurse(int position = 0) {
    if (position == commands.size()) {
        find_only_possible_interval();
        return;
    }

    int a = commands[position].first - 1, b = commands[position].second - 1;
    if (state[a] == '?' && state[b] == '?') {
        // Split into three options, but two of them reduce to one modulo 2
        state[a] = '0'; state[b] = '1'; recurse(position + 1);
        state[a] = '1'; state[b] = '1'; recurse(position + 1);
        state[a] = '1'; state[b] = '0'; // Reset state
    }else if (state[a] == '?') {
        state[a] = 0; recurse(position + 1);
        if(state[b] == '1'){
            state[a] = 1;recurse(position + 1);
        }else{
            state[b] = 1;recurse(position + 1);
        }
    }else if(state[b] =='?'){
        state[b] = 1;recurse(position + 1);
        if(state[a] == 0){
            state[b] = 0;recurse(position + 1);
        }
        else{
            state[a] = 0;recurse(position + 1);
        }
    }
    else if(state[a] == '1' && state[b] == '0'){
        swap(state[a],state[b]);
        recurse(position + 1);
    }

}


int main() {
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        commands.emplace_back(a, b);
    }

    fill(begin(state), end(state), '?');
    recurse();

    // Print the results
    for (int i = 1; i <= n; i++) {
        cout << K[i] % 2 << " ";
    }
    return 0;
}
