// behaviour test for 0x004E077D: CGiftDef::Copy assigns the base part once, then each of the 2 members, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
enum EGiftType { EGiftType_Low = 0, EGiftType_High = 0x7fffffff };
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CGiftDef : public CDefClassBase { public:
    EGiftType Type;
    bool IsWeddingRing;
    void Copy(const CDefClassBase* other);
};
void CGiftDef::Copy(const CDefClassBase* other)
{
    const CGiftDef& source = *(const CGiftDef*)other;
    CDefClassBase::operator=(source);
    Type = source.Type;
    IsWeddingRing = source.IsWeddingRing;
}

int main()
{
    CGiftDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.Type = (EGiftType)3; a.IsWeddingRing = true;
    b.Type = (EGiftType)0; b.IsWeddingRing = false;
    CGiftDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.Type != a.Type || b.IsWeddingRing != a.IsWeddingRing) ok = 0;
    if (before.Type != a.Type || before.IsWeddingRing != a.IsWeddingRing) ok = 0;
    if (!ok) { std::printf("004e077d_TEST FAIL\n"); return 1; }
    std::printf("GIFTCOPY_OK\n");
    return 0;
}
