// behaviour test for 0x004E0331: CHeroDef::Copy assigns the base part once, then each of the 2 members, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
enum EHeroTrainingStatus { EHeroTrainingStatus_Low = 0, EHeroTrainingStatus_High = 0x7fffffff };
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CHeroDef : public CDefClassBase { public:
    long DefaultTitle;
    EHeroTrainingStatus DefaultHeroTrainingStatus;
    void Copy(const CDefClassBase* other);
};
void CHeroDef::Copy(const CDefClassBase* other)
{
    const CHeroDef& source = *(const CHeroDef*)other;
    CDefClassBase::operator=(source);
    DefaultTitle = source.DefaultTitle;
    DefaultHeroTrainingStatus = source.DefaultHeroTrainingStatus;
}

int main()
{
    CHeroDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.DefaultTitle = 4660; a.DefaultHeroTrainingStatus = (EHeroTrainingStatus)4;
    b.DefaultTitle = 0; b.DefaultHeroTrainingStatus = (EHeroTrainingStatus)0;
    CHeroDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.DefaultTitle != a.DefaultTitle || b.DefaultHeroTrainingStatus != a.DefaultHeroTrainingStatus) ok = 0;
    if (before.DefaultTitle != a.DefaultTitle || before.DefaultHeroTrainingStatus != a.DefaultHeroTrainingStatus) ok = 0;
    if (!ok) { std::printf("004e0331_TEST FAIL\n"); return 1; }
    std::printf("COPY_OK\n");
    return 0;
}
