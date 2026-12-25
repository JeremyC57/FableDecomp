// behaviour test for 0x004E157C: CCarriedReadableDef::Copy assigns the base part once, then each of the 2 members, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CCarriedReadableDef : public CDefClassBase { public:
    long TitleTextTag_TablePos;
    long BodyTextTag_TablePos;
    void Copy(const CDefClassBase* other);
};
void CCarriedReadableDef::Copy(const CDefClassBase* other)
{
    const CCarriedReadableDef& source = *(const CCarriedReadableDef*)other;
    CDefClassBase::operator=(source);
    TitleTextTag_TablePos = source.TitleTextTag_TablePos;
    BodyTextTag_TablePos = source.BodyTextTag_TablePos;
}

int main()
{
    CCarriedReadableDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.TitleTextTag_TablePos = 4660; a.BodyTextTag_TablePos = 4661;
    b.TitleTextTag_TablePos = 0; b.BodyTextTag_TablePos = 0;
    CCarriedReadableDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.TitleTextTag_TablePos != a.TitleTextTag_TablePos || b.BodyTextTag_TablePos != a.BodyTextTag_TablePos) ok = 0;
    if (before.TitleTextTag_TablePos != a.TitleTextTag_TablePos || before.BodyTextTag_TablePos != a.BodyTextTag_TablePos) ok = 0;
    if (!ok) { std::printf("004e157c_TEST FAIL\n"); return 1; }
    std::printf("COPY_OK\n");
    return 0;
}
