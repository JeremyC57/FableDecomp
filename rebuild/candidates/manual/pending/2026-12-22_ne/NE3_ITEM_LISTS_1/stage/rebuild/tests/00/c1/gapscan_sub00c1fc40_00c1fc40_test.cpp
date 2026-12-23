// Behaviour test for 0x00C1FC40: CHashedTableItem::GetHash answers its field at +4 itself, not a copy, and writes nothing. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c1/gapscan_sub00c1fc40_00c1fc40.cpp"
static int Check()
{
    static unsigned long m[8]; for (int i = 0; i < 8; ++i) m[i] = 0x1111 * (i + 1);
    const CHashedTableItem* item = reinterpret_cast<const CHashedTableItem*>(m); const unsigned long& answer = item->CHashedTableItem::GetHash();
    if (&answer != &m[1] || answer != 0x2222) return 1;
    for (int j = 0; j < 8; ++j) if (m[j] != (unsigned long)0x1111 * (j + 1)) return 2;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c1fc40 FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c1fc40\n");
    return 0;
}
