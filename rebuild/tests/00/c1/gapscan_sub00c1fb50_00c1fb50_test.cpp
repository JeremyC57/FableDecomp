// Behaviour test for 0x00C1FB50: CHashedListItem::GetKey answers its field at +4 itself, not a copy, and writes nothing. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c1/gapscan_sub00c1fb50_00c1fb50.cpp"
static int Check()
{
    static unsigned long m[8]; for (int i = 0; i < 8; ++i) m[i] = 0x1111 * (i + 1);
    const CHashedListItem* item = reinterpret_cast<const CHashedListItem*>(m); const unsigned long& answer = item->CHashedListItem::GetKey();
    if (&answer != &m[1] || answer != 0x2222) return 1;
    for (int j = 0; j < 8; ++j) if (m[j] != (unsigned long)0x1111 * (j + 1)) return 2;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c1fb50 FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c1fb50\n");
    return 0;
}
