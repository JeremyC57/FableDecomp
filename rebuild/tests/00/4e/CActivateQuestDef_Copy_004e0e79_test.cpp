// behaviour test for 0x004E0E79: CActivateQuestDef::Copy assigns the base part once, then each of the 2 members, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
class CDefString { public: long TablePos; };
static int g_baseCopies = 0;
class CDefClassBase { public:
    unsigned char bytes[0x28];
    CDefClassBase& operator=(const CDefClassBase& other) { ++g_baseCopies; for (int i = 0; i < 0x28; ++i) bytes[i] = other.bytes[i]; return *this; }
};
class CActivateQuestDef : public CDefClassBase { public:
    CDefString ScriptName;
    bool LoadResources;
    void Copy(const CDefClassBase* other);
};
void CActivateQuestDef::Copy(const CDefClassBase* other)
{
    const CActivateQuestDef& source = *(const CActivateQuestDef*)other;
    CDefClassBase::operator=(source);
    ScriptName = source.ScriptName;
    LoadResources = source.LoadResources;
}

int main()
{
    CActivateQuestDef a, b;
    int i;
    for (i = 0; i < 0x28; ++i) { a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }
    a.ScriptName.TablePos = 77; a.LoadResources = true;
    b.ScriptName.TablePos = 0; b.LoadResources = false;
    CActivateQuestDef before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x28; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if (b.ScriptName.TablePos != a.ScriptName.TablePos || b.LoadResources != a.LoadResources) ok = 0;
    if (before.ScriptName.TablePos != a.ScriptName.TablePos || before.LoadResources != a.LoadResources) ok = 0;
    if (!ok) { std::printf("004e0e79_TEST FAIL\n"); return 1; }
    std::printf("COPY_OK\n");
    return 0;
}
