#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

// simple bubble sort
void sortArr(int a[], int n) {
    for(int i=0;i<n-1;i++)
        for(int j=0;j<n-1-i;j++)
            if(a[j] > a[j+1]) swap(a[j], a[j+1]);
}

void printArr(int a[], int n, const char* who, int pid){
    cout << "[" << who << " PID=" << pid << "] ";
    for(int i=0;i<n;i++) cout << a[i] << " ";
    cout << "\n";
}

// ZOMBIE demo: child exits, parent waits later
void zombieDemo() {
    cout << "\n--- Zombie Demo ---\n";
    int pid = fork();
    if(pid==0) {
        cout << "Child exiting now → will become ZOMBIE briefly.\n";
        _exit(0);
    }
    else {
        cout << "Parent sleeping 5 seconds. Check using: ps -o pid,ppid,state -p " << pid << "\n";
        sleep(5);
        wait(NULL);
        cout << "Zombie cleared after wait().\n";
    }
}

// ORPHAN demo: parent exits first
void orphanDemo() {
    cout << "\n--- Orphan Demo ---\n";
    int pid = fork();
    if(pid==0) {
        cout << "Child initial PPID=" << getppid() << "\n";
        sleep(5);
        cout << "After parent exit, new PPID=" << getppid() << " (adopted)\n";
        _exit(0);
    }
    else {
        cout << "Parent exiting → child becomes orphan.\n";
        _exit(0);
    }
}

int main() {

    cout << "\n===== MENU =====\n";
    cout << "1. Normal Sorting using fork()\n";
    cout << "2. Zombie Process Demo\n";
    cout << "3. Orphan Process Demo\n";
    cout << "Choose option: ";

    int choice;
    cin >> choice;

    if(choice == 2) { zombieDemo(); return 0; }
    if(choice == 3) { orphanDemo(); return 0; }

    // Normal sorting
    int n;
    cout << "\nEnter number of integers: ";
    cin >> n;

    int a[n], b[n];
    cout << "Enter integers: ";
    for(int i=0;i<n;i++) cin >> a[i], b[i] = a[i];

    int pid = fork();

    if(pid == 0) {
        printArr(a, n, "Child before sort", getpid());
        sortArr(a, n);
        printArr(a, n, "Child after sort", getpid());
        _exit(0);
    }
    else {
        printArr(b, n, "Parent before sort", getpid());
        sortArr(b, n);
        printArr(b, n, "Parent after sort", getpid());
        wait(NULL);
        cout << "\nParent: Child process finished.\n";
    }

    return 0;
}
