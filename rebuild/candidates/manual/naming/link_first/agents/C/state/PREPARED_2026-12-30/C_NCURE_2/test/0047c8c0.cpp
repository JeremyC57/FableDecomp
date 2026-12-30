// Behaviour test for 0x0047C8C0 the insertion with a hint into the map of log entries by category, linked with the row's object: from every starting set of categories, for every hint and every
// category, the map stays sorted and without doubles, its ends, its count and the links to the parents are right, and the place given back holds the category. A new node is 32 bytes and gets a
// copy of the list of entries; a category that is there already makes no node.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
namespace std {
struct _Rb_tree_node_base { bool Black; _Rb_tree_node_base* Parent; _Rb_tree_node_base* Left; _Rb_tree_node_base* Right; };
template <class T> struct _Rb_global { static void __cdecl _Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root); };
template <> void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root) { x->Black = false; root->Black = true; }   // links stay as inserted
}
typedef std::_Rb_tree_node_base Node;
struct SEntry { long Name, Abbreviated, Content; }; struct SValue { long Category; SEntry* First; SEntry* Last; SEntry* Places; };
static bool g_testing = false; static char g_pool[65536]; static unsigned int g_poolAt = 0;                                // the runtime library asks for memory too, before the test begins
static void* FromPool(unsigned int n) { void* p = g_pool + g_poolAt; g_poolAt += (n + 15) & ~15; if (g_poolAt > sizeof g_pool) exit(4); return p; }
static int g_made; static char g_nodes[32][64];
extern "C" void* __cdecl malloc(unsigned int n) { if (!g_testing) return FromPool(n); if (n == 32) return g_nodes[g_made++ & 31]; static SEntry list[4]; return n == 24 ? list : 0; }
extern "C" void* __fastcall CopyText(long* self, int, const long* from) { *self = *from + 1; return self; }
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@CopyText@12")
extern "C" void __fastcall DropText(long*) { Word("drop?; "); }
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DropText@4")
static Node g_head; static struct { Node* Header; unsigned long Count; char Pad[8]; } g_map;
static long KeyOf(Node* n) { return ((SValue*)(n + 1))->Category; }
extern "C" Node** __fastcall Insert(void* map, int, Node** result, Node* hint, const SValue* value);
#pragma comment(linker, "/alternatename:@Insert@20=?insert_unique@?$_Rb_tree@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@U?$_Select1st@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@5@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@2@@2@U32@ABU?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@2@@Z")
static Node* g_order[32]; static int g_count; static bool g_bad;
static void Walk(Node* n, Node* parent) { if (!n) return; if (n->Parent != parent) g_bad = true; Walk(n->Left, n); g_order[g_count++] = n; Walk(n->Right, n); }
static Node g_start[8][2];
static Node* Build(const long* keys, int first, int last, Node* parent) { if (first >= last) return 0; int m = (first + last) / 2; Node* n = g_start[m]; ((SValue*)(n + 1))->Category = keys[m]; n->Black = parent == &g_head; n->Parent = parent; n->Left = Build(keys, first, m, n); n->Right = Build(keys, m + 1, last, n); return n; }

int main()
{
    static SEntry entries[2] = { { 10, 20, 30 }, { 40, 50, 60 } };
    for (int set = 0; set < 64; ++set) for (long category = 0; category < 6; ++category) for (int at = 0; ; ++at) {
        long keys[6]; int held = 0, k; for (k = 0; k < 6; ++k) if (set >> k & 1) keys[held++] = k;
        if (at > held) break;
        memset(g_nodes, 0x5a, sizeof g_nodes); g_map.Header = &g_head; g_map.Count = held; g_head.Black = false; g_head.Parent = Build(keys, 0, held, &g_head);
        g_head.Left = held ? g_start[0] : &g_head; g_head.Right = held ? g_start[held - 1] : &g_head; g_made = 0;
        SValue value = { category, entries, entries + 2, entries + 2 }; Node* place = 0; Node* hint = at == held ? &g_head : g_start[at]; bool there = (set >> category & 1) != 0;
        g_testing = true; Dirty(); Node** back = Insert(&g_map, 0, &place, hint, &value); g_testing = false;
        CHECK(back == &place && place && KeyOf(place) == category && g_made == (there ? 0 : 1) && (int)g_map.Count == held + g_made && !g_words[0]);
        g_count = 0; g_bad = false; Walk(g_head.Parent, &g_head); CHECK(!g_bad && g_count == held + g_made && g_order[0] == g_head.Left && g_order[g_count - 1] == g_head.Right);
        for (k = 1; k < g_count; ++k) CHECK(KeyOf(g_order[k - 1]) < KeyOf(g_order[k]));
        if (!there) { SValue* v = (SValue*)(place + 1); CHECK(place == (Node*)g_nodes[0] && v->Last - v->First == 2 && v->Places == v->Last && v->First[0].Name == 11 && v->First[0].Abbreviated == 21 && v->First[1].Content == 61); }
    }
    puts("0047c8c0_TEST PASS");
    return 0;
}
