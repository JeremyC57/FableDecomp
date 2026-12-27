// behaviour test for 0x00453DC7: CHairCardDef::Copy assigns the base part once, then the one member, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CHairCardDef : public CDefClassBase { public:
    long HairObject;
    void Copy(const CDefClassBase* other);
};
void CHairCardDef::Copy(const CDefClassBase* other)
{
    const CHairCardDef& source = *(const CHairCardDef*)other;
    CDefClassBase::operator=(source);
    HairObject = source.HairObject;
}

int main()
{
    CHairCardDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.HairObject = 4660;
    b.HairObject = 0;
    CHairCardDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.HairObject != a.HairObject) ok = 0;
    if (before.HairObject != a.HairObject) ok = 0;
    if (!ok) { std::printf("00453dc7_TEST FAIL\n"); return 1; }
    std::printf("CHairCardDef_00453dc7_TEST PASS\n");
    return 0;
}
