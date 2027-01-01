// Behaviour test for 0x00834530, NCombatStressTest::CombatStressTestDebug: the creature leaves its fight, and a random number (less than half) of all creatures, drawn from the world's seed, each once, join a new one with it; its own hold on its AI is noted. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
// STLport 4.6 tree: node {red / black, parent, left, right, value at +0x10}, tree {header, count}. The stand-in of _Rebalance only colours: the order is what counts here.
struct Node { bool Black; Node* Parent; Node* Left; Node* Right; }; struct Tree { Node* Header; unsigned int Count; int Compare; };
static int g_rebalanced; extern "C" void __cdecl Rebalance(Node* x, Node*& root) { ++g_rebalanced; x->Black = false; root->Black = true; }
static Node* NextOf(Node* x) { if (x->Right) { x = x->Right; while (x->Left) x = x->Left; return x; } Node* y = x->Parent; while (x == y->Right) { x = y; y = y->Parent; } return x->Right != y ? y : x; }
static void EmptyTree(Tree* t, Node* header) { memset(header, 0, 0x10); header->Left = header->Right = header; t->Header = header; t->Count = 0; t->Compare = 0x77; }
struct Creature { char Head[0x6C]; unsigned char Kind, A[0x24]; unsigned char State; char B[0x136]; unsigned char Flags, C[3]; Tree Holds; char D[4]; }; struct Link { Link *Next, *Previous; Creature* Of; }; struct IntNode { Node N; int Value; }; struct Result { Node* At; bool New; };
enum { ALL = 14 }; static Creature g_all[ALL]; static Link g_link[ALL], g_head, *g_list = &g_head; static char g_tools[4], g_manager[4]; static int g_left, g_noted, g_joined[ALL], g_joins; static bool g_fights; static Creature* g_who;
extern "C" Link* const* __fastcall AllOf(const void* tools) { CHECK(tools == g_tools); return &g_list; }
extern "C" int __fastcall Fights(const Creature* c) { CHECK(c == g_who); return g_fights | 0x6600; }
extern "C" void* __fastcall Manager(Creature* c) { CHECK(c == g_who); return g_manager; }
extern "C" void __fastcall Leave(void* self, void*, Creature* c) { CHECK(self == g_manager && c == g_who && !g_joins && g_noted); ++g_left; }
extern "C" void __fastcall Join(void* self, void*, Creature* a, Creature* b, bool x) { CHECK(self == g_manager && a == g_who && b != a && x); if (g_joins < ALL) g_joined[g_joins] = b - g_all; ++g_joins; }
extern "C" Result* __fastcall Note(Tree* t, void*, Result* r, void* const* key) { CHECK(t == &g_who->Holds && !*key); ++g_noted; t->Count = 1; r->At = 0; r->New = true; return r; }
extern "C" unsigned long __fastcall Turn13(unsigned long x) { return x >> 13 | x << 19; }
extern "C" Result* __fastcall AddNumber(Tree* t, void*, Result* r, const int* key) { Node *y = t->Header, *x = y->Parent; r->New = false; while (x) { int v = ((IntNode*)x)->Value; y = x; if (v == *key) { r->At = x; return r; } x = *key < v ? x->Left : x->Right; }
    IntNode* n = (IntNode*)malloc(sizeof(IntNode)); n->N.Black = true; n->N.Left = n->N.Right = 0; n->N.Parent = y; n->Value = *key; Node* h = t->Header; if (y == h) { h->Parent = h->Left = h->Right = &n->N; } else if (*key < ((IntNode*)y)->Value) { y->Left = &n->N; if (y == h->Left) h->Left = &n->N; } else { y->Right = &n->N; if (y == h->Right) h->Right = &n->N; } ++t->Count; r->At = &n->N; r->New = true; return r; }
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=@AllOf@4")
#pragma comment(linker, "/alternatename:?IsInMeleeAsAttacker@CThingCreatureBase@@QBE_NXZ=@Fights@4")
#pragma comment(linker, "/alternatename:?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ=@Manager@4")
#pragma comment(linker, "/alternatename:?DeregisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@@Z=@Leave@12")
#pragma comment(linker, "/alternatename:?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z=@Join@20")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@PAXPAXU?$_Identity@PAX@std@@U?$less@PAX@2@V?$allocator@PAX@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@PAXU?$_Nonconst_traits@PAX@std@@@std@@_N@2@ABQAX@Z=@Note@16")
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Turn13@4")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@JU?$_Nonconst_traits@J@std@@@std@@_N@2@ABJ@Z=@AddNumber@16")
// the tree's erase(key) of the creature's holds is a function of its own in Fable.exe (0x00835960): the row only names it and brings no body, so that this definition is the only one
namespace std { template<class T> struct _Identity; template<class T> struct less; template<class T> class allocator; template<class K, class V, class G, class C, class A> class _Rb_tree { public: unsigned int erase(const K& key); }; template<class K, class V, class G, class C, class A> unsigned int _Rb_tree<K, V, G, C, A>::erase(const K&) { CHECK(!"no hold is given back here"); return 0; } template<> unsigned int _Rb_tree<void*, void*, _Identity<void*>, less<void*>, allocator<void*> >::erase(void* const&) { CHECK(!"no hold is given back here"); return 0; } }
class CThingAICreature; class CThingSearchTools; extern void (__fastcall* g_pCombatStressTestDebug)(CThingAICreature&, const CThingSearchTools&, unsigned long*);      // the function has no name outside its file; the row exports its address
static unsigned long Next(unsigned long* seed) { return *seed = Turn13(*seed * 0x24A1 + 0x24DF); }
int main()
{
    CHECK(&((Creature*)0)->State == (unsigned char*)0x91 && &((Creature*)0)->Flags == (unsigned char*)0x1C8 && &((Creature*)0)->Holds == (Tree*)0x1CC); int all = 0;
    for (int turn = 0; turn < 8000; ++turn) {
        int n = Random(ALL + 1), i, m = 0, alive[ALL]; g_head.Next = g_head.Previous = &g_head; for (i = 0; i < n; ++i) { Creature* c = &g_all[i]; c->State = (unsigned char)(Random(5) ? 0x0C | Random(4) << 6 | Random(2) << 1 : Random(256)); c->Kind = (unsigned char)(Random(6) ? Random(8) << 5 | 31 : Random(256)); if ((c->State & 0x2D) == 0x0C && (c->Kind & 31) == 31) alive[m++] = i; g_link[i].Of = c; g_link[i].Next = &g_head; g_link[i].Previous = g_head.Previous; g_head.Previous->Next = &g_link[i]; g_head.Previous = &g_link[i]; }
        g_who = &g_all[Random(ALL)]; g_who->Flags = (unsigned char)Random(256); unsigned char flags = g_who->Flags; g_who->Holds.Count = 0; g_fights = Random(2) != 0; g_left = g_noted = g_joins = 0; unsigned long seed = (unsigned long)Random(1 << 20) * 4099u + turn, other = seed; bool drawn[ALL] = { false };
        FreshHeap(); g_pCombatStressTestDebug(*(CThingAICreature*)g_who, *(const CThingSearchTools*)g_tools, &seed); HeapIsEmpty(); if (m) { int half = m / 2, k = Next(&other); k = half ? (unsigned long)k % half : 0; while (k--) drawn[Next(&other) % m] = true; }
        int j = 0; for (i = 0; i < m; ++i) if (drawn[i] && &g_all[alive[i]] != g_who) { CHECK(j < g_joins && g_joined[j] == alive[i]); ++j; } CHECK(j == g_joins && seed == other && g_noted == 1 && g_left == g_fights && g_who->Flags == (flags | 2)); all += j; if (g_fails > 10) break;
    }
    CHECK(all > 3000);
    printf(g_fails ? "00834530_TEST FAIL\n" : "00834530_TEST PASS\n");
    return g_fails ? 1 : 0;
}
