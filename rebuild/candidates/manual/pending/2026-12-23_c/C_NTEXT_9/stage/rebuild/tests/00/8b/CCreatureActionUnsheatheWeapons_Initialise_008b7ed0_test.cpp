// Links the row object: CCreatureAction_UnsheatheWeapons::Initialise picks the animation, tells the combat component (kind 0x30) the weapon type and starts the base action.
#include <stdio.h>
#include <string.h>
class CBaseObject;
class CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; void* table; CBaseObject* Item; };
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }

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

#include <stdlib.h>
static int g_strings, g_wrong; static const void* g_live[40];                 // the objects that live, by their address
static void Born(const void* p) { ++g_strings; for (int i = 0; i < 40; ++i) if (!g_live[i]) { g_live[i] = p; return; } ++g_wrong; }
static bool Dies(const void* p) { --g_strings; for (int i = 0; i < 40; ++i) if (g_live[i] == p) { g_live[i] = 0; return true; } ++g_wrong; return false; }
class CCharString { public: CCharString(); CCharString(const char* text, long length); CCharString(const CCharString& other); ~CCharString();
    const CCharString& operator+=(const char* text); const CCharString& operator+=(const CCharString& other); char* Text; };
static char* Copy(const char* a, const char* b) { char* r = (char*)malloc(strlen(a) + strlen(b) + 1); strcpy(r, a); strcat(r, b); return r; }
CCharString::CCharString() : Text(Copy("", "")) { Born(this); }
CCharString::CCharString(const char* text, long length) : Text(Copy(text, length == -1 ? "" : "!")) { Born(this); }
CCharString::CCharString(const CCharString& other) : Text(Copy(other.Text, "")) { Born(this); }
CCharString::~CCharString() { if (Dies(this)) free(Text); Text = 0; }

class CThingCreatureBase; enum EUnsheatheWeaponType { UNSHEATHE_NONE };
class CCombatActionBase { public: virtual void Initialise(); void SetCombatAnimation(const CCharString& name); };
class CCreatureAction_UnsheatheWeapons : public CCombatActionBase { public: virtual void Initialise();
    static bool __fastcall ShouldPlayUnsheatheWeaponAction(const CThingCreatureBase& creature, EUnsheatheWeaponType type, bool& can_unsheathe, bool& sheathe); };
static unsigned long g_action[80]; static Thing g_creature; static bool g_sheathe; static int g_asked, g_started, g_bad; static char g_name[40];
bool __fastcall CCreatureAction_UnsheatheWeapons::ShouldPlayUnsheatheWeaponAction(const CThingCreatureBase& creature, EUnsheatheWeaponType type, bool& can_unsheathe, bool& sheathe)
{
    if ((void*)&creature != &g_creature || type != g_action[0x114 / 4] || sheathe) ++g_bad;
    ++g_asked; can_unsheathe = !g_sheathe; if (g_sheathe) sheathe = true; return true;
}
void CCombatActionBase::Initialise() { if ((void*)this != g_action || !g_name[0]) ++g_bad; ++g_started; }
void CCombatActionBase::SetCombatAnimation(const CCharString& name) { if ((void*)this != g_action || g_started) ++g_bad; strcpy(g_name, name.Text); }
#define CHECK(x) if (!(x)) { printf("008b7ed0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    Component* combat = (Component*)calloc(1, 0x80); Component* other = (Component*)calloc(1, 0x80); unsigned long& type = ((unsigned long*)combat)[0x6c / 4];
    g_creature.Init(0x30, combat, other); g_action[3] = (unsigned long)&g_creature; g_action[0x114 / 4] = 3;
    CCreatureAction_UnsheatheWeapons* self = (CCreatureAction_UnsheatheWeapons*)g_action;
#define START (g_started = 0, g_name[0] = 0, self->CCreatureAction_UnsheatheWeapons::Initialise())
    START; CHECK(strcmp(g_name, "STANDARD_UNSHEATHE") == 0 && type == 3 && g_started == 1 && g_asked == 1)
    g_sheathe = true; g_action[0x114 / 4] = 2; START; CHECK(strcmp(g_name, "STANDARD_SHEATHE") == 0 && type == 2 && g_started == 1 && g_asked == 2)
    g_creature.Past(other); g_action[0x114 / 4] = 1; START; CHECK(type == 2 && ((unsigned long*)other)[0x6c / 4] == 1)      // no entry of the kind: the end of the map is read
    g_creature.Drop(0x30); g_action[0x114 / 4] = 4; START; CHECK(type == 2 && ((unsigned long*)other)[0x6c / 4] == 1 && g_started == 1 && g_asked == 4)
    CHECK(g_strings == 0 && g_wrong == 0 && g_bad == 0)
    printf("008b7ed0_TEST PASS\n");
    return 0;
}
