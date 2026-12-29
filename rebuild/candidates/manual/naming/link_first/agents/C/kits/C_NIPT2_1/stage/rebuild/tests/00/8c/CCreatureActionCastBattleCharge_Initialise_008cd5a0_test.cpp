// Behaviour test for 0x008CD5A0 CCreatureAction_CastBattleCharge::Initialise(), linked with the row's object: names the cast animation, base Initialise, then the owner gets a CTCBattleCharge aimed at the target; with the override it gets the distance and the owner is turned along the stored direction; an AI caster gives its level, a living item is handed over.
#include <stdio.h>
#include <string.h>

static char g_log[64];                                                  // the calls in their order: C constructor, S SetPItem, G GetPItem, D destructor
static int g_live = 0;
static void Log(char what) { size_t n = strlen(g_log); if (n < 60) { g_log[n] = what; g_log[n + 1] = 0; } }
class CBaseObject { public: int Id; };
#pragma pack(push, 1)
class CBaseIntelligentPointer {
public:
    CBaseIntelligentPointer();                                          // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                                 // 0x00A01C10
    CBaseObject* GetPItem() const;                                      // 0x00A01B50
    void SetPItem(CBaseObject* item);                                   // 0x00A01B90
    CBaseObject* Item;                                                  // +0x04 (the engine keeps a link record here, the test the item itself)
};
#pragma pack(pop)
CBaseIntelligentPointer::CBaseIntelligentPointer() : Item(0) { Log('C'); ++g_live; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log('D'); --g_live; Item = (CBaseObject*)0xdddddddd; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { Log('G'); return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Log('S'); Item = item; }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (log %s)\n", __LINE__, #c, g_log); return 1; } } while (0)

static char g_words[512];                                               // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 500) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
class CTCBase; class CTCParamsBase;
class CCharString {
public:
    CCharString(const char* text, long length);                         // 0x0099EBF0
    ~CCharString();                                                     // 0x0099EAE0
    const char* Text;
};
static int g_strings = 0;                                               // live strings
CCharString::CCharString(const char* text, long length) : Text(text) { if (length != -1) Word("length?"); ++g_strings; }
CCharString::~CCharString() { --g_strings; }
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
class CThing {
public:
    CTCBase* AddTC(const CCharString& name, bool activate, const CTCParamsBase* params);   // 0x004C9D60
    unsigned char Raw[0xc0];                                            // type +0x10 (1: creature with AI), component bits +0x20, component map +0x44, bit 0 of +0x91: dead
};
struct SComponent { long Type; void* Component; };
static void PutPointer(void* object, int at, void* item)                // a live intelligent pointer inside an object
{
    static CBaseIntelligentPointer plain; plain.Item = (CBaseObject*)item; memcpy((char*)object + at, &plain, 8);
}
static void* ItemAt(const void* object, int at) { return AT(void*, object, at + 4); }
static void Give(CThing& thing, long type, SComponent* map, int count)  // the thing has the component
{
    thing.Raw[0x20 + type / 8] |= 1 << (type & 7);
    Put(&thing, 0x44, map); Put(&thing, 0x48, map + count);
}

static CThing g_owner, g_item, g_old, g_target;
static unsigned char g_action[0x140];                                   // the action: owner +0x08, item +0x2c
static unsigned char g_tc[0x100], g_tcBefore[0x100];                    // the spell component
static bool OnlyChanged(int from, int to, int from2 = 0, int to2 = 0, int from3 = 0, int to3 = 0, int from4 = 0, int to4 = 0)
{
    for (int i = 0; i < 0x100; ++i)
        if (g_tc[i] != g_tcBefore[i] && !(i >= from && i < to) && !(i >= from2 && i < to2) && !(i >= from3 && i < to3) && !(i >= from4 && i < to4)) return false;
    return true;
}
CTCBase* CThing::AddTC(const CCharString& name, bool activate, const CTCParamsBase* params)
{
    Word(this == &g_owner && activate && params == 0 && g_strings == 1 ? "add " : "add? "); Word(name.Text); Word("; ");
    return (CTCBase*)g_tc;
}
static void Setup(bool ai, CThing* item, bool dead)
{
    memset(&g_owner, 0, sizeof g_owner); memset(&g_item, 0, sizeof g_item); memset(&g_target, 0, sizeof g_target);
    g_owner.Raw[0x10] = ai ? 1 : 2; g_item.Raw[0x91] = dead ? 1 : 0xfe;
    memset(g_action, 0x5a, sizeof g_action); PutPointer(g_action, 8, &g_owner); PutPointer(g_action, 0x2c, item); PutPointer(g_action, 0xa8, &g_target); Put(g_action, 0x114, 7L);
    memset(g_tc, 0x5a, sizeof g_tc); PutPointer(g_tc, 0x44, &g_old); memcpy(g_tcBefore, g_tc, sizeof g_tc);
    g_words[0] = 0; g_log[0] = 0; g_live = 0; g_strings = 0;
}
static void* g_table[256];                                              // a class table; the slots the function may call are filled in
template <class F> static void Slot(int slot, F function) { memcpy(&g_table[slot], &function, sizeof(void*)); }
class CCombatActionBase { public: virtual void Initialise(); void SetCombatAnimation(const CCharString& name); };
void CCombatActionBase::Initialise() { Word((void*)this == g_action ? "base; " : "base? "); }                  // 0x00857520
void CCombatActionBase::SetCombatAnimation(const CCharString& name) { Word((void*)this == g_action ? "animation " : "animation? "); Word(name.Text); Word("; "); }   // 0x008574D0
class CTCBattleCharge { public: void SetPTarget(CThing* target, bool isZTargetting); };
void CTCBattleCharge::SetPTarget(CThing* target, bool isZTargetting) { Word((void*)this == g_tc && target == &g_target ? "aim" : "aim?"); Word(isZTargetting ? " z; " : "; "); }   // 0x007A7150
static void* g_physics[4]; static float g_set[6];
struct SPhysics { void SetFacingAnglesFromRHSet(const float* set) { Word((void*)this == g_physics ? "turn; " : "turn? "); memcpy(g_set, set, sizeof g_set); } };   // up, forward

class CCreatureAction_CastBattleCharge { public: virtual void Initialise(); };
static void Run() { ((CCreatureAction_CastBattleCharge*)g_action)->CCreatureAction_CastBattleCharge::Initialise(); }

int main()
{
    Slot(74, &SPhysics::SetFacingAnglesFromRHSet); g_physics[0] = g_table;
    Setup(true, &g_item, false); Put(&g_owner, 0x60, (void*)g_physics);
    g_action[0x114] = 1; Put(g_action, 0x115, 0.5f); Put(g_action, 0x119, -1.0f); Put(g_action, 0x11d, 2.0f); Put(g_action, 0x124, 7.5f); Put(g_action, 0x128, 3L); g_action[0x12c] = 1;
    Run();
    CHECK(strcmp(g_words, "animation ST_BATTLE_CHARGE_CAST; base; add CTCBattleCharge; aim z; turn; ") == 0 && g_live == 0 && g_strings == 0);
    CHECK(g_set[0] == 0.0f && g_set[1] == 0.0f && g_set[2] == 1.0f && g_set[3] == 0.5f && g_set[4] == -1.0f && g_set[5] == 2.0f);
    CHECK(AT(float, g_tc, 0x3c) == 7.5f && AT(long, g_tc, 0x40) == 3 && ItemAt(g_tc, 0x44) == &g_item && OnlyChanged(0x3c, 0x44, 0x48, 0x4c));
    Setup(false, &g_item, true); g_action[0x114] = 0; g_action[0x12c] = 0; Run();   // no override, no AI, a dead item
    CHECK(strcmp(g_words, "animation ST_BATTLE_CHARGE_CAST; base; add CTCBattleCharge; aim; ") == 0 && g_live == 0);
    CHECK(ItemAt(g_tc, 0x44) == &g_old && OnlyChanged(0, 0));
    Setup(false, 0, false); g_action[0x114] = 0; Run();
    CHECK(ItemAt(g_tc, 0x44) == &g_old && OnlyChanged(0, 0) && g_live == 0);
    puts("008cd5a0_TEST PASS");
    return 0;
}
