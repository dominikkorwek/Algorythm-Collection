#include <iostream>
#include <map>
#include <vector>

using namespace std;
int T[300000];
map<int, int> counts;	// stamp counts per type

void possibilities(int amount){
    for(int i = 0; i < amount; i++)
        T[i] += ( (i + 1) * (amount/(i + 1) ) );	// for every group size compute the number of stamps handed out

}


int main() {
    cin.tie(0);
    ios::sync_with_stdio(0);

    int n,element;
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> element;
        counts[element]++;
    }

    for (const auto &entry: counts) {	// process the count of each stamp type
        possibilities( entry.second );
    }

    for(int i=0; i < n; i++){
        cout<<T[i]<<" ";
    }


    return 0;
}