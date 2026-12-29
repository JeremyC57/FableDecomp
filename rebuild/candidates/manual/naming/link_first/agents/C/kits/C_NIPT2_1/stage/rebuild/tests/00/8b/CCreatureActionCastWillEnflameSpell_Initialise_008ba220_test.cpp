// Behaviour test for 0x008BA220 CCreatureAction_CastWillEnflameSpell::Initialise(), linked with the row's object: base Initialise, then the owner's CTCWillEnflame (looked up as type 0x95, else added) is switched on, aimed at the target and gets the level of an AI caster and the living item.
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
    memset(g_tc, 0x5a, sizeof g_tc); PutPointer(g_tc, 0x18, &g_old); memcpy(g_tcBefore, g_tc, sizeof g_tc);
    g_words[0] = 0; g_log[0] = 0; g_live = 0; g_strings = 0;
}
class CCombatActionBase { public: virtual void Initialise(); };
void CCombatActionBase::Initialise() { Word((void*)this == g_action ? "base; " : "base? "); }                  // 0x00857520
class CTCWillEnflame { public: void SetPTarget(CThing* target, bool isZTargetting); };
void CTCWillEnflame::SetPTarget(CThing* target, bool isZTargetting) { Word((void*)this == g_tc && target == &g_target ? "aim" : "aim?"); Word(isZTargetting ? " z; " : "; "); }   // 0x007A4350

class CCreatureAction_CastWillEnflameSpell { public: virtual void Initialise(); };
static void Run() { ((CCreatureAction_CastWillEnflameSpell*)g_action)->CCreatureAction_CastWillEnflameSpell::Initialise(); }

int main()
{
    Setup(true, &g_item, false); g_action[0x118] = 1; Run();            // no component yet: it is added
    CHECK(strcmp(g_words, "base; add CTCWillEnflame; aim z; ") == 0 && g_live == 0 && g_strings == 0);
    CHECK(g_tc[0xc] == 1 && AT(long, g_tc, 0x14) == 7 && ItemAt(g_tc, 0x18) == &g_item && OnlyChanged(0xc, 0xd, 0x14, 0x18, 0x1c, 0x20));
    static SComponent map[3] = { { 0x20, 0 }, { 0x95, g_tc }, { 0x96, 0 } };
    Setup(false, &g_item, true); g_action[0x118] = 0; Give(g_owner, 0x95, map, 3); Run();   // it is there: only looked up; no AI, a dead item
    CHECK(strcmp(g_words, "base; aim; ") == 0 && g_live == 0);
    CHECK(g_tc[0xc] == 1 && ItemAt(g_tc, 0x18) == &g_old && OnlyChanged(0xc, 0xd));
    Setup(false, 0, false); g_action[0x118] = 0; Run();
    CHECK(ItemAt(g_tc, 0x18) == &g_old && OnlyChanged(0xc, 0xd) && g_live == 0);
    puts("008ba220_TEST PASS");
    return 0;
}
