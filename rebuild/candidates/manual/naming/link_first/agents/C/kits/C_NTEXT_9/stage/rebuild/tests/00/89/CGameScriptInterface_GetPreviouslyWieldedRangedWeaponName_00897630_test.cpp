// Links the row object: CGameScriptInterface::GetPreviouslyWieldedRangedWeaponName: the name of the weapon of the living hero, always true.
#include <stdio.h>
#include <string.h>
struct Component { unsigned long words[8]; };
struct Entry { long kind; void* component; };
struct Thing {                                            // flags of the components at +0x20, their sorted map at +0x44
    unsigned long words[128]; Entry entries[4];
    void Init(long kind, void* component, void* other)
    {
        memset(this, 0, sizeof *this);
        entries[0].kind = kind - 1; entries[0].component = other; entries[1].kind = kind; entries[1].component = component; entries[2].kind = kind + 1; entries[2].component = other;
        words[17] = (unsigned long)entries; words[18] = (unsigned long)(entries + 3); words[19] = (unsigned long)(entries + 4);
        words[8 + (kind >> 5)] |= 1UL << (kind & 31); ((unsigned char*)words)[0x91] = 0xFE;           // alive: bit 0 is clear
    }
    void Drop(long kind) { words[8 + (kind >> 5)] = ~(1UL << (kind & 31)); }    // every component of the word but this one
    void Past(void* component) { entries[1].kind += 2; entries[2].kind += 2; entries[3].kind = 0; entries[3].component = component; }     // no entry of the kind: the end of the map is read
    void Kill() { ((unsigned char*)words)[0x91] |= 1; }
};

class CCharString { public: CCharString(int v) : value(v) {} ~CCharString(); const CCharString& operator=(const CCharString& other); bool operator!=(const char* text) const; int value; };
class CDefString { public: CDefString(const CDefString& other) : TablePos(other.TablePos) {} CDefString(long pos) : TablePos(pos) {} long TablePos; };
class CDefinitionManager { public: CDefString GetDefNameFromGlobalIndex(long index) const; };
class CDefStringTable { public: CCharString GetString(long pos) const; }; extern CDefStringTable GDefStringTable; CDefStringTable GDefStringTable;
class CThingPlayerCreature; class CPlayer { public: CThingPlayerCreature* GetPControlledCreature() const; };
class CPlayerManager { public: CPlayer& GetMainPlayer(); };
class CGameScriptInterface { public: virtual bool GetPreviouslyWieldedRangedWeaponName(CCharString& result) const; };
static int g_wrong, g_names, g_ended, g_set, g_tested, g_last; static Thing* g_hero;
CCharString::~CCharString() { ++g_ended; g_last = value; }
const CCharString& CCharString::operator=(const CCharString& other) { ++g_set; value = other.value; return *this; }
bool CCharString::operator!=(const char* text) const { ++g_tested; if (text[0] || g_last != value) ++g_wrong; return value != 0; }
CDefString CDefinitionManager::GetDefNameFromGlobalIndex(long index) const { if (this != (void*)0x02340000) ++g_wrong; return CDefString(index + 1000); }
CCharString CDefStringTable::GetString(long pos) const { ++g_names; if (this != &GDefStringTable) ++g_wrong; return CCharString(pos + 1); }
CThingPlayerCreature* CPlayer::GetPControlledCreature() const { if (this != (void*)0x03450000) ++g_wrong; return (CThingPlayerCreature*)g_hero; }
CPlayer& CPlayerManager::GetMainPlayer() { if (this != (void*)0x01230000) ++g_wrong; return *(CPlayer*)0x03450000; }
static bool Run(const void* game, int* value) { CCharString result(-5); bool ok = ((const CGameScriptInterface*)game)->CGameScriptInterface::GetPreviouslyWieldedRangedWeaponName(result); *value = result.value; return ok; }
#define CHECK(x) if (!(x)) { printf("00897630_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static Thing hero; static unsigned long weapons[96], other[96]; unsigned long game[8]; int value;
    hero.Init(0x13, weapons, other); g_hero = &hero; game[4] = 0x02340000; game[5] = 0x01230000; other[0x16c / 4] = 9; weapons[0x168 / 4] = 77; weapons[0x16c / 4] = 42;
    CHECK(Run(game, &value) && value == 1043 && g_names == 1 && g_set == 1 && g_tested == 1 && g_ended == 2)
    weapons[0x16c / 4] = 0; CHECK(Run(game, &value) && value == -5)
    weapons[0x16c / 4] = 0xFFFFFFFF; CHECK(Run(game, &value) && value == -5)
    weapons[0x16c / 4] = 1; CHECK(Run(game, &value) && value == 1002)
    hero.entries[1].kind = 0x14; hero.entries[3].kind = 0; hero.entries[3].component = other; CHECK(Run(game, &value) && value == 1010)       // no entry of the kind: the end of the map
    hero.words[8] = ~0x80000UL; CHECK(Run(game, &value) && value == -5); hero.words[8] = 0x80000;
    hero.Kill(); CHECK(Run(game, &value) && value == -5)
    g_hero = 0; CHECK(Run(game, &value) && value == -5 && g_names == 3 && g_wrong == 0)
    printf("00897630_TEST PASS\n");
    return 0;
}
