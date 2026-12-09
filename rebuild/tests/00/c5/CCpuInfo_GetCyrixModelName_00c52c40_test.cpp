// Behaviour test for CCpuInfo::GetCyrixModelName (0x00C52C40): the row body verbatim (with its local CCpuInfo model). Kills: any
// family / model mapping changed (family 4 "MediaGX"; family 5 model 2 "6x86", model 4 "GXm"; family 6 model 0 "6x86MX", model 5
// "Cyrix III") and anything else not "<unknown>" (including the fitted family-5 range test: models 0, 1, 3, 5, 9, -1).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void check(bool v, int line) { if (!v) { printf("FAIL line %d\n", line); exit(1); } }
#define CHECK(c) check((c), __LINE__)
// ---- row (verbatim) ----
struct CCpuInfo {
    unsigned char _pad[4];
    long Family;                                         // +4
    unsigned long Stepping;                              // +8
    long Model;                                          // +0xc
    const char* GetCyrixModelName() const;
};

const char* CCpuInfo::GetCyrixModelName() const
{
    switch (Family) {
    case 4:
        return "MediaGX";
    case 5:
        if (Model == 2)
            return "6x86";
        if (Model == 4)
            return "GXm";
        if (Model < 2 || Model > 4)
            return "<unknown>";
        break;
    case 6:
        if (Model == 0)
            return "6x86MX";
        if (Model == 5)
            return "Cyrix III";
        break;
    }
    return "<unknown>";
}

// ---- end row ----
static const char* Name(long family, long model)
{
    CCpuInfo c; memset(&c, 0, sizeof c); c.Family = family; c.Model = model; c.Stepping = 7;
    return c.GetCyrixModelName();
}
int main()
{
    CHECK(strcmp(Name(4, 0), "MediaGX") == 0);
    CHECK(strcmp(Name(4, 9), "MediaGX") == 0);
    CHECK(strcmp(Name(5, 2), "6x86") == 0);
    CHECK(strcmp(Name(5, 4), "GXm") == 0);
    CHECK(strcmp(Name(6, 0), "6x86MX") == 0);
    CHECK(strcmp(Name(6, 5), "Cyrix III") == 0);
    static const long m5[] = { 0, 1, 3, 5, 9, -1 };
    for (int i = 0; i < 6; ++i) CHECK(strcmp(Name(5, m5[i]), "<unknown>") == 0);
    static const long m6[] = { 1, 2, 4, 6, -1 };
    for (int i = 0; i < 5; ++i) CHECK(strcmp(Name(6, m6[i]), "<unknown>") == 0);
    CHECK(strcmp(Name(3, 2), "<unknown>") == 0);
    CHECK(strcmp(Name(7, 0), "<unknown>") == 0);
    CHECK(strcmp(Name(-1, 5), "<unknown>") == 0);
    printf("00c52c40_TEST PASS\n");
    return 0;
}