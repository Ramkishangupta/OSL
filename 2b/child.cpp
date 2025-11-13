#include <iostream>
using namespace std;

int binarySearch(int a[], int n, int x){
    int l = 0, r = n - 1;
    while(l <= r){
        int mid = (l + r) / 2;
        if(a[mid] == x) return mid;
        if(a[mid] < x) l = mid + 1;
        else r = mid - 1;
    }
    return -1;
}

int main(int argc, char* argv[]) {
    // argv format: ./child n a1 a2 a3 ... an target

    int index = 1;
    int n = stoi(argv[index++]);

    int arr[n];
    for(int i=0;i<n;i++)
        arr[i] = stoi(argv[index++]);

    int target = stoi(argv[index]);

    cout << "\nChild Program (Binary Search)\n";
    cout << "Received sorted array: ";
    for(int i=0;i<n;i++) cout << arr[i] << " ";
    cout << "\nSearching for: " << target << "\n";

    int pos = binarySearch(arr, n, target);

    if(pos != -1)
        cout << "Element found at index " << pos << "\n";
    else
        cout << "Element NOT found\n";

    return 0;
}
