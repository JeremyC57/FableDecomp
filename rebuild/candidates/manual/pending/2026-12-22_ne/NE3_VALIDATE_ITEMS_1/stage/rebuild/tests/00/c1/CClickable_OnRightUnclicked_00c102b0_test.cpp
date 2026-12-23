// Behaviour test for CItemDispatcher::ValidateAllItems (0x00C102B0); runs the row's own code: slot 10 of the dispatcher's own list gets the
// one visitor, slot 10 of the index at +0x10 the other, and nothing else is called.
#include "../src/compiled/00/c1/CClickable_OnRightUnclicked_00c102b0.cpp"      // the row's own code
#include <cstdio>
#include <new>
static void* g_freed; static int g_frees, g_visits;
void __cdecl operator delete(void* p) { ++g_frees; g_freed = p; }
void CValidateKeyedItems::Visit(CListItem*) { ++g_visits; }
void CValidateHashedItems::Visit(CListItem*) { g_visits += 100; }
#define CHECK(x) if (!(x)) { std::printf("00c102b0 FAIL: %s\n", #x); return 1; }
static int g_others, g_calls; static void* g_list[4]; static void* g_visitor[4]; static void* g_table[4]; static int g_seen[4];
struct SList {                                              // a class table of its own: only slot 10 may be called; it visits one item
    virtual void Slot0() { ++g_others; } virtual void Slot1() { ++g_others; } virtual void Slot2() { ++g_others; } virtual void Slot3() { ++g_others; } virtual void Slot4() { ++g_others; }
    virtual void Slot5() { ++g_others; } virtual void Slot6() { ++g_others; } virtual void Slot7() { ++g_others; } virtual void Slot8() { ++g_others; } virtual void Slot9() { ++g_others; }
    virtual void Slot10(CItemVisitor* visitor) { g_list[g_calls] = this; g_visitor[g_calls] = visitor; g_table[g_calls] = *reinterpret_cast<void**>(visitor); visitor->Visit(0); g_seen[g_calls++] = g_visits; }
    virtual void Slot11() { ++g_others; }
    long rest[3];
};
int main()
{
    static SList lists[2]; CHECK(sizeof(SList) == 0x10 && sizeof(CItemDispatcher) == 0x20);
    reinterpret_cast<CItemDispatcher*>(lists)->ValidateAllItems();
    CHECK(g_calls == 2 && g_others == 0);
    CHECK(g_list[0] == &lists[0] && g_list[1] == &lists[1]);              // the dispatcher itself, then the index at +0x10
    CHECK(g_seen[0] == 1 && g_seen[1] == 101 && g_table[0] != g_table[1]); // the visitor of keyed items first, then the one of hashed items
    CHECK(g_visitor[0] != g_visitor[1] && g_frees == 0);
    std::printf("00c102b0_TEST PASS\n");
    return 0;
}
