// Behaviour test for 0x005B2779: _Rb_tree::erase(const key&) of map<CComponent*, pair<long, long> >
// It links the row's own object. Expected from the code of Fable.exe: the range that the two bounds give for the key is erased, after its length was counted; the length is returned, for every range in trees of 0 to 12 nodes.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Node { long Color; Node* Parent; Node* Left; Node* Right; long Value; };
static Node g_header; static Node g_nodes[16];
static Node* Build(int first, int last, Node* parent)                                       // nodes first .. last - 1, in order
{
    if (first >= last) return 0;
    int middle = (first + last) / 2; Node* n = &g_nodes[middle]; n->Color = 1; n->Parent = parent; n->Value = 10 * (middle + 1);
    n->Left = Build(first, middle, n); n->Right = Build(middle + 1, last, n); return n;
}
static void Make(int count) { g_header.Color = 0; g_header.Value = -1; g_header.Parent = Build(0, count, &g_header); g_header.Left = count ? &g_nodes[0] : &g_header; g_header.Right = count ? &g_nodes[count - 1] : &g_header; }
static Node* Place(int count, int i) { return i < count ? &g_nodes[i] : &g_header; }
static struct { Node* Header; unsigned int Count; long Compare; } g_tree; static const long* g_key; static Node* g_first; static Node* g_last;
extern "C" Node* __fastcall Lower(void* tree, void*, const long* key) { CHECK(tree == &g_tree && key == g_key); strcat(g_log, "lower "); return g_first; }
extern "C" Node* __fastcall Upper(void* tree, void*, const long* key) { CHECK(tree == &g_tree && key == g_key); strcat(g_log, "upper "); return g_last; }
extern "C" void __fastcall EraseRange(void* tree, void*, Node* first, Node* last) { CHECK(tree == &g_tree && first == g_first && last == g_last); strcat(g_log, "erase "); memset(g_nodes, 0, sizeof g_nodes); }   // the nodes are gone now
extern "C" unsigned int __fastcall Function(void* tree, void*, const long* key);
#pragma comment(linker, "/alternatename:@Function@12=?erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAEIABQAVCComponent@NUISystem@@@Z")
#pragma comment(linker, "/alternatename:?_M_lower_bound@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@ABQAVCComponent@NUISystem@@@Z=@Lower@12")
#pragma comment(linker, "/alternatename:?_M_upper_bound@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@ABQAVCComponent@NUISystem@@@Z=@Upper@12")
#pragma comment(linker, "/alternatename:?erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@@2@0@Z=@EraseRange@16")
int main()
{
    g_on = true;
    long key = 5; g_key = &key; g_tree.Header = &g_header;
    for (int count = 0; count < 13; ++count) for (int i = 0; i <= count; ++i) for (int j = i; j <= count; ++j) {
        Make(count); g_tree.Count = count; g_first = Place(count, i); g_last = Place(count, j); CHECK(Function(&g_tree, 0, &key) == (unsigned)(j - i)); CHECK(key == 5 && g_tree.Header == &g_header);
        CHECK(!strcmp(g_log, "lower upper erase ") || !strcmp(g_log, "upper lower erase ")); g_log[0] = 0;
    }
    g_on = false;
    printf(g_fails ? "005b2779_TEST FAIL\n" : "005b2779_TEST PASS\n");
    return g_fails ? 1 : 0;
}
