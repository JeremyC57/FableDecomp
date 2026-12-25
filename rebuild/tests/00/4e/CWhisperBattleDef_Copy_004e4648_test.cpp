// behaviour test for 0x004E4648: CWhisperBattleDef::Copy assigns the base part once, then both members, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x3c];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x3c; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CWhisperBattleDef : public CDefClassBase { public:
    long NumGetHitsBeforeSommersault;
    long NumPhase2Potions;
    void Copy(const CDefClassBase* other);
};
void CWhisperBattleDef::Copy(const CDefClassBase* other)
{
    *this = *(const CWhisperBattleDef*)other;
}

int main()
{
    CWhisperBattleDef a, b;
    int i;
    for (i = 0; i < 0x3c; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.NumGetHitsBeforeSommersault = 5; a.NumPhase2Potions = 9;
    b.NumGetHitsBeforeSommersault = 0; b.NumPhase2Potions = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x3c; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.NumGetHitsBeforeSommersault != 5 || b.NumPhase2Potions != 9) ok = 0;
    if (a.NumGetHitsBeforeSommersault != 5 || a.NumPhase2Potions != 9) ok = 0;
    if (!ok) { std::printf("004e4648_TEST FAIL\n"); return 1; }
    std::printf("PASS_004e4648\n");
    return 0;
}
