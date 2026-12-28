// Behaviour test for 0x0055BD50: NUISystem::CHoverable::IgnoreEvent(EEvent)
// It links the row's own object. Expected from the code of Fable.exe: an event of the set is taken out as in CObserver; for the event of the mouse movement (25) a hovered component (+160) gets slot 144 (OnUnhovered), its flag is cleared, then slot 133 (RemoveFromHoveredList) runs.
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
static char g_component[0x400]; static char* const g_observer = g_component + 4;           // CObserver: set at +4 (header, count), PreventObservation at +10
static void Observe(int count) { Make(count); At<Node*>(g_observer, 4) = &g_header; At<long>(g_observer, 8) = count; }
static Node* g_erased; static Node* g_free;
extern "C" Node* __cdecl Rebalance(Node* node, Node*& root, Node*& leftmost, Node*& rightmost) { CHECK(&root == &g_header.Parent && &leftmost == &g_header.Left && &rightmost == &g_header.Right); CHECK(!g_erased); g_erased = node; return node; }
#pragma comment(linker, "/alternatename:?_Rebalance_for_erase@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@AAPAU32@11@Z=_Rebalance")
extern "C" void __cdecl free(void* p) { if (!g_on) return; CHECK(!g_free); g_free = (Node*)p; memset(p, 0xDD, sizeof(Node)); }
extern "C" void __fastcall Function(void* observer, void*, long event);
#pragma comment(linker, "/alternatename:@Function@12=?IgnoreEvent@CHoverable@NUISystem@@UAEXW4EEvent@2@@Z")
static void __fastcall Unhovered(void* p) { CHECK(p == g_component && At<bool>(g_component, 0x160)); strcat(g_log, "unhovered "); }
static void __fastcall Remove(void* p) { CHECK(p == g_component && !At<bool>(g_component, 0x160)); strcat(g_log, "remove "); }
static void __fastcall Wrong(void*) { CHECK(false); }
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?GAlreadyHovered@CHoverable@NUISystem@@1V?$list@PAVCHoverable@NUISystem@@V?$allocator@PAVCHoverable@NUISystem@@@std@@@std@@A=_Unused")
int main()
{
    g_on = true;
    void* table[152]; int i; for (i = 0; i < 152; ++i) table[i] = (void*)Wrong; table[144] = (void*)Unhovered; table[133] = (void*)Remove;
    for (int count = 0; count < 13; ++count) for (int hovered = 0; hovered < 2; ++hovered) for (long event = 0; event < 140; event += 5) for (int moved = -1; moved < count; ++moved) {
        Observe(count); if (moved >= 0) g_nodes[moved].Value = 25; At<void**>(g_component, 0) = table; At<bool>(g_component, 0x160) = hovered != 0; g_erased = g_free = 0; Function(g_observer, 0, event);
        int place = -1; if (event == 25) place = moved; else if (event && event % 10 == 0 && event / 10 <= count && event / 10 - 1 != moved) place = event / 10 - 1; Node* node = place >= 0 ? &g_nodes[place] : 0;
        CHECK(g_erased == node && g_free == node && At<long>(g_observer, 8) == count - (place >= 0)); bool ends = event == 25 && place >= 0 && hovered; EXPECT(ends ? "unhovered remove " : ""); CHECK(At<bool>(g_component, 0x160) == (hovered && !ends));
    }
    g_on = false;
    printf(g_fails ? "0055bd50_TEST FAIL\n" : "0055bd50_TEST PASS\n");
    return g_fails ? 1 : 0;
}
