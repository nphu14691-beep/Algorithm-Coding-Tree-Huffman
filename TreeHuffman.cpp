// Cây Huffman ta dựng theo phương pháp và ý tưởng greedy hay tham lam
// Sau khi đếm tuần xuất bằng Map và đưa vào minheap và ta bắt đầu dưng cây 
// Mã nguồn này được group dựa trên ý tưởng và cấu trức từ mã nguồn ở trang GeekforGeek
#include "TreeHuffman.h"

void showChar(char c) {
    unsigned char u = c;
    if (u >= 32 && u <= 126) {
        cout << "'" << c << "'";
    } else {
        const char* hex = "0123456789ABCDEF";
        cout << "0x" << hex[u >> 4] << hex[u & 15];
    }
}

// Phần lõi sinh Bit
void getCodes(Node* r, Str c, Map<char, Str>& mp) {
    if (!r) return;
    if (!r->l && !r->r) {
        mp.put(r->ch, c.len() ? c : Str() + '0');
        return;
    }
    // 0 bên trái
    // 1 bên phải 
    // tự tạo bit riêng cho mỗi ký tự
    // cần cần gốc càng ít các duyệt nên bit ngắn hơn và ngước lai
    getCodes(r->l, c + '0', mp);
    getCodes(r->r, c + '1', mp);
}

// In Cây 
void printTree(Node* r, Str p, bool left, int d) {
    if (!r || d > 5) return;

    cout << p << (d ? (left ? "|--(0)-- " : "`--(1)-- ") : "[GOC] ");
    if (!r->l && !r->r) {
        showChar(r->ch);
        cout << " (" << r->cnt << ")\n";
    } else {
        cout << "Tong: " << r->cnt << "\n";
    }

    Str np = p;
    if (d) {
        for (int i = 0; i < 9; i++) {
            np.push(left && i == 0 ? '|' : ' ');
        }
    }
    printTree(r->l, np, true, d + 1);
    printTree(r->r, np, false, d + 1);
}

void freeTree(Node* r) {
    if (!r) return;
    freeTree(r->l);
    freeTree(r->r);
    delete r;
}
