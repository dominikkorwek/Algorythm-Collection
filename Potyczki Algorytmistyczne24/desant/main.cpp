#include <bits/stdc++.h>

using namespace std;

vector<pair<int,int>> commands;
int K[35];

string earlier_sequence(string sequence,int T, int F){
    string tmp = sequence;
    if(sequence[T] == '1' && sequence[F] == '0')
        swap(tmp[T],tmp[F]);
    return tmp;
}

void possibleToMake(string sequence, int k, reverse_iterator<vector<pair<int, int>>::iterator> it){
    if(it == commands.rend()){
        K[k]++;
        return;
    }

    int T = it->first - 1 ,F =it->second - 1;

    if(earlier_sequence(sequence,T,F) == sequence)
        possibleToMake(sequence,k,next(it));

    if(sequence[T]==sequence[F])
        return;

    string tmp = sequence;
    swap(sequence[T],sequence[F]);

    if(earlier_sequence(sequence,T,F) == tmp)
        possibleToMake(sequence,k,next(it));
}

void generateSequences(int n) {
    for (int k = 2; k <= n-1; ++k) {
        // Go through all possible positions of a block of "k" ones
        for (int start = 0; start <= n - k; ++start) {
            string sequence(n, '0'); // Create a string of "0" of length "n"
            // Place the block of "k" ones at the given position
            for (int j = start; j < start + k; ++j) {
                sequence[j] = '1';
            }
            // Check the generated sequence
            possibleToMake(sequence,k,commands.rbegin());
        }
    }
}

int main() {
    cin.tie(0);
    ios::sync_with_stdio(0);

    int n,m;
    cin>>n>>m;

    for(int i=0;i<m;i++){
        int a,b;
        cin>>a>>b;
        commands.emplace_back(a,b);
    }

    generateSequences(n);
    K[1] = n;
    K[n] = 1;
    for(int i=1;i<=n;i++)
        cout<<K[i]%2<<" ";
    return 0;
}