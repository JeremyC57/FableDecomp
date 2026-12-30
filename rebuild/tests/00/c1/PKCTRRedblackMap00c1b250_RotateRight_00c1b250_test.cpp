// Behaviour test of 0x00C1B250, run on the object of the row: the child takes the place of the node under its parent, on either side, or as the root; the middle subtree changes hands, the empty one is not written to
#define ROW "00c1b250"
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
static PKCTRRedblackMap g_map; static N g_node[32]; static int g_n;
static N* Mk(unsigned long key, N* l, N* r) { N* n = &g_node[g_n++]; n->key = key; n->left = l ? l : &g_map.nil; n->right = r ? r : &g_map.nil; n->parent = 0; if (l) l->parent = n; if (r) r->parent = n; return n; }
int main()
{
    for (int where = 0; where < 3; ++where) for (int bare = 0; bare < 2; ++bare) { g_n = 0; memset(&g_map, 0, sizeof g_map); g_map.nil.parent = (N*)0x77; N* a = Mk(1, 0, 0); N* b = Mk(3, 0, 0); N* c = Mk(5, 0, 0); N* y = Mk(2, a, b); N* x = Mk(4, y, c); if (bare) y->right = &g_map.nil; N* p = where ? Mk(where == 1 ? 9 : 0, where == 1 ? x : 0, where == 2 ? x : 0) : 0; g_map.root = p ? p : x; g_map.last = (N*)0x66;
        Dirty(&g_map)->RotateRight(x); CHECK(y->parent == p && g_map.root == (p ? p : y)); if (p) CHECK((where == 1 ? p->left : p->right) == y && (where == 1 ? p->right : p->left) == &g_map.nil); if (bare) CHECK(y->right == x && x->left == &g_map.nil && x->parent == y); else CHECK(y->right == x && y->left == a && x->right == c && x->left == b && b->parent == x && x->parent == y); CHECK(g_map.nil.parent == (N*)0x77 && g_map.last == (N*)0x66 && !x->red && !y->red); }
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c1b250_TEST FAIL\n"); return 1; }
    printf("00c1b250_TEST PASS\n");
    return 0;
}
