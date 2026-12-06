#include <bits/stdc++.h>


using namespace std;
char T[2000][2000];
map<char, int> colorInRows[2000], colorInCols[2000];
vector<string> queue;

set<int> rows, cols;

bool checkRow(int row) {
    if (colorInRows[row].size() == 1) { // If there is only one colour in the map
        auto& pair = *(colorInRows[row].begin());

        if (pair.second == cols.size()) { // and its count equals the number of columns
            return true;
        }
    }
    return false;
}

bool checkCol(int col) {
    if (colorInCols[col].size() == 1) { // If there is only one colour in the map
        auto& pair = *(colorInCols[col].begin());

        if (pair.second == rows.size()) { // and its count equals the number of rows
            return true;
        }
    }
    return false;
}

void removeRow(int row) {
    for (int col : cols) { // Remove this row's contribution to every column, i.e. -1 for its colour in each column
        char color = T[row][col];
        colorInCols[col][color]--;

        if (colorInCols[col][color] == 0) {
            colorInCols[col].erase(color);
        }
    }
}

void removeCol(int col) {
    for (int row : rows) { // same as above
        char color = T[row][col];
        colorInRows[row][color]--;

        if (colorInRows[row][color] == 0) {
            colorInRows[row].erase(color);
        }
    }
}

int main() {
    cin.tie(0);
    ios::sync_with_stdio(0);

    int n, m;
    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        rows.insert(i);

        for (int j = 0; j < m; j++) {
            cin >> T[i][j];

            colorInRows[i][T[i][j]]++; // count colours in rows and columns
            colorInCols[j][T[i][j]]++;
        }
    }
    for (int j = 0; j < m; j++) {
        cols.insert(j);		
    }

    vector<int> trash;	// rows or columns to remove
    bool change = true;
    while (change) {
        change = false;
        trash.clear();

        for (int row : rows) {
            if (checkRow(row)) {

                char color = T[row][*cols.begin()];
                queue.push_back("R " + to_string(row + 1) + " " + color);

                trash.push_back(row);
                change = true;
                removeRow(row);
            }
        }

        for (int row : trash) {
            rows.erase(row);
        }

        trash.clear();

        for (int col : cols) {
            if (checkCol(col)) {

                char color = T[*rows.begin()][col];
                queue.push_back("K " + to_string(col + 1) + " " + color);

                trash.push_back(col);
                change = true;
                removeCol(col);
            }
        }

        for (int col : trash) {
            cols.erase(col);
        }
    }

    cout << queue.size() << "\n";
    for (auto & it : std::ranges::reverse_view(queue)) {
        cout << it << "\n";
    }

    return 0;
}
