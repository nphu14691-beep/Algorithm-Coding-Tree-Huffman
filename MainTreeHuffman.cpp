#include <iostream>
#include <fstream>
#include "MyDataStruct.h"
#include "MyMinHeap.h"
#include "TreeHuffman.h"
#include "TestCases.h"
using namespace std;

int main() {
    cout << "=== HUFFMAN COMPRESSION AND DECOMPRESSION PROGRAM ===\n";
    cout << "1. Enter the text you want to compress.\n";
    cout << "2. Paste the file (TXT, PDF, Image) into Terminal\n";
    cout << "3. Run Test Cases (35 records & 20,000 chars) + Measure Time\n";
    cout << "Select the compression mode you want (1 and 2 and 3): ";

    char mode;
    cin >> mode;
    cin.ignore();
    // Ta khai báo mảng vector một chiều (1d), lưu các chữ cái vào mảng
    Vec<char> data;
    // Khai báo Map, char là key còn unsigned long long là value
    // Ta tiến hành đếm tuần xuất ký tự cho mỗi chữ cái Map <key, value> frep;
    Map<char, unsigned long long> freq;
    Str outName;
    const char* pre = "decoded";
    for (int i = 0; pre[i]; i++){
         outName.push(pre[i]);
    }
    if (mode == '1') {
        cout << "\nText to be entered:\n> ";
        char c;
        while (cin.get(c) && c != '\n') {
            if (c != '\r') {
                data.push(c);
                freq.put(c, freq.get(c, 0) + 1);
            }
        }
        const char* ext = ".txt";
        for (int i = 0; ext[i]; i++) outName.push(ext[i]);
    } 
    else if (mode == '2') {
        cout << "\nDrag and drop files (TXT, PDF, images) into the Terminal:\n> ";
        Str raw, path;
        char c;
        while (cin.get(c) && c != '\n') {
            if (c != '\r') raw.push(c);
        }
        while (raw.len() && raw[raw.len() - 1] == ' ') raw.pop();

        for (int i = 0; i < raw.len(); i++) {
            if (raw[i] == '\'' || raw[i] == '"') continue;
            if (raw[i] == '\\' && i + 1 < raw.len()) {
                path.push(raw[++i]);
            } else {
                path.push(raw[i]);
            }
        }

        char* inFile = path.c_str();
        ifstream in(inFile, ios::binary);
        if (!in) {
            cout << "Cannot open the file!\n";
            delete[] inFile;
            return 0;
        }

        while (in.get(c)) {
            data.push(c);
            freq.put(c, freq.get(c, 0) + 1);
        }
        in.close();
        delete[] inFile;

        for (int i = path.len() - 1; i >= 0; i--) {
            if (path[i] == '.') {
                for (int j = i; j < path.len(); j++) {
                    outName.push(path[j]);
                }
                break;
            }
        }
    } 
    else if (mode == '3') {
        runTestCases();
        return 0;
    }
    else {
        cout << "Invalid selection!\n";
        return 0;
    }

    if (data.sz == 0) {
        cout << "Empty data!\n";
        return 0;
    }    
    // Print Frequency Table
    // In các giá trị chữ cái và tần suất của nó (Key, Value)
    auto entries = freq.items();
    cout << "\n--- 1. FREQUENCY TABLE (" << entries.sz << " distinct bytes) ---\n";
    cout << "Char  | Frequency\n";
    cout << "------|----------\n";
    int shown = 0;
    for (int i = 0; i < data.sz && shown < 20; ) {
        unsigned char u = (unsigned char)data[i];
        int len = 1;
        if ((u & 0xE0) == 0xC0 && i + 1 < data.sz) len = 2;
        else if ((u & 0xF0) == 0xE0 && i + 2 < data.sz) len = 3;
        else if ((u & 0xF8) == 0xF0 && i + 3 < data.sz) len = 4;

        bool seen = false;
        for (int prev = 0; prev < i; prev++) {
            bool match = true;
            for (int k = 0; k < len; k++) {
                if (prev + k >= i || data[prev + k] != data[i + k]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                seen = true;
                break;
            }
        }

        if (!seen) {
            if (len > 1) {
                int charCount = 0;
                for (int pos = 0; pos <= data.sz - len; pos++) {
                    bool match = true;
                    for (int k = 0; k < len; k++) {
                        if (data[pos + k] != data[i + k]) {
                            match = false;
                            break;
                        }
                    }
                    if (match) charCount++;
                }

                cout << "'";
                for (int k = 0; k < len; k++) cout << data[i + k];
                cout << "'   | " << charCount << "\n";
            } else {
                showChar(data[i]);
                cout << "   | " << freq.get(data[i]) << "\n";
            }
            shown++;
        }
        i += len;
    }
    // Step 2: MinHeap & Dựng cây
    // Sau khi dùng Map đến các tuần xuất dựa theo các ký tự 
    // Và ta dùng hàng đời ưu tiên MinHeap thay vì dùng Maxheap mực đích là Ta dựng cây bottom up, it ở dưới nhiều ở trên 
    // Dưa cả Key và Value vào Minheap ta định nghĩa Minheap là nó phải ưu tien value nhỏ nhất hơn 
    // khi đưa vào rồi giá trị khi Minheap.top() lúc nào cũng là chữ cái có tuàn xuất thấp nhất
    MinHeap pq;
    for (int i = 0; i < entries.sz; i++) {
        pq.push(new Node(entries[i].k, entries[i].v));
    }// Đưa key và value vào minheap

    Node* topNode = *pq.h.a; // Lấy con trỏ của nút đầu tiên trong Min-Heap
    cout << "\n\n--- 2. MIN-HEAP (Smallest Top: ";
    showChar(topNode->ch);
    cout << " = " << topNode->cnt << ") ---\n";

    while (pq.h.sz > 1) {
        Node* l = pq.pop();
        Node* r = pq.pop();
        pq.push(new Node(0, l->cnt + r->cnt, l, r));
    }
    Node* root = pq.pop();

    // In Cây Huffman
    cout << "\n--- 3. TREE HUFFMAN ---\n";
    printTree(root);

    //Sinh & In Bảng mã Bit
    Map<char, Str> codes;
    getCodes(root, Str(), codes);

    cout << "\n--- 4. BIT MATRIX ---\n";
    shown = 0;
    for (int i = 0; i < data.sz && shown < 20; ) {
        unsigned char u = (unsigned char)data[i];
        int len = 1;
        if ((u & 0xE0) == 0xC0 && i + 1 < data.sz) len = 2;
        else if ((u & 0xF0) == 0xE0 && i + 2 < data.sz) len = 3;
        else if ((u & 0xF8) == 0xF0 && i + 3 < data.sz) len = 4;

        bool seen = false;
        for (int prev = 0; prev < i; prev++) {
            bool match = true;
            for (int k = 0; k < len; k++) {
                if (prev + k >= i || data[prev + k] != data[i + k]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                seen = true;
                break;
            }
        }

        if (!seen) {
            if (len > 1) {
                cout << "'";
                for (int k = 0; k < len; k++) cout << data[i + k];
                cout << "' -> ";
                for (int k = 0; k < len; k++) cout << codes.get(data[i + k]);
                cout << " " << endl;
            } else {
                showChar(data[i]);
                cout << " -> " << codes.get(data[i]) << " " << endl;
            }
            shown++;
        }
        i += len;
    }

    // Bước 5: Nén ra file compressed.huff (Gom 8 bit thành 1 byte nhị phân)
    Str bits;
    for (int i = 0; i < data.sz; i++) {
        bits += codes.get(data[i]);
    }

    int pad = (8 - bits.len() % 8) % 8;
    for (int i = 0; i < pad; i++) {
        bits.push('0');
    }

    ofstream out("compressed.huff", ios::binary);
    out.write((char*)&entries.sz, 4);
    for (int i = 0; i < entries.sz; i++) {
        out.write(&entries[i].k, 1);
        out.write((char*)&entries[i].v, 8);
    }
    out.write((char*)&pad, 4);

    for (int i = 0; i < bits.len(); i += 8) {
        unsigned char b = 0;
        for (int j = 0; j < 8; j++) {
            b = (b << 1) | (bits[i + j] - '0');
        }
        out.write((char*)&b, 1);
    }
    out.close();

    //Giải mã từ compressed.huff
    char* decFile = outName.c_str();
    ifstream zin("compressed.huff", ios::binary);
    int n = 0, zpad = 0;
    zin.read((char*)&n, 4);

    MinHeap zpq;
    for (int i = 0; i < n; i++) {
        char k;
        unsigned long long v;
        zin.read(&k, 1);
        zin.read((char*)&v, 8);
        zpq.push(new Node(k, v));
    }
    zin.read((char*)&zpad, 4);

    while (zpq.h.sz > 1) {
        Node* l = zpq.pop();
        Node* r = zpq.pop();
        zpq.push(new Node(0, l->cnt + r->cnt, l, r));
    }
    Node* zroot = zpq.pop();

    Vec<unsigned char> zbytes;
    unsigned char zb;
    while (zin.read((char*)&zb, 1)) {
        zbytes.push(zb);
    }
    zin.close();

    ofstream zout(decFile, ios::binary);
    Node* cur = zroot;
    long long tot = (long long)zbytes.sz * 8 - zpad;
    long long done = 0;

    if (!zroot->l && !zroot->r) {
        for (unsigned long long i = 0; i < zroot->cnt; i++) {
            zout.put(zroot->ch);
        }
    } else {
        for (int i = 0; i < zbytes.sz; i++) {
            for (int b = 7; b >= 0 && done < tot; b--, done++) {
                cur = ((zbytes[i] >> b) & 1) ? cur->r : cur->l;
                if (!cur->l && !cur->r) {
                    zout.put(cur->ch);
                    cur = zroot;
                }
            }
        }
    }
    zout.close();

    // Báo cáo tỉ lệ nén, độ dài mã trung bình & kiểm tra trùng khớp tệp gốc
    long long originalBytes = data.sz;
    long long compressedBytes = 4 + n * 9 + 4 + zbytes.sz;
    double compressionRatio = (1.0 - (double)compressedBytes / originalBytes) * 100.0;
    long long totalPayloadBits = (long long)zbytes.sz * 8 - zpad;
    double avgCodeLength = (double)totalPayloadBits / originalBytes;
    double bitSaving = (1.0 - avgCodeLength / 8.0) * 100.0;

    ifstream verifyIn(decFile, ios::binary);
    bool isExactMatch = true;
    long long verifiedBytes = 0;
    char vChar;
    while (verifyIn.get(vChar)) {
        if (verifiedBytes >= originalBytes || vChar != data[verifiedBytes]) {
            isExactMatch = false;
            break;
        }
        verifiedBytes++;
    }
    if (verifiedBytes != originalBytes) {
        isExactMatch = false;
    }
    verifyIn.close();

    cout << "\n\n--- 5. COMPRESSION REPORT & VERIFICATION ---\n";
    cout << "Original Size      : " << originalBytes << " bytes (" << originalBytes * 8 << " bits)\n";
    cout << "Compressed Size    : " << compressedBytes << " bytes (including header)\n";
    cout << "Compression Ratio  : " << compressionRatio << "%\n";
    cout << "Avg Code Length    : " << avgCodeLength << " bits/char (vs 8.0 bits fixed -> saves " << bitSaving << "% payload bits)\n";
    cout << "Output File        : " << decFile << "\n";
    cout << "Integrity Check    : " << (isExactMatch ? "MATCHED 100% (Lossless verified)" : "MISMATCHED!") << "\n";

    if (mode == '1') {
        cout << "Decoded Text       :\n> ";
        ifstream check(decFile);
        char ch;
        while (check.get(ch)) cout << ch;
        cout << "\n";
        check.close();
    }
    freeTree(root);
    freeTree(zroot);
    delete[] decFile;
    return 0;
}