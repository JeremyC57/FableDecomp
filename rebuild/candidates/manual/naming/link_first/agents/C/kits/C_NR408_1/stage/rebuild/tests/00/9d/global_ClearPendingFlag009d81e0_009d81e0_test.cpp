// Test for 0x009D81E0 DisableVTuneCollection: the function under test comes from the object of its row, here it is only declared.
// It clears its flag, and a second call leaves it cleared.
#include <stdio.h>
bool g_pendingFlag_013964a8;                    // 0x013964A8
void __fastcall DisableVTuneCollection();       // the row
int main()
{
    g_pendingFlag_013964a8 = true;
    DisableVTuneCollection();
    bool ok = !g_pendingFlag_013964a8;
    DisableVTuneCollection();
    ok = ok && !g_pendingFlag_013964a8;
    if (!ok) { puts("009d81e0_TEST FAIL"); return 1; }
    puts("009d81e0_TEST PASS");
    return 0;
}
