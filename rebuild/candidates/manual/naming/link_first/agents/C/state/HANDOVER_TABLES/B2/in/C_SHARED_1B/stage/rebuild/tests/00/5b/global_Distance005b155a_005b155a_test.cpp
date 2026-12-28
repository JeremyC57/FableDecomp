// Behaviour test for 0x005B155A: std::__distance over the iterator of map<CComponent*, CList*>
// It links the row's own object. Expected from the code of Fable.exe: the number of steps from first to last, for every two places in trees of 0 to 12 nodes; the iterators stay as they are.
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
extern "C" long __cdecl Function(Node* const* first, Node* const* last, const void* tag);
#pragma comment(linker, "/alternatename:_Function=??$__distance@U?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@2@@std@@@std@@YAHABU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@2@@0@0ABUinput_iterator_tag@0@@Z")
int main()
{
    g_on = true;
    for (int count = 0; count < 13; ++count) { Make(count); for (int i = 0; i <= count; ++i) for (int j = i; j <= count; ++j) { Node* first = Place(count, i); Node* last = Place(count, j); CHECK(Function(&first, &last, "x") == j - i); CHECK(first == Place(count, i) && last == Place(count, j)); } }
    g_on = false;
    printf(g_fails ? "005b155a_TEST FAIL\n" : "005b155a_TEST PASS\n");
    return g_fails ? 1 : 0;
}
