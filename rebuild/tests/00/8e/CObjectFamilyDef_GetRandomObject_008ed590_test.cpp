// behaviour test for 0x008ED590 CObjectFamilyDef::GetRandomObject: an empty family returns 0 and leaves the world seed alone; otherwise the
// seed steps once (*0x24A1 + 0x24DF, then GFROR13) and the entry whose running Probability first exceeds seed % total is returned;
// a zero total draws 0 and returns 0 when no weight exceeds it.
#include <stdio.h>
#include <string.h>
#include "../src/compiled/00/8e/CObjectFamilyDef_GetRandomObject_008ed590.cpp"

long FABLE_FASTCALL GFROR13(unsigned long value) { return (long)((value >> 13) | (value << 19)); }

static unsigned char g_Component[0x161E8];
CMainGameComponent* CMainGameComponent::PMainGameComponent = reinterpret_cast<CMainGameComponent*>(g_Component);   // class-scope initialiser (protected static)
static unsigned char g_Def[sizeof(CObjectFamilyDef)];
static CObjectFamilyEntry g_Entries[4] = { { 101, 1 }, { 102, 0 }, { 103, 2 }, { 104, 5 } };

static void SetObjects(CObjectFamilyEntry* b, CObjectFamilyEntry* e) { memcpy(g_Def + 0x3c, &b, 4); memcpy(g_Def + 0x40, &e, 4); }
static unsigned long& Seed() { return *reinterpret_cast<unsigned long*>(g_Component + 0x1613C); }
static long Expected(unsigned long seed, unsigned long total, const CObjectFamilyEntry* e, int n)
{
    seed = seed * 0x24a1 + 0x24df; seed = (seed >> 13) | (seed << 19);
    long r = total ? (long)(seed % total) : 0, run = 0;
    for (int i = 0; i < n; ++i) { run += e[i].Probability; if (r < run) return e[i].Object; }
    return 0;
}

int main()
{
    const CObjectFamilyDef* def = reinterpret_cast<const CObjectFamilyDef*>(g_Def);
    SetObjects(g_Entries, g_Entries);
    Seed() = 77;
    if (def->GetRandomObject() != 0 || Seed() != 77) { printf("FAIL 1\n"); return 1; }
    SetObjects(g_Entries, g_Entries + 4);
    for (unsigned long s = 1; s < 400; s += 7)
    {
        Seed() = s;
        long want = Expected(s, 8, g_Entries, 4);
        unsigned long next = s * 0x24a1 + 0x24df; next = (next >> 13) | (next << 19);
        if (def->GetRandomObject() != want || Seed() != next || want == 102 || want == 0) { printf("FAIL 2 %lu\n", s); return 2; }
    }
    CObjectFamilyEntry zero[2] = { { 7, 0 }, { 8, 0 } };
    SetObjects(zero, zero + 2);
    Seed() = 5;
    if (def->GetRandomObject() != 0) { printf("FAIL 3\n"); return 3; }
    printf("OBJECT_FAMILY_RANDOM_TEST PASS\n");
    return 0;
}
