#include <iostream>

using  namespace std;
const int exam_number = 18;
const int maxPoints = 10;
int T[maxPoints + 1];	// score histogram

string whoWin(){
    int algosGrade = 0;
    int bajtekGrade = 0;


    for(int i=0; i < exam_number; i++){	// read Algosia's scores
        int a;
        cin >>a;
        algosGrade+=a;
        T[a]++;			// add 1 at the index equal to the score
    }
    for(int i=0; i < exam_number; i++){	// read Bajtek's scores
        int a;
        cin >>a;
        bajtekGrade+=a;
        T[a]--;			// subtract 1 at the index equal to the score
    }
    if(algosGrade > bajtekGrade)
        return "Algosia";

    else if (bajtekGrade > algosGrade)
        return "Bajtek";

    int index = maxPoints;
    while(index >= 0){		// a positive value means Algosia had more scores of this value
        if (T[index] > 0)
            return "Algosia";

        else if(T[index] < 0)	// the other way round
            return "Bajtek";

        else			// if equal, keep going
            index --;
    }

    return "remis";  // "draw" - required output format
}

int main(){
    cin.tie(0);
    ios::sync_with_stdio(0);

    cout<<whoWin();
    return 0;
}