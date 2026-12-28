// Behaviour test for 0x0052D900: NUISystem::CObserver::IsObservingEvent(EEvent)
// It links the row's own object. Expected from the code of Fable.exe: false while observation is prevented, else whether the event is in the set.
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
extern "C" bool __fastcall Function(void* observer, void*, long event);
#pragma comment(linker, "/alternatename:@Function@12=?IsObservingEvent@CObserver@NUISystem@@UAE_NW4EEvent@2@@Z")
int main()
{
    g_on = true;
    for (int count = 0; count < 13; ++count) { Observe(count); for (int prevent = 0; prevent < 2; ++prevent) for (long event = 0; event < 140; event += 5) { At<bool>(g_observer, 0x10) = prevent != 0; CHECK(Function(g_observer, 0, event) == (!prevent && event && event % 10 == 0 && event / 10 <= count)); } }
    g_on = false;
    printf(g_fails ? "0052d900_TEST FAIL\n" : "0052d900_TEST PASS\n");
    return g_fails ? 1 : 0;
}
