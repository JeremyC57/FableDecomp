// behaviour test for 0x004E0EE3: CTavernTableDef::Copy assigns the base part once, then each of the 2 members, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x25];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x25; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CTavernTableDef : public CDefClassBase { public:
    bool AddTankards;
    bool HighQualityTankards;
    void Copy(const CDefClassBase* other);
};
void CTavernTableDef::Copy(const CDefClassBase* other)
{
    const CTavernTableDef& source = *(const CTavernTableDef*)other;
    CDefClassBase::operator=(source);
    AddTankards = source.AddTankards;
    HighQualityTankards = source.HighQualityTankards;
}

int main()
{
    CTavernTableDef a, b;
    int i;
    for (i = 0; i < 0x25; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.AddTankards = true; a.HighQualityTankards = true;
    b.AddTankards = false; b.HighQualityTankards = false;
    CTavernTableDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x25; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.AddTankards != a.AddTankards || b.HighQualityTankards != a.HighQualityTankards) ok = 0;
    if (before.AddTankards != a.AddTankards || before.HighQualityTankards != a.HighQualityTankards) ok = 0;
    if (!ok) { std::printf("004e0ee3_TEST FAIL\n"); return 1; }
    std::printf("COPY_OK\n");
    return 0;
}
