// Behaviour test for 0x00429CFB _Rb_tree_iterator::operator++ over map<unsigned long, NUISystem::CUIState>: links the row's object. The iterator goes to the next node in order and behind the last one to the head; it returns itself.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:@Row@4=??E?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAEAAU01@XZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned long g_seed = 77; static int Random(int n) { g_seed = g_seed * 0x343FD + 0x269EC3; return (int)((g_seed >> 16) % n); }
struct Node { long colour; Node *parent, *left, *right; long value[8]; }; static Node g_head, g_nodes[12]; static Node* g_list[12]; static int g_size;
static Node* Range(int low, int high, Node* parent) { if (low >= high) return 0; int middle = low + Random(high - low); Node* n = g_list[middle]; n->parent = parent; n->left = Range(low, middle, n); n->right = Range(middle + 1, high, n); return n; }
static void Tree() { g_head.parent = Range(0, g_size, &g_head); g_head.left = g_size ? g_list[0] : &g_head; g_head.right = g_size ? g_list[g_size - 1] : &g_head; }
static void Nodes(int n) { g_size = n; for (int i = 0; i < n; ++i) { memset(g_nodes + i, 0x55, sizeof(Node)); g_list[i] = g_nodes + i; } Tree(); }
extern "C" void* __fastcall Row(Node** self);
int main()
{
    for (int round = 0; round < 400; ++round) { int n = 1 + Random(12), i; Nodes(n); Node* at = g_head.left; for (i = 0; i < n; ++i) { WANT(at == g_nodes + i); WANT(Row(&at) == &at); } WANT(at == &g_head); if (g_bad) break; }
    printf(g_bad ? "00429cfb_TEST FAIL\n" : "PASS_00429cfb\n");
    return g_bad ? 1 : 0;
}
