#ifndef MY_MIN_HEAP_H
#define MY_MIN_HEAP_H
#include "MyDataStruct.h"

struct Node {
    char ch;
    unsigned long long cnt;
    Node *l, *r;

    Node(char c, unsigned long long n, Node* L = nullptr, Node* R = nullptr)
        : ch(c), cnt(n), l(L), r(R) {}
};

struct MinHeap {
    Vec<Node*> h;

    bool less(Node* a, Node* b);
    void swp(Node*& a, Node*& b);
    void push(Node* x);
    Node* pop();
};

#endif
