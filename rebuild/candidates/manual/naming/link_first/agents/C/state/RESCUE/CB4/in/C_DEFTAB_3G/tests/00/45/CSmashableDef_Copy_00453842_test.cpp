// behaviour test for 0x00453842: CSmashableDef::Copy assigns the base part once, then each of the 3 members, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x25];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x25; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CSmashableDef : public CDefClassBase { public:
    bool Smashable;
    long ReplacementObject_Val;
    long SmashParticleEmitter;
    void Copy(const CDefClassBase* other);
};
void CSmashableDef::Copy(const CDefClassBase* other)
{
    const CSmashableDef& source = *(const CSmashableDef*)other;
    CDefClassBase::operator=(source);
    Smashable = source.Smashable;
    ReplacementObject_Val = source.ReplacementObject_Val;
    SmashParticleEmitter = source.SmashParticleEmitter;
}

int main()
{
    CSmashableDef a, b;
    int i;
    for (i = 0; i < 0x25; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.Smashable = true; a.ReplacementObject_Val = 4661; a.SmashParticleEmitter = 4662;
    b.Smashable = false; b.ReplacementObject_Val = 0; b.SmashParticleEmitter = 0;
    CSmashableDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x25; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.Smashable != a.Smashable || b.ReplacementObject_Val != a.ReplacementObject_Val || b.SmashParticleEmitter != a.SmashParticleEmitter) ok = 0;
    if (before.Smashable != a.Smashable || before.ReplacementObject_Val != a.ReplacementObject_Val || before.SmashParticleEmitter != a.SmashParticleEmitter) ok = 0;
    if (!ok) { std::printf("00453842_TEST FAIL\n"); return 1; }
    std::printf("CSmashableDef_00453842_TEST PASS\n");
    return 0;
}
