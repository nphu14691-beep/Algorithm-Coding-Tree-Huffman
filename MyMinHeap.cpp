// Cài đặt cấu trúc và chức năng Minheap
// Push Heap
// Pop Heap
#include "MyMinHeap.h"

// Ta định nghĩa Minheap
// Nếu value_a == value_b ta return chữ cái nào lớn hơn trong bảng chữ cái thi đứng trước, còn kh ta trả về giá value nào nhỏ hơn đứng trước
bool MinHeap::less(Node* a, Node* b) {
    if (a->cnt == b->cnt) {
        return (unsigned char)a->ch < (unsigned char)b->ch;
    }
    return a->cnt < b->cnt; // value nhỏ hơn đứng trước
}

void MinHeap::swp(Node*& a, Node*& b) {
    Node* t = a;
    a = b;
    b = t;
}
// Hàm thêm giá trị vào Minheap
void MinHeap::push(Node* x) {
    // Đưa vào Minheap tiến hành tát cấu trúc lại
    // Độ phức tạp O(logN)
    h.push(x);
    for (int i = h.sz - 1; i > 0 && less(h[i], h[(i - 1) / 2]); i = (i - 1) / 2) {
        swp(h[i], h[(i - 1) / 2]);
    }
}
// Hàm Xoá Minheap
// Bản thân Minheap là một cái cây mà giá trị lớn, hay nhỏ nhất của nó luôn là root và minheap thì giá trị càng nhỏ thì cảng ở gần gốc hơn
// Khi Pop cái gốc nó ra rồi, ta phải tổ chức lại lại làm sao cho nó vẫn giữ được tính chất cây minheap giống như cây AVL khi nó liên tực xoay khi ta pop hay push vào để giữ được tính chất 
// Độ phức tạp cho cả cái push, hay pop là O(logN) còn Xem Top() đỉnh là O(1)
Node* MinHeap::pop() {
    Node* top = h[0];
    h[0] = h[h.sz - 1];
    h.pop();

    for (int i = 0; ;) {
        int s = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;

        if (l < h.sz && less(h[l], h[s])) s = l;
        if (r < h.sz && less(h[r], h[s])) s = r;
        if (s == i) break;

        swp(h[i], h[s]);
        i = s;
    }
    return top;
}
