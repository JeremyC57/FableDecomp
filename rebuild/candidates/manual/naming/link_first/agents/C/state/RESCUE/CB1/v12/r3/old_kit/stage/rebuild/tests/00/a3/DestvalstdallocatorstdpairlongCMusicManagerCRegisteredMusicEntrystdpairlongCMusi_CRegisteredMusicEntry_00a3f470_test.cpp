// The destructor of the row, run on a pair in raw memory: the two strings are destroyed once each, the second first; the pointer is left alone.
#include <stdio.h>
#include "../src/compiled/00/a3/DestvalstdallocatorstdpairlongCMusicManagerCRegisteredMusicEntrystdpairlongCMusi_CRegisteredMusicEntry_00a3f470.cpp"
static void* g_seen[4];
static int g_count;
CCharString::~CCharString() { if (g_count < 4) g_seen[g_count] = this; ++g_count; }
int main(void)
{
    long raw[4] = { 1, 2, 3, 4 };
    EmitDestructor_00a3f470(reinterpret_cast<TDestroyed*>(raw));
    if (g_count != 2 || g_seen[0] != raw + 1 || g_seen[1] != raw) { printf("FAIL_00a3f470 order\n"); return 1; }
    if (raw[2] != 3 || raw[3] != 4) { printf("FAIL_00a3f470 pointer\n"); return 1; }
    printf("PASS_00a3f470\n");
    return 0;
}
