// behaviour test for 0x00453AC7: CSpecialAbilitiesForcePushDataDef::Copy assigns the base part once, then the one member, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CSpecialAbilitiesForcePushDataDef : public CDefClassBase { public:
    float Damage;
    void Copy(const CDefClassBase* other);
};
void CSpecialAbilitiesForcePushDataDef::Copy(const CDefClassBase* other)
{
    const CSpecialAbilitiesForcePushDataDef& source = *(const CSpecialAbilitiesForcePushDataDef*)other;
    CDefClassBase::operator=(source);
    Damage = source.Damage;
}

int main()
{
    CSpecialAbilitiesForcePushDataDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.Damage = 1.5f;
    b.Damage = 0.0f;
    CSpecialAbilitiesForcePushDataDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.Damage != a.Damage) ok = 0;
    if (before.Damage != a.Damage) ok = 0;
    if (!ok) { std::printf("00453ac7_TEST FAIL\n"); return 1; }
    std::printf("PASS_00453ac7\n");
    return 0;
}
