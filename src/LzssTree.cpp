#include "Lzss.hpp"

namespace th18 {

void __fastcall ReplaceLzssNode(int oldNode, int newNode)
{
    int parent = g_LzssTree[oldNode].parent;
    if (g_LzssTree[parent].smaller == oldNode) {
        g_LzssTree[parent].smaller = newNode;
    } else {
        g_LzssTree[parent].larger = newNode;
    }
    g_LzssTree[newNode] = g_LzssTree[oldNode];
    g_LzssTree[g_LzssTree[newNode].smaller].parent = newNode;
    g_LzssTree[g_LzssTree[newNode].larger].parent = newNode;
    g_LzssTree[oldNode].parent = 0;
}

// 0x0046FA30. Search and insertion in the sliding-window string tree.
int __fastcall InsertLzssString(int position, int* matchPosition)
{
    if (position == 0) {
        return 0;
    }
    int testNode = g_LzssTree[kLzssRoot].larger;
    int matchLength = 0;
    for (;;) {
        int i;
        int delta;
        for (i = 0; i < kLzssLookahead; ++i) {
            delta = g_LzssWindow[WrapLzssPosition(position + i)]
                  - g_LzssWindow[WrapLzssPosition(testNode + i)];
            if (delta != 0) {
                break;
            }
        }
        if (i >= matchLength) {
            matchLength = i;
            *matchPosition = testNode;
            if (matchLength >= kLzssLookahead) {
                ReplaceLzssNode(testNode, position);
                return matchLength;
            }
        }
        int* child;
        if (delta >= 0) {
            child = &g_LzssTree[testNode].larger;
        } else {
            child = &g_LzssTree[testNode].smaller;
        }
        if (*child == 0) {
            *child = position;
            g_LzssTree[position].parent = testNode;
            g_LzssTree[position].larger = 0;
            g_LzssTree[position].smaller = 0;
            return matchLength;
        }
        testNode = *child;
    }
}

void __fastcall ContractLzssNode(int oldNode, int newNode)
{
    g_LzssTree[newNode].parent = g_LzssTree[oldNode].parent;
    if (g_LzssTree[g_LzssTree[oldNode].parent].larger == oldNode) {
        g_LzssTree[g_LzssTree[oldNode].parent].larger = newNode;
    } else {
        g_LzssTree[g_LzssTree[oldNode].parent].smaller = newNode;
    }
    g_LzssTree[oldNode].parent = 0;
}

// 0x0046FC70. Remove a window position from the search tree.
void __fastcall RemoveLzssString(int position)
{
    if (g_LzssTree[position].parent == 0) {
        return;
    }
    if (g_LzssTree[position].larger == 0) {
        ContractLzssNode(position, g_LzssTree[position].smaller);
    } else if (g_LzssTree[position].smaller == 0) {
        ContractLzssNode(position, g_LzssTree[position].larger);
    } else {
        int replacement = g_LzssTree[position].smaller;
        while (g_LzssTree[replacement].larger != 0) {
            replacement = g_LzssTree[replacement].larger;
        }
        RemoveLzssString(replacement);
        ReplaceLzssNode(position, replacement);
    }
}

} // namespace th18
