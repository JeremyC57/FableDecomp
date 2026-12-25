// behaviour test for 0x004E1394: CResurrectionItemDef::Copy assigns the base part once, then the one member, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CResurrectionItemDef : public CDefClassBase { public:
    long OnUseParticleEffect;
    void Copy(const CDefClassBase* other);
};
void CResurrectionItemDef::Copy(const CDefClassBase* other)
{
    const CResurrectionItemDef& source = *(const CResurrectionItemDef*)other;
    CDefClassBase::operator=(source);
    OnUseParticleEffect = source.OnUseParticleEffect;
}

int main()
{
    CResurrectionItemDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.OnUseParticleEffect = 4660;
    b.OnUseParticleEffect = 0;
    CResurrectionItemDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.OnUseParticleEffect != a.OnUseParticleEffect) ok = 0;
    if (before.OnUseParticleEffect != a.OnUseParticleEffect) ok = 0;
    if (!ok) { std::printf("004e1394_TEST FAIL\n"); return 1; }
    std::printf("PASS_004e1394\n");
    return 0;
}
