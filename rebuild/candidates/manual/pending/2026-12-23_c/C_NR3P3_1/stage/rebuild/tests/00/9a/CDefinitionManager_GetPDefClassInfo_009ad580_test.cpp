// Behaviour test for 0x009AD580 CDefinitionManager::GetPDefClassInfo(const CCharString& name), linked with the row's object (the test only declares the
// function): the CRC of the name's characters, begun with 0, is looked up in the sorted array of {key, 20-byte class info} at +0x78; the address of the class
// info comes back, or null when the key is not there. A name without data gives CCharString::NullChar and length 0 to the CRC.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
class CCharStringData { public: char* PData; unsigned long StringLength; };
class CCharString { public:
    CCharStringData* PStringData;
    static const char* Empty() { return &NullChar; }
protected:
    static const char NullChar;                                 // the row reads this byte's address, 0x0129AAF4 in retail
};
const char CCharString::NullChar = 0;
class CCRC { public: static unsigned long __fastcall Calc(unsigned long seed, const void* data, unsigned long count); };
static unsigned long g_key = 0; static unsigned long g_seed = 9; static const void* g_data = 0; static unsigned long g_count = 9; static int g_calls = 0;
unsigned long __fastcall CCRC::Calc(unsigned long seed, const void* data, unsigned long count) { ++g_calls; g_seed = seed; g_data = data; g_count = count; return g_key; }   // 0x004014A0
struct SPair { unsigned long Key; unsigned char Info[20]; };
class CDefinitionManager { public:
    class CDefClassInfo { public: long Data[5]; };
    unsigned char Pad[0x78]; SPair* First; SPair* Last; SPair* EndOfStorage; unsigned char Rest[0x40];
    static CDefClassInfo* Ask(CDefinitionManager& m, const CCharString& name) { return m.GetPDefClassInfo(name); }
protected:
    CDefClassInfo* GetPDefClassInfo(const CCharString& name);
};
int main()
{
    static SPair pairs[7]; static const unsigned long keys[7] = { 0, 10, 20, 35, 1000, 0x7fffffff, 0xF0000000ul };
    static const unsigned long absent[6] = { 1, 19, 36, 999, 0x80000000ul, 0xFFFFFFFFul };
    static CDefinitionManager m; char text[] = "CThingDef"; CCharStringData data = { text, 9 }; CCharString name, null; int i, n;
    memset(&m, 0x11, sizeof(m)); name.PStringData = &data; null.PStringData = 0;
    for (i = 0; i < 7; ++i) { pairs[i].Key = keys[i]; memset(pairs[i].Info, i, 20); }
    for (n = 1; n <= 7; ++n) {
        m.First = pairs; m.Last = pairs + n;
        for (i = 0; i < 7; ++i) { g_key = keys[i]; CHECK((void*)CDefinitionManager::Ask(m, name) == (i < n ? pairs[i].Info : 0)); }
        for (i = 0; i < 6; ++i) { g_key = absent[i]; CHECK(CDefinitionManager::Ask(m, name) == 0); }
        CHECK(g_seed == 0 && g_data == text && g_count == 9);
    }
    CHECK(g_calls == 7 * 13);
    g_key = 0; CHECK((void*)CDefinitionManager::Ask(m, null) == pairs[0].Info && g_seed == 0 && g_data == CCharString::Empty() && g_count == 0);
    data.StringLength = 0; CHECK((void*)CDefinitionManager::Ask(m, name) == pairs[0].Info && g_data == text && g_count == 0);
    m.First = pairs + 1; g_key = 0; CHECK(CDefinitionManager::Ask(m, null) == 0);                    // the empty name's key is not there
    m.Last = m.First; g_key = 10; CHECK(CDefinitionManager::Ask(m, name) == 0);                      // an empty map
    printf("009ad580_TEST PASS\n");
    return 0;
}
