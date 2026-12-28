// Behaviour test for 0x0052DEC0: std::__find over the iterator of set<EEvent>
// It links the row's own object. Expected from the code of Fable.exe: the first node from first on with the value, else last; the place of the result is returned.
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
extern "C" Node** __fastcall Function(Node** result, const long* value, Node* first, Node* last, const void* tag);
#pragma comment(linker, "/alternatename:@Function@20=??$__find@U?$_Rb_tree_iterator@W4EEvent@NUISystem@@U?$_Const_traits@W4EEvent@NUISystem@@@std@@@std@@W4EEvent@NUISystem@@@std@@YI?AU?$_Rb_tree_iterator@W4EEvent@NUISystem@@U?$_Const_traits@W4EEvent@NUISystem@@@std@@@0@U10@0ABW4EEvent@NUISystem@@ABUinput_iterator_tag@0@@Z")
int main()
{
    g_on = true;
    for (int count = 0; count < 13; ++count) { Make(count); for (int i = 0; i <= count; ++i) for (int j = i; j <= count; ++j) for (long value = 0; value < 140; value += 5) {
        int k = value % 10 || !value ? j : value / 10 - 1; if (k < i || k > j) k = j; Node* result = 0; CHECK(Function(&result, &value, Place(count, i), Place(count, j), "x") == &result); CHECK(result == Place(count, k)); } }
    g_on = false;
    printf(g_fails ? "0052dec0_TEST FAIL\n" : "0052dec0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
