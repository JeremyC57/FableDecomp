// Behaviour test for 0x00692F30 CCreatureActionBase::GetPrecedingAction(CCreatureActionBase*&) const, linked with the row's object: with a preceding action: the thing in the owner's primary slot is remembered (+0x2c) and a new sheathe action with a clone of this action and the next interruption group (+0x20, plus one) comes back; else null.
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
static void Decimal(float f) { char b[32]; sprintf(b, "%g ", f); Word(b); }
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
    unsigned char Raw[0xc0];                                            // type +0x10, component bits +0x20, component map +0x44, bit 0 of +0x91: dead
};
static void PutPointer(void* object, int at, void* item)                // a live intelligent pointer inside an object
{
    static CBaseIntelligentPointer plain; plain.Item = (CBaseObject*)item; memcpy((char*)object + at, &plain, 8);
}
static void* ItemAt(const void* object, int at) { return AT(void*, object, at + 4); }
struct SComponent { long Type; void* Component; };
static void Give(CThing& thing, long type, SComponent* map, int count)  // the thing has the component
{
    thing.Raw[0x20 + type / 8] |= 1 << (type & 7);
    Put(&thing, 0x44, map); Put(&thing, 0x48, map + count);
}
static void* g_table[1][64];                                            // class tables; only the slots the function may call are filled in
template <class F> static void Slot(int table, int slot, F function) { memcpy(&g_table[table][slot], &function, sizeof(void*)); }

class CThingCreatureBase : public CThing { };
static CThingCreatureBase g_owner; static CThing g_held, g_old;
static unsigned char g_action[0x60], g_carrying[4], g_clone[4]; static unsigned char g_new[0x100];
class CCreatureActionBase { public: bool HasPrecedingAction() const; void GetPrecedingAction(CCreatureActionBase*& action) const; };
static bool g_has, g_room;
bool CCreatureActionBase::HasPrecedingAction() const { Word((void*)this == g_action ? "asked; " : "asked? "); return g_has; }        // 0x00692EC0
struct SAction { CCreatureActionBase* Clone() const { Word((void*)this == g_action ? "cloned; " : "cloned? "); return (CCreatureActionBase*)g_clone; } };
class CTCCarrying { public: CThing* GetThingInPrimarySlot() const; };
CThing* CTCCarrying::GetThingInPrimarySlot() const { Word((void*)this == g_carrying ? "slot; " : "slot? "); return &g_held; }          // 0x006A1440
class CCreatureAction_SheatheItemToInventory { public: CCreatureAction_SheatheItemToInventory(CThingCreatureBase& creature, CCreatureActionBase* next, long group); };
CCreatureAction_SheatheItemToInventory::CCreatureAction_SheatheItemToInventory(CThingCreatureBase& creature, CCreatureActionBase* next, long group)   // 0x0069FFD0
{
    Word((void*)this == g_new && &creature == &g_owner && (void*)next == g_clone ? "sheathe " : "sheathe? "); Number(group); Word("; ");
}
void* __cdecl operator new(size_t size) { Word(size == 0xb0 ? "new; " : "new? "); return g_room ? g_new : 0; }                           // 0x00BFEA1A
static CCreatureActionBase* Run(bool has, bool room)
{
    static SComponent map[3] = { { 0x20, 0 }, { 0x46, g_carrying }, { 0x47, 0 } };
    Slot(0, 11, &SAction::Clone); memset(&g_owner, 0, sizeof g_owner); Give(g_owner, 0x46, map, 3);
    memset(g_action, 0x5a, sizeof g_action); Put(g_action, 0, (void*)g_table[0]); PutPointer(g_action, 8, &g_owner); Put(g_action, 0x20, 99L); PutPointer(g_action, 0x2c, &g_old);
    g_has = has; g_room = room; g_words[0] = 0; g_log[0] = 0; g_live = 0;
    CCreatureActionBase* result = (CCreatureActionBase*)g_old.Raw;
    ((const CCreatureActionBase*)g_action)->GetPrecedingAction(result);
    return result;
}

int main()
{
    CHECK((void*)Run(true, true) == g_new);
    CHECK(strcmp(g_words, "asked; slot; new; cloned; sheathe 100; ") == 0 && g_live == 0);
    CHECK(ItemAt(g_action, 0x2c) == &g_held && ItemAt(g_action, 8) == &g_owner && AT(long, g_action, 0x20) == 99);
    CHECK(Run(false, true) == 0 && strcmp(g_words, "asked; ") == 0 && ItemAt(g_action, 0x2c) == &g_old);      // nothing has to go first
    CHECK(Run(true, false) == 0 && strcmp(g_words, "asked; slot; new; ") == 0 && ItemAt(g_action, 0x2c) == &g_held && g_live == 0);   // no memory
    puts("00692f30_TEST PASS");
    return 0;
}
