// Behaviour test of 0x00C1B470, run on the object of the row: after the repair of random insertions: the root is black, no red node has a red child, every path has the same number of black nodes, the order holds; both rotations are called with the right node
#define ROW "00c1b470"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// the stack below every call of the row's function is filled with 0x5A: a start value that it does not store is noticed
static char g_dirt; static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*Fill)() = FillStack; template <class P> static P Dirty(P p) { Fill(); return p; }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
struct PKCTRRedblackMapNode { PKCTRRedblackMapNode *left, *right, *parent; long red; unsigned long key; void* value; }; typedef PKCTRRedblackMapNode N;
class PKCTRRedblackMap { public: void* allocator; N nil; N* root; N* last; void RotateLeft(N*); void RotateRight(N*); void InsertFixup(N*); long Insert(const unsigned long* key, void* const* value); };
static PKCTRRedblackMap g_map; static N g_node[600]; static int g_n;
static N* Mk(unsigned long key, N* l, N* r) { N* n = &g_node[g_n++]; n->key = key; n->left = l ? l : &g_map.nil; n->right = r ? r : &g_map.nil; n->parent = 0; if (l) l->parent = n; if (r) r->parent = n; return n; }
static int g_l, g_r; void PKCTRRedblackMap::RotateLeft(N* x) { ++g_l; N* y = x->right; x->right = y->left; if (y->left != &nil) y->left->parent = x; if (y != &nil) y->parent = x->parent; if (x->parent) { if (x == x->parent->left) x->parent->left = y; else x->parent->right = y; } else root = y; y->left = x; if (x != &nil) x->parent = y; }
void PKCTRRedblackMap::RotateRight(N* x) { ++g_r; N* y = x->left; x->left = y->right; if (y->right != &nil) y->right->parent = x; if (y != &nil) y->parent = x->parent; if (x->parent) { if (x == x->parent->right) x->parent->right = y; else x->parent->left = y; } else root = y; y->right = x; if (x != &nil) x->parent = y; }
static int Blacks(N* n, unsigned long lo, unsigned long hi) { if (n == &g_map.nil) return 1; CHECK(n->key > lo && n->key < hi); if (n->red) CHECK(!n->left->red && !n->right->red); int a = Blacks(n->left, lo, n->key), b = Blacks(n->right, n->key, hi); CHECK(a == b); return a + !n->red; }
int main()
{
    unsigned long seed = 12345; for (int run = 0; run < 12; ++run) { g_n = 0; memset(&g_map, 0, sizeof g_map); g_map.nil.left = g_map.nil.right = g_map.root = &g_map.nil;
        for (int i = 0; i < 40 && g_bad < 5; ++i) { seed = seed * 1103515245 + 12345; unsigned long key = run == 0 ? i + 1 : run == 1 ? 100 - i : (seed >> 8) % 100000 + 1; N *p = 0, *c = g_map.root; while (c != &g_map.nil && c->key != key) { p = c; c = key < c->key ? c->left : c->right; } if (c != &g_map.nil) continue; N* x = Mk(key, 0, 0); x->parent = p; x->red = 1; if (p) { if (key < p->key) p->left = x; else p->right = x; } else g_map.root = x;
            Dirty(&g_map)->InsertFixup(x); CHECK(!g_map.root->red && !g_map.nil.red); Blacks(g_map.root, 0, 0xffffffff); } } CHECK(g_l > 50 && g_r > 50);
    { memset(&g_map, 0, sizeof g_map); g_map.nil.left = g_map.nil.right = &g_map.nil; g_n = 0; N* x = Mk(10, 0, 0); g_map.root = Mk(30, Mk(20, x, 0), Mk(40, 0, 0)); for (int i = 0; i < g_n; ++i) g_node[i].red = &g_node[i] == x || &g_node[i] == g_map.root; Dirty(&g_map)->InsertFixup(x); CHECK(x->red && !g_map.root->red && g_map.root->key == 30 && !x->parent->red); }   // the parent is black and the root still red: the root turns black, nothing else changes
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c1b470_TEST FAIL\n"); return 1; }
    printf("00c1b470_TEST PASS\n");
    return 0;
}
