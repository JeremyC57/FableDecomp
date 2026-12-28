// Behaviour test for 0x00ACA5F0, COptimisedVertex::LimitGroupCount, linked with the row's object: the groups in the order of std::sort, the first maxGroups of them kept with their weights
// divided by their sum; when there are not more than maxGroups the weights stay. std::sort is the test's; the order is the one that CompareWeight asks for, the heaviest first.
// The headers with the switches of the row.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPY_TO_PASS30
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_CGROUP
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/QuadricOptimiserTypes.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Every call the function makes is written down as text and compared with what is wanted.
static char g_log[2048];
static void Note(const char* text, ...)
{
    size_t used = strlen(g_log); if (used > sizeof g_log - 80) return;
    va_list list; va_start(list, text); _vsnprintf(g_log + used, sizeof g_log - used - 1, text, list); va_end(list);
}
static unsigned g_pool[0x8000]; static size_t g_used = 0; static int g_watch = 0;
struct Block { void* at; unsigned size; int freed; }; static Block g_blocks[64]; static int g_count = 0;     // the blocks that the function takes and gives back
extern "C" void* __cdecl malloc(size_t size)
{
    void* p = g_pool + g_used; g_used += (size + 15) / 8 * 2; if (g_used > sizeof g_pool / 4) return 0;
    memset(p, 0x5a, size + 8);                                             // eight bytes behind the block show a write past its end
    if (g_watch) { g_blocks[g_count].at = p; g_blocks[g_count].size = size; g_blocks[g_count++].freed = 0; }
    return p;
}
static void* Own(size_t size) { void* p = malloc(size); g_blocks[g_count].at = p; g_blocks[g_count].size = size; g_blocks[g_count++].freed = 0; return p; }   // a block that the test makes for the function
extern "C" void __cdecl free(void* p)
{
    if (!g_watch) return;
    for (int i = 0; i < g_count; ++i) if (g_blocks[i].at == p) { ++g_blocks[i].freed; for (int k = 0; k < 8; ++k) if (((char*)p + g_blocks[i].size)[k] != 0x5a) Note("write behind block %d; ", i); return; }
    Note("free of another place; ");
}
static bool Freed(const void* p, int times) { for (int i = 0; i < g_count; ++i) if (g_blocks[i].at == p) return g_blocks[i].freed == times; return false; }
// The tree's own balancing is left out: without it a tree is deeper, but it is in order.
struct Node { unsigned color; Node* parent; Node* left; Node* right; unsigned key; float value; };
extern "C" void __cdecl Rebalance(Node*, Node*&) {}
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
typedef QuadricOptimiserInternals::COptimisedVertex::CGroup CGroup;
typedef bool (FABLE_FASTCALL* Compare)(const CGroup&, const CGroup&);
extern "C" bool __fastcall Heavier(const CGroup&, const CGroup&) { return false; }                 // stands for CompareWeight; the sort below only looks at its address
#pragma comment(linker, "/alternatename:?CompareWeight@CGroup@COptimisedVertex@QuadricOptimiserInternals@@SI_NABV123@0@Z=@Heavier@8")
template<> void __fastcall std::sort<CGroup*, Compare>(CGroup* first, CGroup* last, Compare compare)
{
    Note("sort %d%s; ", (int)(last - first), compare == (Compare)Heavier ? "" : " with another order");
    for (CGroup* a = first; a < last; ++a) { Note("%u ", a->BoneIndex); for (CGroup* b = a; b > first && b[-1].BoneWeight < b->BoneWeight; --b) { CGroup c = *b; *b = b[-1]; b[-1] = c; } }
}
static int Fail(const char* what, int n) { printf("FAIL %s %d, calls: %s\n", what, n, g_log); return 1; }
extern "C" void __fastcall Limit(unsigned char* self, int, unsigned long most);
#pragma comment(linker, "/alternatename:@Limit@12=?LimitGroupCount@COptimisedVertex@QuadricOptimiserInternals@@QAEXK@Z")
// Nothing else of the object runs here.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\n"); fflush(stdout); exit(16); }
static union { double align; unsigned char bytes[0xb8]; Node* words[46]; } g_vertex, g_before;                 // Groups at +0x9C: head, number
static Node* Grow(int from, int to, const float* w, Node* parent)
{
    if (from >= to) return 0; int m = (from + to) / 2; Node* x = (Node*)Own(sizeof(Node)); x->color = 1; x->parent = parent; x->key = 3 * m + 1; x->value = w[m]; x->left = Grow(from, m, w, x); x->right = Grow(m + 1, to, w, x); return x;
}
static char g_text[512]; static int g_seen; static bool g_good;
static void Walk(Node* x, Node* parent) { if (x == 0 || ++g_seen > 40) return; if (x->parent != parent || !Freed(x, 0)) g_good = false; Walk(x->left, x); sprintf(g_text + strlen(g_text), "%u:%g ", x->key, x->value); Walk(x->right, x); }
static bool Try(const float* w, int n, unsigned most, const char* want)                             // groups 1, 4, 7 ... with the weights w
{
    int i; memset(&g_vertex, 0x7f, sizeof g_vertex); g_count = 0; g_log[0] = 0; Node* head = (Node*)Own(sizeof(Node)); Node* x; head->color = 0; head->key = 999; head->value = 999;
    head->parent = Grow(0, n, w, head); head->left = head->right = head; if (n) { for (x = head->parent; x->left; x = x->left) {} head->left = x; for (x = head->parent; x->right; x = x->right) {} head->right = x; }
    g_vertex.words[39] = head; g_vertex.words[40] = (Node*)n; g_before = g_vertex;
    g_watch = 1; Limit(g_vertex.bytes, 0, most); g_watch = 0;
    int left = n < (int)most ? n : (int)most; char log[256]; sprintf(log, "sort %d; ", n); for (i = 0; i < n; ++i) sprintf(log + strlen(log), "%d ", 3 * i + 1);
    g_text[0] = 0; g_seen = 0; g_good = true; Walk(head->parent, head);
    if (strcmp(log, g_log) != 0 || strcmp(g_text, want) != 0 || !g_good || g_seen != left || g_vertex.words[40] != (Node*)left) { printf("groups %s number %d\n", g_text, (int)g_vertex.words[40]); return false; }
    if (left == 0 ? head->left != head || head->right != head : head->left->key != (unsigned)atoi(want) || head->left->left != 0 || head->right->right != 0) return false;
    for (i = 1; i <= n; ++i) if (g_blocks[i].freed != 1) return false;                                 // every old node
    if (n && (g_blocks[n + 1].size != (unsigned)n * 8 || g_blocks[n + 1].freed != 1)) return false;    // the list of the groups, in one block
    g_before.words[40] = g_vertex.words[40]; return g_count == 1 + n + (n != 0) + left && memcmp(&g_before, &g_vertex, sizeof g_vertex) == 0;
}

int main()
{
    static const float w[11] = { 1, 4, 2, 8, 0.5f, 16, 3, 32, 0.25f, 5, 64 };
    if (!Try(w, 0, 4, "")) return Fail("no groups", 0);
    if (!Try(w, 3, 3, "1:1 4:4 7:2 ")) return Fail("as many as allowed", 0);
    if (!Try(w, 6, 9, "1:1 4:4 7:2 10:8 13:0.5 16:16 ")) return Fail("fewer than allowed", 0);
    if (!Try(w, 2, 2, "1:1 4:4 ")) return Fail("two", 0);
    if (!Try(w, 3, 0, "")) return Fail("none allowed", 0);
    static const float three[4] = { 1, 8, 6, 2 }, four[5] = { 8, 1, 4, 2, 2 }, five[6] = { 1, 2, 4, 4, 2, 4 };
    if (!Try(three, 4, 1, "4:1 ")) return Fail("one of four", 0);
    if (!Try(three, 4, 3, "4:0.5 7:0.375 10:0.125 ")) return Fail("three of four", 0);
    if (!Try(four, 5, 4, "1:0.5 7:0.25 10:0.125 13:0.125 ")) return Fail("four of five", 0);
    if (!Try(five, 6, 5, "4:0.125 7:0.25 10:0.25 13:0.125 16:0.25 ")) return Fail("five of six", 0);
    static const float ten[12] = { 4, 1, 4, 2, 2, 4, 2, 8, 1, 4, 1, 1 };
    if (!Try(ten, 12, 10, "1:0.125 4:0.03125 7:0.125 10:0.0625 13:0.0625 16:0.125 19:0.0625 22:0.25 25:0.03125 28:0.125 ")) return Fail("ten of twelve", 0);
    printf("00aca5f0_TEST PASS\n");
    return 0;
}
