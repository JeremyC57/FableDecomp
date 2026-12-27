// behaviour test for 0x004E0A4E: CBoastingPodiumDef::Copy assigns the base part once, then the one member, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
#include <cstdio>
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CBoastingPodiumDef : public CDefClassBase { public:
    float HeroOnPodiumRadius;
    void Copy(const CDefClassBase* other);
};
void CBoastingPodiumDef::Copy(const CDefClassBase* other)
{
    const CBoastingPodiumDef& source = *(const CBoastingPodiumDef*)other;
    CDefClassBase::operator=(source);
    HeroOnPodiumRadius = source.HeroOnPodiumRadius;
}

int main()
{
    CBoastingPodiumDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.HeroOnPodiumRadius = 1.5f;
    b.HeroOnPodiumRadius = 0.0f;
    CBoastingPodiumDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.HeroOnPodiumRadius != a.HeroOnPodiumRadius) ok = 0;
    if (before.HeroOnPodiumRadius != a.HeroOnPodiumRadius) ok = 0;
    if (!ok) { std::printf("004e0a4e_TEST FAIL\n"); return 1; }
    std::printf("004e0a4e_TEST PASS\n");
    return 0;
}
