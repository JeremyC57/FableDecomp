// Behaviour test for 0x0055E7F0 CTCHeroOnlineScoreboard::IsScoreboardEmpty: links the row's object. The downloaded clan scoreboard (map at +0x44) is empty when no activity has a score; a score anywhere makes it not empty.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:@Row@4=?IsScoreboardEmpty@CTCHeroOnlineScoreboard@@QAE_NXZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned long g_seed = 77; static int Random(int n) { g_seed = g_seed * 0x343FD + 0x269EC3; return (int)((g_seed >> 16) % n); }
struct Node { long colour; Node *parent, *left, *right; long value[8]; }; static Node g_head, g_nodes[12]; static Node* g_list[12]; static int g_size;
static Node* Range(int low, int high, Node* parent) { if (low >= high) return 0; int middle = low + Random(high - low); Node* n = g_list[middle]; n->parent = parent; n->left = Range(low, middle, n); n->right = Range(middle + 1, high, n); return n; }
static void Tree() { g_head.parent = Range(0, g_size, &g_head); g_head.left = g_size ? g_list[0] : &g_head; g_head.right = g_size ? g_list[g_size - 1] : &g_head; }
static void Nodes(int n) { g_size = n; for (int i = 0; i < n; ++i) { memset(g_nodes + i, 0x55, sizeof(Node)); g_list[i] = g_nodes + i; } Tree(); }
extern "C" bool __fastcall Row(void* self);
int main()
{
    static char self[0x60], scores[64];
    for (int round = 0; round < 400; ++round) {
        int n = Random(13), filled = n ? Random(n + 1) : 0, i; Nodes(n); memset(self, 0x33, sizeof self); At<void*>(self, 0x44) = &g_head;   // filled == n: nobody has a score
        for (i = 0; i < n; ++i) { long start = Random(2) ? (long)scores : 0; if (i == filled) start = (long)scores; g_nodes[i].value[0] = i; g_nodes[i].value[1] = start; g_nodes[i].value[2] = start + (i == filled ? 8 * (1 + Random(3)) : 0); g_nodes[i].value[3] = start + 40; }
        WANT(Row(self) == (filled == n)); if (g_bad) break;
    }
    printf(g_bad ? "0055e7f0_TEST FAIL\n" : "0055e7f0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
