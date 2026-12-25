// behaviour test for 0x004E0D33: COccupiableDef::Copy assigns the base part once, then the one member, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class COccupiableDef : public CDefClassBase { public:
    unsigned long TypeFlags;
    void Copy(const CDefClassBase* other);
};
void COccupiableDef::Copy(const CDefClassBase* other)
{
    const COccupiableDef& source = *(const COccupiableDef*)other;
    CDefClassBase::operator=(source);
    TypeFlags = source.TypeFlags;
}

int main()
{
    COccupiableDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.TypeFlags = 0xdeadbee0ul;
    b.TypeFlags = 0;
    COccupiableDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.TypeFlags != a.TypeFlags) ok = 0;
    if (before.TypeFlags != a.TypeFlags) ok = 0;
    if (!ok) { std::printf("004e0d33_TEST FAIL\n"); return 1; }
    std::printf("PASS_004e0d33\n");
    return 0;
}
