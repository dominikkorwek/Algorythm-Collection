#include <bits/stdc++.h>


using namespace std;

vector<int> values;
map<int, int> counts;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(0);

    int n, element;
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> element;
        counts[element]++;
    }

    for (const auto &entry: counts)
        values.push_back(entry.second); // take only the number of occurrences

    sort(values.begin(), values.end());	// sort so the larger ones are at the back

    int countNumber = values.size();
    int index_min = 0;
    int index_max = values.size() - 1;


    while (index_min != index_max) {	// while there are sequences left to check
        int seq_min = values[index_min];
        int seq_max = values[index_max];

        if(seq_min < seq_max){
            values[index_max] -= values[index_min]; // add elements (decrease the number of elements we can still add)
            index_min++;
            countNumber--;
        }
        else{
            values[index_min] -= values[index_max] - 1; // take the next sequence for the leader
            index_max--;
        }

    }
    cout << countNumber;
    return 0;
}