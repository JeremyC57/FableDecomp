// behaviour test for 0x009E15E0 std::vector<CQuickDrawTriInfo>::erase(first, last): the tail is assigned down onto first in order through
// operator=, each vacated record past the new finish is destroyed once (CTexture::Uninitialise, then ~CWideString), finish moves back by
// last - first and first is returned; an empty range destroys nothing; erase(begin, end) empties the vector.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/compiled/00/9e/CQuickDrawTriInfoVector_Erase_009e15e0.cpp"

static int g_Assigned;
static int g_Uninitialised;
static int g_StringsDestroyed;
static int g_Order[64];
static int g_OrderCount;

CQuickDrawTriInfo& CQuickDrawTriInfo::operator=(const CQuickDrawTriInfo& other)
{
    ++g_Assigned;
    StringFlags = other.StringFlags;
    return *this;
}
void CTexture::Uninitialise()
{
    ++g_Uninitialised;
    g_Order[g_OrderCount++] = 1;
}
CWideString::~CWideString()
{
    ++g_StringsDestroyed;
    g_Order[g_OrderCount++] = 2;
}

struct VectorLayout { CQuickDrawTriInfo* start; CQuickDrawTriInfo* finish; CQuickDrawTriInfo* end; };

static CQuickDrawTriInfo* Make(VectorLayout& v, int n)
{
    CQuickDrawTriInfo* p = static_cast<CQuickDrawTriInfo*>(malloc(sizeof(CQuickDrawTriInfo) * 8));
    memset(p, 0, sizeof(CQuickDrawTriInfo) * 8);
    for (int k = 0; k < n; ++k) p[k].StringFlags = 100 + k;
    v.start = p; v.finish = p + n; v.end = p + 8;
    return p;
}
static void Reset() { g_Assigned = g_Uninitialised = g_StringsDestroyed = g_OrderCount = 0; }

int main()
{
    VectorLayout raw;
    CQuickDrawTriInfo* p = Make(raw, 6);
    std::vector<CQuickDrawTriInfo>& v = *reinterpret_cast<std::vector<CQuickDrawTriInfo>*>(&raw);
    Reset();
    CQuickDrawTriInfo* r = v.erase(p + 1, p + 3);
    if (r != p + 1 || raw.finish != p + 4 || g_Assigned != 3 || g_Uninitialised != 2 || g_StringsDestroyed != 2 ||
        p[0].StringFlags != 100 || p[1].StringFlags != 103 || p[2].StringFlags != 104 || p[3].StringFlags != 105 ||
        g_Order[0] != 1 || g_Order[1] != 2 || g_Order[2] != 1 || g_Order[3] != 2)
    { printf("FABLETLC_QUICKDRAW_ERASE_BEHAVIOR FAIL code=1\n"); return 1; }
    Reset();
    r = v.erase(p + 2, p + 2);
    if (r != p + 2 || raw.finish != p + 4 || g_Assigned != 2 || g_Uninitialised != 0 || g_StringsDestroyed != 0)
    { printf("FABLETLC_QUICKDRAW_ERASE_BEHAVIOR FAIL code=2\n"); return 2; }
    Reset();
    r = v.erase(p, raw.finish);
    if (r != p || raw.finish != p || g_Assigned != 0 || g_Uninitialised != 4 || g_StringsDestroyed != 4)
    { printf("FABLETLC_QUICKDRAW_ERASE_BEHAVIOR FAIL code=3\n"); return 3; }
    free(p);
    printf("FABLETLC_QUICKDRAW_ERASE_BEHAVIOR PASS\n");
    return 0;
}
