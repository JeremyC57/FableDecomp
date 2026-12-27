// behaviour test for 0x004540D3: CAbilityDef::Copy assigns the base part once, then the one member, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
enum EHeroAbility { EHeroAbility_Low = 0, EHeroAbility_High = 0x7fffffff };
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CAbilityDef : public CDefClassBase { public:
    EHeroAbility Ability;
    void Copy(const CDefClassBase* other);
};
void CAbilityDef::Copy(const CDefClassBase* other)
{
    const CAbilityDef& source = *(const CAbilityDef*)other;
    CDefClassBase::operator=(source);
    Ability = source.Ability;
}

int main()
{
    CAbilityDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.Ability = (EHeroAbility)3;
    b.Ability = (EHeroAbility)0;
    CAbilityDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.Ability != a.Ability) ok = 0;
    if (before.Ability != a.Ability) ok = 0;
    if (!ok) { std::printf("004540d3_TEST FAIL\n"); return 1; }
    std::printf("CAbilityDef_004540d3_TEST PASS\n");
    return 0;
}
