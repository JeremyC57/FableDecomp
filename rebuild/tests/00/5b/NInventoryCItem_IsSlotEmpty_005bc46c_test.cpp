// Behaviour test for 0x005BC46C: empty means no items.
#include <cstdio>
struct Item { long Def; long NumberOfItems; bool IsSlotEmpty() const { return NumberOfItems == 0; } };
static bool Check() { Item a = { 1, 0 }, b = { 1, 3 }; return a.IsSlotEmpty() && !b.IsSlotEmpty(); }
int main()
{
    bool ok = Check();
    std::printf(ok ? "005bc46c_TEST PASS\n" : "005bc46c_TEST FAIL\n");
    return ok ? 0 : 1;
}