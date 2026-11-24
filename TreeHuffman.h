#ifndef TREE_HUFFMAN_H
#define TREE_HUFFMAN_H

#include "MyDataStruct.h"
#include "MyMinHeap.h"

void showChar(char c);
void getCodes(Node* r, Str c, Map<char, Str>& mp);
void printTree(Node* r, Str p = Str(), bool left = true, int d = 0);
void freeTree(Node* r);

#endif
