#include "d_heap.h"
#include <algorithm>
#include <climits>
#include <stdexcept>

DHeap::DHeap(int n, int d_param) : d(d_param), size(n) {
    if (d < 2) {
        throw std::invalid_argument("d must be at least 2");
    }
    if (n < 0) {
        throw std::invalid_argument("n must be non-negative");
    }
    name.resize(n + 1);
    key.resize(n + 1, INT_MAX);
    index.resize(n + 1);
    
    for (int i = 1; i <= n; i++) {
        name[i] = i;
        index[i] = i;
    }
}

int DHeap::first_child(int i)const {
    int k = (i - 1) * d + 2;                // i - узел 
    return (k > size) ? 0 : k;
}

int DHeap::last_child(int i)const {
    int kf = first_child(i);
    if (kf == 0) return 0;
    return std::min(kf + d - 1, size);
}

int DHeap::father(int i)const {
    return (i - 2) / d + 1;
}

int DHeap::minchild(int i) {
    int kf = first_child(i);
    if (kf == 0) return i;

    int kl = last_child(i);
    int min_key = key[kf];  
    int min_child = kf;

    for (int j = kf + 1; j <= kl; j++) {
        if (key[j] < min_key) {
            min_key = key[j];
            min_child = j;
        }
    }
    return min_child;
}

void DHeap::ascent(int i) {
    int key0 = key[i];
    int name0 = name[i]; 
    int p = father(i);

    while (i != 1 && key[p] > key0) {
        key[i] = key[p];
        name[i] = name[p]; 
        index[name[i]] = i;
        i = p;
        p = father(i);
    }
    key[i] = key0;
    name[i] = name0;
    index[name[i]] = i;

}


void DHeap::diving(int i) {
    int key0 = key[i];
    int name0 = name[i];
    int c = minchild(i);

    while (c != i && key0 > key[c]) {
        key[i] = key[c];
        name[i] = name[c];
        index[name[i]] = i;
        i = c;
        
    }
    key[i] = key0;
    name[i] = name0;
    index[name[i]] = i;
}

void DHeap::create_a_queue(){
    for (int i = size; i >= 1; i--) {
        diving(i);
    }
}

void DHeap::get_minimum(int& name1, int& key1) {
    name1 = name[1];
    key1 = key[1];

    name[1] = name[size];
    key[1] = key[size];
    index[name[1]] = 1;

    size--;
    if (size > 1) {
        diving(1);
    }
}

void DHeap::setKey(int vertex, int value) {
    int i = index[vertex];
    if (i >= 1 && i <= size) {
        key[i] = value;
    }
}

int DHeap::getkey(int vertex)const {
    int i = index[vertex];
    if (i >= 1 && i <= size) {
        return key[i];
    }
    return INT_MAX;
}

bool DHeap::isEmpty() const {
    return size == 0;
}

int DHeap::getSize() const {
    return size;
}

int DHeap::getIndex(int vertex) const {
    if (vertex >= 1 && vertex < index.size()) {
        return index[vertex];
    }
    return -1;
}