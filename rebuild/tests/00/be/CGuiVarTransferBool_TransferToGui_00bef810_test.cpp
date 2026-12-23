// Behaviour test of 0x00BEF810 CVectorMap<long, CCompositeSurfaceInfo>::Sort: std::sort gets [begin, end) and the stored Compare; Dirty is cleared.
#include <cstdio>
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT_OUTOFLINE   // Sort is only declared here: the row's object defines it
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#include "engine/CVectorMap.h"
#include "engine/CCompositeSurfaceInfo.h"

typedef std::pair<long, CCompositeSurfaceInfo>           Pair;
typedef CKeyPairCompareLess<long, CCompositeSurfaceInfo> Less;
typedef CVectorMap<long, CCompositeSurfaceInfo, Less>    Map;

static Pair* g_first;
static Pair* g_last;
static int   g_compare;
static int   g_calls;

namespace std {
template <> void __fastcall sort<Pair*, Less>(Pair* first, Pair* last, Less compare)   // 0x00BEF5C0
{
    g_first = first;
    g_last = last;
    g_compare = *(unsigned char*)&compare;
    ++g_calls;
}
}

int main()
{
    // The 16 bytes of the map: start, finish, end of storage, Compare (+0xC), Dirty (+0xD).
    union { unsigned long words[4]; unsigned char bytes[16]; } raw;
    raw.words[0] = 0x12345678;
    raw.words[1] = 0x12345698;
    raw.words[2] = 0x123456F8;
    raw.words[3] = 0xCCDD01A5;

    ((Map*)&raw)->Sort();

    bool ok = sizeof(Map) == 16 && g_calls == 1
        && g_first == (Pair*)0x12345678 && g_last == (Pair*)0x12345698 && g_compare == 0xA5
        && raw.words[0] == 0x12345678 && raw.words[1] == 0x12345698 && raw.words[2] == 0x123456F8
        && raw.words[3] == 0xCCDD00A5;
    if (ok) printf("TRANSFERTOGUI_OK\n");   // the row's PassPattern in build_candidates.ps1
    else    printf("FAIL calls=%d first=%p last=%p compare=%x word3=%lx\n", g_calls, g_first, g_last, g_compare, raw.words[3]);
    return ok ? 0 : 1;
}
