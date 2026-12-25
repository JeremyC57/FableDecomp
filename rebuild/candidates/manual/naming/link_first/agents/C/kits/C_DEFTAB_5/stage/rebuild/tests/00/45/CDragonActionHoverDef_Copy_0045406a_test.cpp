// behaviour test for 0x0045406A: CDragonActionHoverDef::Copy assigns the base part once, then the one member, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CDragonActionHoverDef : public CDefClassBase { public:
    float WindSpeed;
    void Copy(const CDefClassBase* other);
};
void CDragonActionHoverDef::Copy(const CDefClassBase* other)
{
    const CDragonActionHoverDef& source = *(const CDragonActionHoverDef*)other;
    CDefClassBase::operator=(source);
    WindSpeed = source.WindSpeed;
}

int main()
{
    CDragonActionHoverDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.WindSpeed = 1.5f;
    b.WindSpeed = 0.0f;
    CDragonActionHoverDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.WindSpeed != a.WindSpeed) ok = 0;
    if (before.WindSpeed != a.WindSpeed) ok = 0;
    if (!ok) { std::printf("0045406a_TEST FAIL\n"); return 1; }
    std::printf("CDragonActionHoverDef_0045406a_TEST PASS\n");
    return 0;
}
