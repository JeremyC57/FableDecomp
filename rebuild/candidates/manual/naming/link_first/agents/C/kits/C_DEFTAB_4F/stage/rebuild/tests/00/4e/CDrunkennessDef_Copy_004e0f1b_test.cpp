// behaviour test for 0x004E0F1B: CDrunkennessDef::Copy assigns the base part once, then the one member, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
#include <cstdio>
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CDrunkennessDef : public CDefClassBase { public:
    float DrunkennessThresholdMult;
    void Copy(const CDefClassBase* other);
};
void CDrunkennessDef::Copy(const CDefClassBase* other)
{
    const CDrunkennessDef& source = *(const CDrunkennessDef*)other;
    CDefClassBase::operator=(source);
    DrunkennessThresholdMult = source.DrunkennessThresholdMult;
}

int main()
{
    CDrunkennessDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.DrunkennessThresholdMult = 1.5f;
    b.DrunkennessThresholdMult = 0.0f;
    CDrunkennessDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.DrunkennessThresholdMult != a.DrunkennessThresholdMult) ok = 0;
    if (before.DrunkennessThresholdMult != a.DrunkennessThresholdMult) ok = 0;
    if (!ok) { std::printf("004e0f1b_TEST FAIL\n"); return 1; }
    std::printf("004e0f1b_TEST PASS\n");
    return 0;
}
