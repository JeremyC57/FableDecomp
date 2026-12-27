// behaviour test for 0x004E0F02: CTavernDef::Copy assigns the base part once, then the one member, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
#include <cstdio>
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CTavernDef : public CDefClassBase { public:
    long BedCost;
    void Copy(const CDefClassBase* other);
};
void CTavernDef::Copy(const CDefClassBase* other)
{
    const CTavernDef& source = *(const CTavernDef*)other;
    CDefClassBase::operator=(source);
    BedCost = source.BedCost;
}

int main()
{
    CTavernDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.BedCost = 4660;
    b.BedCost = 0;
    CTavernDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.BedCost != a.BedCost) ok = 0;
    if (before.BedCost != a.BedCost) ok = 0;
    if (!ok) { std::printf("004e0f02_TEST FAIL\n"); return 1; }
    std::printf("004e0f02_TEST PASS\n");
    return 0;
}
