// Behaviour test for CNamedTableItem::Validate (0x00C1FE90); runs the row's own code: slot 5 of the item is asked for the table, slot 9 of that table is called once, and no other slot.
#include "../src/compiled/00/c1/CIntelligentPointer00c1fe00_Validate_00c1fe90.cpp"      // the row's own code
#include <cstdio>
#define CHECK(x) if (!(x)) { std::printf("00c1fe90 FAIL: %s\n", #x); return 1; }
static int g_others, g_asked, g_validated; static void* g_item; static void* g_table;
struct STable { virtual void S0() { ++g_others; } virtual void S1() { ++g_others; } virtual void S2() { ++g_others; } virtual void S3() { ++g_others; } virtual void S4() { ++g_others; } virtual void S5() { ++g_others; } virtual void S6() { ++g_others; } virtual void S7() { ++g_others; } virtual void S8() { ++g_others; } virtual void S9() { ++g_validated; g_table = this; } virtual void S10() { ++g_others; } virtual void S11() { ++g_others; } };
struct SItem { STable* table; virtual void S0() { ++g_others; } virtual void S1() { ++g_others; } virtual void S2() { ++g_others; } virtual void S3() { ++g_others; } virtual void S4() { ++g_others; } virtual STable* S5() { ++g_asked; g_item = this; return table; } virtual void S6() { ++g_others; } virtual void S7() { ++g_others; } virtual void S8() { ++g_others; } };
int main()
{
    STable table; SItem item; item.table = &table;
    reinterpret_cast<CNamedTableItem*>(&item)->CNamedTableItem::Validate();
    CHECK(g_asked == 1 && g_item == &item && g_validated == 1 && g_table == &table && g_others == 0);
    std::printf("00c1fe90_TEST PASS\n");
    return 0;
}
