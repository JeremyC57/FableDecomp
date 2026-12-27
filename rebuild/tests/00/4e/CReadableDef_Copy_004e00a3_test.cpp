// behaviour test for 0x004E00A3: CReadableDef::Copy assigns the base part once, then the one member, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
#include <cstdio>
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x25];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x25; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CReadableDef : public CDefClassBase { public:
    bool UseInfoDisplay;
    void Copy(const CDefClassBase* other);
};
void CReadableDef::Copy(const CDefClassBase* other)
{
    const CReadableDef& source = *(const CReadableDef*)other;
    CDefClassBase::operator=(source);
    UseInfoDisplay = source.UseInfoDisplay;
}

int main()
{
    CReadableDef a, b;
    int i;
    for (i = 0; i < 0x25; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.UseInfoDisplay = true;
    b.UseInfoDisplay = false;
    CReadableDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x25; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.UseInfoDisplay != a.UseInfoDisplay) ok = 0;
    if (before.UseInfoDisplay != a.UseInfoDisplay) ok = 0;
    if (!ok) { std::printf("004e00a3_TEST FAIL\n"); return 1; }
    std::printf("004e00a3_TEST PASS\n");
    return 0;
}
