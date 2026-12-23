// Behaviour test for 0x00C1EE00: the action keeps the dispatcher and the item. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c1/CDateAndTime_CDateAndTime_00c1ee00.cpp"
static int Check()
{
    static void* raw[4]; raw[2] = raw[3] = raw; static char one, two;
    new (raw) CItemAction(reinterpret_cast<CItemDispatcher*>(&one), reinterpret_cast<CItem*>(&two));
    if (raw[0] != &one || raw[1] != &two || raw[2] != raw || raw[3] != raw) return 1;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c1ee00 FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c1ee00\n");
    return 0;
}
