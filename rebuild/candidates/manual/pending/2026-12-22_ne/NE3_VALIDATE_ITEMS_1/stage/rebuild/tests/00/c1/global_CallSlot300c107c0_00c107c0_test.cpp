// Behaviour test for CValidateHashedItems::Visit (0x00C107C0); runs the row's own code: slot 3 of the item is called once, on the item, and no other slot.
#include "../src/compiled/00/c1/global_CallSlot300c107c0_00c107c0.cpp"      // the row's own code
#include <cstdio>
static int g_others, g_validated; static void* g_self;
struct SItem {                                              // a class table of its own
    virtual void Slot0() { ++g_others; } virtual void Slot1() { ++g_others; } virtual void Slot2() { ++g_others; }
    virtual void Slot3() { ++g_validated; g_self = this; }
    virtual void Slot4() { ++g_others; } virtual void Slot5() { ++g_others; } virtual void Slot6() { ++g_others; } virtual void Slot7() { ++g_others; } virtual void Slot8() { ++g_others; }
};
#define CHECK(x) if (!(x)) { std::printf("00c107c0 FAIL: %s\n", #x); return 1; }
int main()
{
    SItem first, second; CValidateHashedItems visitor;
    visitor.Visit(reinterpret_cast<CListItem*>(&first)); CHECK(g_validated == 1 && g_self == &first);
    static_cast<CItemVisitor&>(visitor).Visit(reinterpret_cast<CListItem*>(&second)); CHECK(g_validated == 2 && g_self == &second && g_others == 0);
    std::printf("00c107c0_TEST PASS\n");
    return 0;
}
