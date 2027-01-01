// Behaviour test for 0x007334F0 CTCCombat::ClearCombatVariables: links the row's object. The combo, block and timer members get their start values and both timers of every ability in the map (+0x70) are set to -1; nothing else is written.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:@Row@4=?ClearCombatVariables@CTCCombat@@AAEXXZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned long g_seed = 77; static int Random(int n) { g_seed = g_seed * 0x343FD + 0x269EC3; return (int)((g_seed >> 16) % n); }
struct Node { long colour; Node *parent, *left, *right; long value[8]; }; static Node g_head, g_nodes[12]; static Node* g_list[12]; static int g_size;
static Node* Range(int low, int high, Node* parent) { if (low >= high) return 0; int middle = low + Random(high - low); Node* n = g_list[middle]; n->parent = parent; n->left = Range(low, middle, n); n->right = Range(middle + 1, high, n); return n; }
static void Tree() { g_head.parent = Range(0, g_size, &g_head); g_head.left = g_size ? g_list[0] : &g_head; g_head.right = g_size ? g_list[g_size - 1] : &g_head; }
static void Nodes(int n) { g_size = n; for (int i = 0; i < n; ++i) { memset(g_nodes + i, 0x55, sizeof(Node)); g_list[i] = g_nodes + i; } Tree(); }
extern "C" void __fastcall Row(void* self);
int main()
{
    for (int round = 0; round < 400; ++round) {
        static char self[0x98], want[0x98]; static Node nodes[12]; int n = Random(13), i; Nodes(n); memset(self, 0x33, sizeof self); At<void*>(self, 0x70) = &g_head; memcpy(want, self, sizeof self); memcpy(nodes, g_nodes, sizeof nodes); Node head = g_head;
        At<long>(want, 0x0C) = -777; At<long>(want, 0x10) = -999; At<long>(want, 0x14) = At<long>(want, 0x18) = At<long>(want, 0x1C) = At<long>(want, 0x68) = 0; At<long>(want, 0x50) = At<long>(want, 0x64) = -1; At<long>(want, 0x60) = 0; want[0x80] = 1;
        for (i = 0; i < n; ++i) nodes[i].value[3] = nodes[i].value[4] = -1;
        Row(self); WANT(memcmp(self, want, sizeof self) == 0); WANT(memcmp(nodes, g_nodes, sizeof nodes) == 0); WANT(memcmp(&head, &g_head, sizeof head) == 0); if (g_bad) break;
    }
    printf(g_bad ? "007334f0_TEST FAIL\n" : "007334f0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
