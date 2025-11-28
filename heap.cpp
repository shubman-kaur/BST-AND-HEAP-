#include <iostream>
using namespace std;

// Helper: swap two ints (to avoid relying on std::swap)
void mySwap(int &x, int &y) {
    int t = x; x = y; y = t;
}

// Max-heapify for index i in array of size n
void heapifyMax(int a[], int n, int i) {
    int largest = i;
    int l = 2*i + 1;
    int r = 2*i + 2;

    if (l < n && a[l] > a[largest]) largest = l;
    if (r < n && a[r] > a[largest]) largest = r;

    if (largest != i) {
        mySwap(a[i], a[largest]);
        heapifyMax(a, n, largest);
    }
}

// Build max-heap and heapsort ascending
void heapSortAsc(int a[], int n) {
    // build max heap
    for (int i = n/2 - 1; i >= 0; i--) heapifyMax(a, n, i);
    // extract elements
    for (int i = n - 1; i > 0; i--) {
        mySwap(a[0], a[i]);
        heapifyMax(a, i, 0); // heapify reduced heap
    }
}

// Min-heapify for index i in array of size n
void heapifyMin(int a[], int n, int i) {
    int smallest = i;
    int l = 2*i + 1;
    int r = 2*i + 2;

    if (l < n && a[l] < a[smallest]) smallest = l;
    if (r < n && a[r] < a[smallest]) smallest = r;

    if (smallest != i) {
        mySwap(a[i], a[smallest]);
        heapifyMin(a, n, smallest);
    }
}

// Build min-heap and heapsort descending
void heapSortDesc(int a[], int n) {
    for (int i = n/2 - 1; i >= 0; i--) heapifyMin(a, n, i);
    for (int i = n - 1; i > 0; i--) {
        mySwap(a[0], a[i]);
        heapifyMin(a, i, 0);
    }
}

int main() {
    int arr[] = {4, 10, 3, 5, 1};
    int n = sizeof(arr)/sizeof(arr[0]);

    cout << "Original: ";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;

    int b[20];
    for (int i = 0; i < n; i++) b[i] = arr[i];

    heapSortAsc(b, n);
    cout << "Heapsort (ascending): ";
    for (int i = 0; i < n; i++) cout << b[i] << " ";
    cout << endl;

    int c[20];
    for (int i = 0; i < n; i++) c[i] = arr[i];

    heapSortDesc(c, n);
    cout << "Heapsort (descending): ";
    for (int i = 0; i < n; i++) cout << c[i] << " ";
    cout << endl;

    return 0;
}

