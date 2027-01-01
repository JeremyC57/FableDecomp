// Behaviour test for 0x006E60F0 CScriptConversationManager::FrameUpdate: links the row's object. Every conversation is updated once, in order of its number; a conversation may take itself out of the map while it is updated.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?FrameUpdate@CScriptConversation@@QAEXXZ=@Update@4")
#pragma comment(linker, "/alternatename:@Row@4=?FrameUpdate@CScriptConversationManager@@QAEXXZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned long g_seed = 77; static int Random(int n) { g_seed = g_seed * 0x343FD + 0x269EC3; return (int)((g_seed >> 16) % n); }
struct Node { long colour; Node *parent, *left, *right; long value[8]; }; static Node g_head, g_nodes[12]; static Node* g_list[12]; static int g_size;
static Node* Range(int low, int high, Node* parent) { if (low >= high) return 0; int middle = low + Random(high - low); Node* n = g_list[middle]; n->parent = parent; n->left = Range(low, middle, n); n->right = Range(middle + 1, high, n); return n; }
static void Tree() { g_head.parent = Range(0, g_size, &g_head); g_head.left = g_size ? g_list[0] : &g_head; g_head.right = g_size ? g_list[g_size - 1] : &g_head; }
static void Nodes(int n) { g_size = n; for (int i = 0; i < n; ++i) { memset(g_nodes + i, 0x55, sizeof(Node)); g_list[i] = g_nodes + i; } Tree(); }
static int g_updates, g_order[16], g_leaves;
extern "C" void __fastcall Update(long* self)
{
    int i = 0; while (i < g_size && g_list[i]->value + 1 != self) ++i; WANT(i < g_size); if (i == g_size) return; g_order[g_updates++ & 15] = (int)(g_list[i] - g_nodes);
    if (g_leaves >> (g_list[i] - g_nodes) & 1) { Node* gone = g_list[i]; for (; i + 1 < g_size; ++i) g_list[i] = g_list[i + 1]; --g_size; Tree(); memset(gone, 0xDD, sizeof *gone); }
}
extern "C" void __fastcall Row(void* self);
int main()
{
    for (int round = 0; round < 400; ++round) { int n = Random(13), i; Nodes(n); void* self[3] = { &g_head, 0, 0 }; g_updates = 0; g_leaves = Random(2) ? Random(0x1000) : 0; Row(self); WANT(g_updates == n); for (i = 0; i < n; ++i) WANT(g_order[i] == i); WANT(self[0] == &g_head); if (g_bad) break; }
    printf(g_bad ? "006e60f0_TEST FAIL\n" : "006e60f0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
