#include <iostream>
using namespace std;

void roundRobin(int n, int pid[], int at[], int bt[], int ct[], int tat[], int wt[], int tq) {
    int remBT[20];
    int time = 0;
    int completed = 0;

    for(int i=0;i<n;i++)
        remBT[i] = bt[i];   // copy burst times

    while(completed < n) {
        bool flag = false;

        for(int i=0;i<n;i++) {

            if(remBT[i] > 0 && at[i] <= time) {
                flag = true;

                if(remBT[i] > tq) {
                    time += tq;
                    remBT[i] -= tq;
                }
                else {
                    time += remBT[i];
                    remBT[i] = 0;
                    ct[i] = time;
                    tat[i] = ct[i] - at[i];
                    wt[i] = tat[i] - bt[i];
                    completed++;
                }
            }
        }

        if(!flag)   // no process arrived yet
            time++;
    }
}

int main() {
    int n, tq;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter Time Quantum: ";
    cin >> tq;

    int pid[20], at[20], bt[20], ct[20], tat[20], wt[20];

    for(int i=0;i<n;i++){
        pid[i] = i+1;
        cout << "Enter AT and BT for P" << pid[i] << ": ";
        cin >> at[i] >> bt[i];
    }

    roundRobin(n, pid, at, bt, ct, tat, wt, tq);

    float avgWT = 0;

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    for(int i=0;i<n;i++){
        cout << pid[i] << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << "\n";

        avgWT += wt[i];
    }

    cout << "\nAverage Waiting Time = " << avgWT / n << "\n";

    return 0;
}
