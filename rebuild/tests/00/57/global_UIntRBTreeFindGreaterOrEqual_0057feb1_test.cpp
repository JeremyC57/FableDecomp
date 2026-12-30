// Behaviour test for 0x0057FEB1: std::_Rb_tree<void*, pair<void* const, float>>::_M_lower_bound(key) const -- the first node whose key is not less
// Every shape of a tree of seven places, every key round it, against a walk from left to right; the head when there is none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void* __fastcall Function(const void* self, void*, const unsigned long* key);
#pragma comment(linker, "/alternatename:@Function@12=?_M_lower_bound@?$_Rb_tree@PAXU?$pair@QAXM@std@@U?$_Select1st@U?$pair@QAXM@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXM@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@QAXM@std@@@2@ABQAX@Z")
struct Node { long color; Node *parent, *left, *right; unsigned long key; };
int main()
{
    char* const level = Here();
    for (int shape = 0; shape < 128; ++shape) {
        if ((shape & 14) && !(shape & 1)) continue; Node head, node[7]; struct { Node* head; long count; } tree = { &head, 0 }; static const int order[] = { 3, 1, 5, 0, 2, 4, 6 }; int i; bool there[7];
        for (i = 0; i < 7; ++i) there[i] = (shape >> i & 1) && (!i || there[(i - 1) / 2]); if (!there[0] && shape) continue;
        for (i = 0; i < 7; ++i) { node[i].key = (unsigned long)(order[i] * 2 - 5 + 0x7FFFFFFF); node[i].left = i < 3 && there[2 * i + 1] ? &node[2 * i + 1] : 0; node[i].right = i < 3 && there[2 * i + 2] ? &node[2 * i + 2] : 0; }
        head.parent = there[0] ? &node[0] : 0; head.left = head.right = 0; head.key = 0;
        for (int step = -7; step <= 9; ++step) { const unsigned long key = (unsigned long)(step + 0x7FFFFFFF); void* want = &head; for (int place = 6; place >= 0; --place) for (i = 0; i < 7; ++i) if (order[i] == place && there[i] && node[i].key >= key) want = &node[i]; CHECK((Dirty(), Function(&tree, 0, &key)) == want); }
    }
    CHECK(Here() == level);
    printf(g_fails ? "0057feb1_TEST FAIL\n" : "OK_0x0057feb1\n");
    return g_fails ? 1 : 0;
}
