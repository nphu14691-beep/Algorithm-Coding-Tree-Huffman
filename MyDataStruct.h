// File này bao gồm cả hash Map dùng đếm tần xuất và vetor
#ifndef MY_DATA_STRUCT_H
#define MY_DATA_STRUCT_H

#include <iostream>
using namespace std;

// Muc Ta lưu các ký tự đầu vào vector một chiều thay vì hai chiều mực đích tối ưu độ phức tập O(n) thay vì O(n^2) cho mảng hai chiều
// Tự đông co giãn kích thước giống tính chất include<vector> trong thư viện STL
template <typename T>
struct Vec {
    T* a = nullptr;
    int sz = 0, cap = 0;

    Vec() {}

    Vec(const Vec& o) : sz(o.sz), cap(o.cap) {
        a = cap ? new T[cap] : nullptr;
        for (int i = 0; i < sz; i++) {
            a[i] = o.a[i];
        }
    }
    Vec& operator=(const Vec& o) {
        if (this != &o) {
            delete[] a;
            sz = o.sz;
            cap = o.cap;
            a = cap ? new T[cap] : nullptr;
            for (int i = 0; i < sz; i++) {
                a[i] = o.a[i];
            }
        }
        return *this;
    }

    ~Vec() {
        delete[] a;
    }

    void push(const T& v) {
        if (sz == cap) {
            cap = cap ? cap * 2 : 8;
            T* n = new T[cap];
            for (int i = 0; i < sz; i++) {
                n[i] = a[i];
            }
            delete[] a;
            a = n;
        }
        a[sz++] = v;
    }

    void pop() {
        if (sz > 0) sz--;
    }

    T& operator[](int i) { return a[i]; }
    const T& operator[](int i) const { return a[i]; }
};

// Phần string
struct Str {
    Vec<char> d;

    void push(char c) { d.push(c); }
    void pop() { d.pop(); }
    int len() const { return d.sz; }

    char& operator[](int i) { return d[i]; }
    const char& operator[](int i) const { return d[i]; }

    Str operator+(char c) const {
        Str r = *this;
        r.push(c);
        return r;
    }
    Str& operator+=(const Str& o) {
        for (int i = 0; i < o.len(); i++) {
            d.push(o[i]);
        }
        return *this;
    }

    char* c_str() const {
        char* s = new char[d.sz + 1];
        for (int i = 0; i < d.sz; i++) {
            s[i] = d[i];
        }
        s[d.sz] = '\0';
        return s;
    }
};

inline ostream& operator<<(ostream& os, const Str& s) {
    for (int i = 0; i < s.len(); i++) {
        os << s[i];
    }
    return os;
}

// Cài đặt hash map
// Khai báo các kích thức chức năng của ngăn 
template <typename K, typename V>
struct Map {
    struct Entry {
        K k;
        V v;
    };
    Vec<Entry> b[257];
    int h(K k) const {
        return (unsigned char)k % 257;
    }
    void put(K k, V v) {
        int i = h(k);
        for (int j = 0; j < b[i].sz; j++) {
            if (b[i][j].k == k) {
                b[i][j].v = v;
                return;
            }
        }
        b[i].push({k, v});
    }

    V get(K k, V def = V()) const {
        int i = h(k);
        for (int j = 0; j < b[i].sz; j++) {
            if (b[i][j].k == k) {
                return b[i][j].v;
            }
        }
        return def;
    }

    Vec<Entry> items() const {
        Vec<Entry> r;
        for (int i = 0; i < 257; i++) {
            for (int j = 0; j < b[i].sz; j++) {
                r.push(b[i][j]);
            }
        }
        return r;
    }
};

#endif
