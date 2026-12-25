// behaviour test for 0x004E0CC0: CSummonableCreatureDef::Copy assigns the base part once, then each of the 2 members, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
class CDefString { public: long TablePos; };
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CSummonableCreatureDef : public CDefClassBase { public:
    float Rank;
    CDefString SummonedBrain;
    void Copy(const CDefClassBase* other);
};
void CSummonableCreatureDef::Copy(const CDefClassBase* other)
{
    const CSummonableCreatureDef& source = *(const CSummonableCreatureDef*)other;
    CDefClassBase::operator=(source);
    Rank = source.Rank;
    SummonedBrain = source.SummonedBrain;
}

int main()
{
    CSummonableCreatureDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.Rank = 1.5f; a.SummonedBrain.TablePos = 78;
    b.Rank = 0.0f; b.SummonedBrain.TablePos = 0;
    CSummonableCreatureDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.Rank != a.Rank || b.SummonedBrain.TablePos != a.SummonedBrain.TablePos) ok = 0;
    if (before.Rank != a.Rank || before.SummonedBrain.TablePos != a.SummonedBrain.TablePos) ok = 0;
    if (!ok) { std::printf("004e0cc0_TEST FAIL\n"); return 1; }
    std::printf("COPY_OK\n");
    return 0;
}
