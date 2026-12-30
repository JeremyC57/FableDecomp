// Behaviour test for 0x00BD8B30: _M_copy(x, p) of map<unsigned long, CArray<C3DVector> > -- the copy has the same shape, colours, keys and points, stands under p and shares nothing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Point { float X, Y, Z; }; struct Points { Point* First; Point* Last; Point* End; };
static void Make(Points& points, int count, int room, float value) { points.First = count + room ? (Point*)malloc((count + room) * sizeof(Point)) : 0; points.Last = points.First + count; points.End = points.Last + room; for (int i = 0; i < count; ++i) { points.First[i].X = value + i; points.First[i].Y = value + i + 0.25f; points.First[i].Z = value + i + 0.5f; } }
static bool Holds(const Points& points, int count, float value) { if (points.Last - points.First != count) return false; for (int i = 0; i < count; ++i) if (points.First[i].X != value + i || points.First[i].Y != value + i + 0.25f || points.First[i].Z != value + i + 0.5f) return false; return true; }

struct Node { char Colour; char Rest[3]; Node* Parent; Node* Left; Node* Right; unsigned long Key; Points Scalings; };
extern "C" Node* __fastcall Function(void* tree, void*, const Node* x, Node* p);
#pragma comment(linker, "/alternatename:@Function@16=?_M_copy@?$_Rb_tree@KU?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@PAU32@0@Z")

static Node g_node[64]; static int g_nodes; static int g_seed = 7; static int Any(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)((unsigned)(g_seed >> 16) & 0x7FFF) % n; }
static Node* Build(int size, Node* parent) { if (!size) return 0; Node* n = g_node + g_nodes; memset(n, 0x33, sizeof *n); n->Key = 1000 + g_nodes++; n->Colour = (char)(n->Key % 3 == 0); n->Parent = parent; Make(n->Scalings, Any(5), Any(2), (float)n->Key); int left = Any(size); n->Left = Build(left, n); n->Right = Build(size - 1 - left, n); return n; }
static int Same(const Node* a, const Node* b, const Node* parent) { if (!a || !b) { CHECK(a == b); return 0; } int points = a->Scalings.Last - a->Scalings.First; CHECK(a != b && b->Parent == parent && a->Colour == b->Colour && a->Key == b->Key); CHECK(b < g_node || b >= g_node + 64); CHECK(_msize((void*)b) == sizeof(Node)); CHECK(Holds(b->Scalings, points, (float)a->Key) && (points == 0 || a->Scalings.First != b->Scalings.First)); return 1 + Same(a->Left, b->Left, b) + Same(a->Right, b->Right, b); }

int main()
{
    for (int size = 1; size < 64; ++size) {
        g_nodes = 0; Node head, other; memset(&head, 0x5A, sizeof head); memcpy(&other, &head, sizeof head); Node* x = Build(size, 0); static Node was[64]; memcpy(was, g_node, sizeof was);
        Node* copy = Function(0, 0, x, &head); CHECK(Same(x, copy, &head) == size); CHECK(memcmp(&other, &head, sizeof head) == 0 && memcmp(was, g_node, sizeof was) == 0);
    }
    printf(g_fails ? "00bd8b30_TEST FAIL\n" : "00bd8b30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
