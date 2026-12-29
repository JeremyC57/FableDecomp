// Behaviour test for 0x00870750 CThingComponentSet::Add(const CCharString& name, bool flag), linked with the row's object (the test only declares the
// function): the name is looked up among the registered components; when it is there, an entry of nine bytes {def string of the REGISTERED name, driver
// type, flag} goes to push_back of the entry vector, which is the set itself. An unknown name adds nothing.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
static char g_log[32]; static int g_n = 0; static void Log(char c) { if (g_n < 31) { g_log[g_n++] = c; g_log[g_n] = 0; } }
class CCharString { public: void* PStringData; };
class CTCBase { public:
    class CRegisteredTCInfo { public: void* AllocFunc; unsigned long DriverType; CCharString Name; };
    static const CRegisteredTCInfo* __fastcall GetPTCInfo(const CCharString& name);
};
class CDefString { public: void SetString(const CCharString& string); long TablePos; };
template <class T, long N> class CSmallVector { public: T* Start; signed char Size; void push_back(const T& value); };
class CThingComponentSet { public:
    class CEntry { public: unsigned char Data[9]; };
    CSmallVector<CEntry, 8> Entries;
    void Add(const CCharString& name, bool flag);
};
static const CTCBase::CRegisteredTCInfo* g_info = 0; static const CCharString* g_asked = 0; static const CCharString* g_string = 0; static void* g_vector = 0;
static CThingComponentSet::CEntry g_entry;
const CTCBase::CRegisteredTCInfo* __fastcall CTCBase::GetPTCInfo(const CCharString& name) { Log('G'); g_asked = &name; return g_info; }   // 0x00686F60
void CDefString::SetString(const CCharString& string) { Log('S'); g_string = &string; TablePos = (long)string.PStringData + 1; }           // 0x009D5060
template <> void CSmallVector<CThingComponentSet::CEntry, 8>::push_back(const CThingComponentSet::CEntry& value) { Log('P'); g_vector = this; g_entry = value; }   // 0x00870480
static bool EntryIs(long name, unsigned long type, unsigned char flag)
{
    unsigned char want[9]; memcpy(want, &name, 4); memcpy(want + 4, &type, 4); want[8] = flag;
    return memcmp(g_entry.Data, want, 9) == 0;
}
int main()
{
    CThingComponentSet set; memset(&set, 0x5A, sizeof(set));
    CCharString name; name.PStringData = (void*)0x1000;
    CTCBase::CRegisteredTCInfo info; info.AllocFunc = (void*)0x2222; info.DriverType = 0x81234567ul; info.Name.PStringData = (void*)0x3000;
    g_info = &info; set.Add(name, true);
    CHECK(strcmp(g_log, "GSP") == 0 && g_asked == &name && g_string == &info.Name && g_vector == &set && EntryIs(0x3001, 0x81234567ul, 1));
    g_n = 0; info.DriverType = 0; info.Name.PStringData = (void*)-2; set.Add(name, false);
    CHECK(strcmp(g_log, "GSP") == 0 && EntryIs(-1, 0, 0));
    g_n = 0; g_info = 0; g_vector = 0; set.Add(name, true);
    CHECK(strcmp(g_log, "G") == 0 && g_vector == 0);
    for (int i = 0; i < 5; ++i) CHECK(((unsigned char*)&set)[i] == 0x5A);
    CHECK(info.Name.PStringData == (void*)-2 && name.PStringData == (void*)0x1000);
    printf("00870750_TEST PASS\n");
    return 0;
}
