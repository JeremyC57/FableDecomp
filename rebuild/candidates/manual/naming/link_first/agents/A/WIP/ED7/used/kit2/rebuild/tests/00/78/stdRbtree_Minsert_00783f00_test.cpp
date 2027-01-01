// Behaviour test for 0x00783F00, _Rb_tree<unsigned __int64, pair<const unsigned __int64, CIntelligentPointer<CThing> > >::_M_insert: the node holds a pointer of its own that the thing counts. Runs the row's object.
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
// CIntelligentPointer: +0 class table, +4 control block (item, count of pointers). The stand-ins below count like 0x00A01B10 .. 0x00A01C10 of Fable.exe.
struct Control { void* Item; int Count; }; struct Pointer { void** Table; Control* Block; };
static Control g_controls[8]; static Control* const DEAD = (Control*)0xDEAD0001;
static void* ItemOf(int k) { return k < 0 ? 0 : &g_controls[k]; }
static void Release(Pointer* p) { CHECK(p->Block != DEAD); if (p->Block && p->Block != DEAD) { CHECK(p->Block->Count > 0); --p->Block->Count; } }
extern "C" void* __fastcall PointerCtor(Pointer* p) { p->Block = 0; return p; }
extern "C" void* __fastcall PointerGet(const Pointer* p) { CHECK(p->Block != DEAD); return p->Block && p->Block != DEAD ? p->Block->Item : 0; }
extern "C" void __fastcall PointerSet(Pointer* p, void*, void* item) { Release(p); p->Block = 0; for (int k = 0; item && k < 8; ++k) if (g_controls[k].Item == item) p->Block = &g_controls[k]; CHECK(!item || p->Block); if (p->Block) ++p->Block->Count; }
extern "C" void __fastcall PointerDtor(Pointer* p) { Release(p); p->Block = DEAD; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerCtor@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@PointerGet@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@PointerSet@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDtor@4")
static void Fresh() { for (int k = 0; k < 8; ++k) { g_controls[k].Item = &g_controls[k]; g_controls[k].Count = 0; } }
static void* g_plain_table[4]; extern "C" void __fastcall PlainDelete(Pointer* p, void*, int flags) { CHECK(!(flags & 1)); PointerDtor(p); }
static void Make(Pointer* p, int k) { g_plain_table[0] = (void*)PlainDelete; p->Table = g_plain_table; p->Block = (Control*)ItemOf(k); if (p->Block) ++p->Block->Count; }
typedef void (__fastcall *Delete)(Pointer*, void*, int);
static void Destroy(Pointer* p) { ((Delete)p->Table[0])(p, 0, 0); }        // through the class table that the function under test has set
static bool Holds(const Pointer* p, int k) { return p->Block == (Control*)ItemOf(k); }
// STLport 4.6 tree: node {red / black, parent, left, right, value at +0x10}, tree {header, count}. The stand-in of _Rebalance only colours: the order is what counts here.
struct Node { bool Black; Node* Parent; Node* Left; Node* Right; }; struct Tree { Node* Header; unsigned int Count; int Compare; };
static int g_rebalanced; extern "C" void __cdecl Rebalance(Node* x, Node*& root) { ++g_rebalanced; x->Black = false; root->Black = true; }
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
static Node* NextOf(Node* x) { if (x->Right) { x = x->Right; while (x->Left) x = x->Left; return x; } Node* y = x->Parent; while (x == y->Right) { x = y; y = y->Parent; } return x->Right != y ? y : x; }
static void EmptyTree(Tree* t, Node* header) { memset(header, 0, 0x10); header->Left = header->Right = header; t->Header = header; t->Count = 0; t->Compare = 0x77; }
typedef unsigned __int64 Key; struct Value { Key K; Pointer P; }; struct Item : Node { Value V; };
extern "C" Node** __fastcall Function(Tree* self, void*, Node** result, Node* x, Node* y, const Value* value, Node* w);
#pragma comment(linker, "/alternatename:@Function@28=?_M_insert@?$_Rb_tree@_KU?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Select1st@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@2@0@Z")
int main()
{
    for (int turn = 0; turn < 500; ++turn) {
        Tree t; Node header; int n = Random(20), i, count[8] = { 0 }; Key have[20]; Fresh(); EmptyTree(&t, &header); FreshHeap(); g_rebalanced = 0;
        for (i = 0; i < n; ++i) {
            Value v; v.K = ((Key)Random(3) << 32) + Random(50); int k = Random(6) - 1; Node *y = &header, *x = header.Parent; bool left = true, twice = false;
            for (int q = 0; q < i; ++q) twice = twice || have[q] == v.K;
            if (twice) { --i; --n; continue; }
            while (x) { y = x; left = v.K < ((Item*)x)->V.K; x = left ? x->Left : x->Right; }
            Make(&v.P, k); Node* made = 0; CHECK(Function(&t, 0, &made, 0, y, &v, left ? 0 : y) == &made); Item* z = (Item*)made; CHECK(z != 0 && SizeOf(z) == 0x20 && EndIsClean(z)); if (!z) break;
            CHECK(z->V.K == v.K && Holds(&z->V.P, k) && z->Parent == y && !z->Left && !z->Right && t.Count == (unsigned)i + 1 && g_rebalanced == i + 1); have[i] = v.K;
            if (k >= 0) { ++count[k]; CHECK(g_controls[k].Count == count[k] + 1); } Destroy(&v.P); CHECK(k < 0 || g_controls[k].Count == count[k]);
        }
        if (n) { Item* x = (Item*)header.Left; Key last = 0; for (i = 0; i < n; ++i) { CHECK(!i || x->V.K > last); last = x->V.K; if (i == n - 1) CHECK(x == header.Right); else x = (Item*)NextOf(x); } }
        while (header.Parent) { Node* x = header.Parent; while (x->Left || x->Right) x = x->Left ? x->Left : x->Right; if (x->Parent == &header) header.Parent = 0; else if (x->Parent->Left == x) x->Parent->Left = 0; else x->Parent->Right = 0; Destroy(&((Item*)x)->V.P); free(x); }
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == 0); HeapIsEmpty();
    }
    printf(g_fails ? "00783f00_TEST FAIL\n" : "00783f00_TEST PASS\n");
    return g_fails ? 1 : 0;
}
