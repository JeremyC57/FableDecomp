// Behaviour test for 0x009AD350 CDefinitionManager::GetPDefClassInfo(unsigned long) (advisor kit r23): links the row object (the 0x009AD580 unit, kit o04), which also
// defines the CVectorMap<unsigned long, CDefClassInfo> Find / LowerBound copies it calls (retail 0x009B2230). The manager is a 0xD0-byte
// block with the class-info map's first / last at +0x78 / +0x7C (retail offsets, CDefinitionManager.h asserts); the pairs are 24 bytes
// (a 4-byte key and the 20-byte CDefClassInfo). Checks: each present CRC returns the address of its pair's value (+4), absent CRCs
// (below, between and above the keys) and an empty map return 0.
#include <stdio.h>
#include <string.h>
struct Pair { unsigned long key; unsigned char value[20]; };
extern "C" void* __fastcall r23_get(void* self, int edx_unused, unsigned long crc);   // the row's GetPDefClassInfo (__thiscall, ret 4)
#pragma comment(linker, "/alternatename:@r23_get@12=?GetPDefClassInfo@CDefinitionManager@@IAEPAVCDefClassInfo@1@K@Z")
// Plan 3 kit o04: the row is now an Option S thin row of 0x009AD580, so the linked object is that unit. Its only undefined symbol is
// CCRC::Calc (0x004014A0), called by GetPDefClassInfo(const CCharString&); this fixture stands in for it and is never reached here.
extern "C" unsigned long __fastcall fixture_crc_calc(unsigned long seed, const void* data, unsigned long count) { (void)data; (void)count; return seed; }
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=@fixture_crc_calc@12")
extern "C" const char fixture_null_char = 0;                          // CCharString::NullChar 0x0129AAF4: the unit names it, this function does not read it
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_fixture_null_char")
int main(void)
{
    static const unsigned long keys[5] = { 10, 20, 35, 1000, 0xF0000000ul };
    Pair p[5];
    for (int i = 0; i < 5; ++i) { memset(&p[i], 0, sizeof p[i]); p[i].key = keys[i]; p[i].value[0] = (unsigned char)(i + 1); }
    unsigned char manager[0xD0]; memset(manager, 0, sizeof manager);
    *(Pair**)(manager + 0x78) = p; *(Pair**)(manager + 0x7C) = p + 5; *(Pair**)(manager + 0x80) = p + 5;
    int ok = sizeof(Pair) == 24;
    for (int i = 0; i < 5; ++i) {
        unsigned char* r = (unsigned char*)r23_get(manager, 0, keys[i]);
        ok = ok && r == p[i].value && r[0] == i + 1;
    }
    static const unsigned long absent[5] = { 0, 15, 36, 999, 0xFFFFFFFFul };
    for (int i = 0; i < 5; ++i) ok = ok && r23_get(manager, 0, absent[i]) == 0;
    *(Pair**)(manager + 0x7C) = p;                       // empty map
    ok = ok && r23_get(manager, 0, 20) == 0;
    puts(ok ? "009ad350_TEST PASS" : "009ad350_TEST FAIL");
    return ok ? 0 : 1;
}
