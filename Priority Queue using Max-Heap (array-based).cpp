#include <iostream>
using namespace std;

struct MaxPQ {
    int a[200]; // capacity 200
    int sz;
    MaxPQ() { sz = 0; }

    // swap helper
    void mySwap(int &x, int &y) {
        int t = x; x = y; y = t;
    }

    // sift up from index i
    void siftUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (a[p] < a[i]) {
                mySwap(a[p], a[i]);
                i = p;
            } else break;
        }
    }

    // sift down from index i
    void siftDown(int i) {
        while (true) {
            int l = 2*i + 1;
            int r = 2*i + 2;
            int largest = i;
            if (l < sz && a[l] > a[largest]) largest = l;
            if (r < sz && a[r] > a[largest]) largest = r;
            if (largest != i) {
                mySwap(a[i], a[largest]);
                i = largest;
            } else break;
        }
    }

    void insert(int val) {
        if (sz >= 200) {
            cout << "Priority Queue full\n";
            return;
        }
        a[sz] = val;
        sz++;
        siftUp(sz - 1);
    }

    int peek() {
        if (sz == 0) { cout << "Empty\n"; return -1; }
        return a[0];
    }

    int extractMax() {
        if (sz == 0) { cout << "Empty\n"; return -1; }
        int ret = a[0];
        a[0] = a[sz - 1];
        sz--;
        if (sz > 0) siftDown(0);
        return ret;
    }

    bool isEmpty() { return sz == 0; }
};

int main() {
    MaxPQ pq;
    pq.insert(5);
    pq.insert(10);
    pq.insert(3);
    pq.insert(8);
    pq.insert(15);

    cout << "Top element (peek): " << pq.peek() << endl;

    cout << "Extracting elements: ";
    while (!pq.isEmpty()) {
        cout << pq.extractMax() << " ";
    }
    cout << endl;

    return 0;
}

