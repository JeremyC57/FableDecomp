// Behaviour test for 0x009AD2E0 CDefinitionManager::GetPDefClassInfo(const CCharString&) const (naming kit n05): links the row object.
// The callees the row calls are defined here and mapped by /alternatename onto the row's symbols: CCRC::Calc (a stand-in hash, __fastcall
// as retail), the const CVectorMap<unsigned long, CDefClassInfo>::LowerBound (a linear lower bound over the 24-byte pairs; __thiscall
// reached through an extern "C" __fastcall stand-in: ecx = this, edx unused, the key reference popped by the callee) and CCharString::NullChar.
// The manager is a 0xD0-byte block with the class-info map's first / last at +0x78 / +0x7C (retail offsets, CDefinitionManager.h asserts).
// Checks: a present name returns the address of its pair's value (+4), an absent name and the empty string return 0.
#include <stdio.h>
#include <string.h>

struct Pair { unsigned long key; unsigned char value[20]; };   // pair<unsigned long, CDefClassInfo>, 24 bytes
static unsigned long Hash(const char* s, unsigned long n) { unsigned long h = 0; for (unsigned long i = 0; i < n; ++i) h = h * 31 + (unsigned char)s[i]; return h; }

extern "C" unsigned long __fastcall n05_calc(unsigned long seed, const void* data, unsigned long length) { return Hash((const char*)data, length) + seed; }
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=@n05_calc@12")
extern "C" const Pair* __fastcall n05_lowerbound(const void* self, int edx_unused, const unsigned long* key)
{
    const Pair* first = *(const Pair* const*)self;
    const Pair* last = *((const Pair* const*)self + 1);
    while (first != last && first->key < *key) ++first;
    return first;
}
#pragma comment(linker, "/alternatename:?LowerBound@?$CVectorMap@KVCDefClassInfo@CDefinitionManager@@V?$CKeyPairCompareLess@KVCDefClassInfo@CDefinitionManager@@@@@@QBEPBU?$pair@KVCDefClassInfo@CDefinitionManager@@@std@@ABK@Z=@n05_lowerbound@12")
extern "C" const char n05_nullchar = 0;
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_n05_nullchar")

struct StringData { const char* chars; unsigned long length; };   // CCharString's data block: chars +0, length +4
extern "C" const void* __fastcall n05_get(const void* self, int edx_unused, const void* name);   // the row's GetPDefClassInfo
#pragma comment(linker, "/alternatename:@n05_get@12=?GetPDefClassInfo@CDefinitionManager@@IBEPBVCDefClassInfo@1@ABVCCharString@@@Z")

int main(void)
{
    const char* names[3] = { "CREATURE", "OBJECT", "WEAPON" };
    Pair p[3];
    for (int i = 0; i < 3; ++i) { memset(&p[i], 0, sizeof p[i]); p[i].key = Hash(names[i], (unsigned long)strlen(names[i])); p[i].value[0] = (unsigned char)(i + 1); }
    for (int i = 0; i < 3; ++i) for (int j = i + 1; j < 3; ++j) if (p[j].key < p[i].key) { Pair t = p[i]; p[i] = p[j]; p[j] = t; }
    unsigned char manager[0xD0]; memset(manager, 0, sizeof manager);
    *(Pair**)(manager + 0x78) = p; *(Pair**)(manager + 0x7C) = p + 3;
    StringData d1 = { "OBJECT", 6 }, d2 = { "NOTACLASS", 9 };
    const StringData* s1 = &d1; const StringData* s2 = &d2; const StringData* s0 = 0;   // a CCharString is its data pointer
    const unsigned char* r = (const unsigned char*)n05_get(manager, 0, &s1);
    int ok = r != 0 && r[0] == 2 && ((const Pair*)(r - 4))->key == Hash("OBJECT", 6)
          && n05_get(manager, 0, &s2) == 0 && n05_get(manager, 0, &s0) == 0;
    if (!ok) { printf("009ad2e0_TEST FAIL\n"); return 1; }
    printf("009ad2e0_TEST PASS\n");
    return 0;
}
