// Behaviour test for 0x008BA3C0 CCreatureAction_CastWillEnflameSpell::FinishAction(), linked with the row's object: base FinishAction; with a living item of the action the owner's primary slot is freed (a weapon is dropped, another thing removed and, when nobody carries it any more, returned to the inventory), the item goes into its carry slot and weapons, combat, mode and player are told; at the end the enflame move is cancelled when its spell was not released.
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
class CCharString {
public:
    CCharString(const char* text, long length);                         // 0x0099EBF0
    ~CCharString();                                                     // 0x0099EAE0
    struct SData { const char* Text; long Length; }* Data;              // what the text and length readers look at
protected:
    static const char NullChar;                                         // the text of a string without data
};
const char CCharString::NullChar = 0;
static int g_strings = 0;                                               // live strings
static CCharString::SData g_data[64]; static int g_dataCount = 0;
CCharString::CCharString(const char* text, long length)
{
    if (length != -1) Word("length?");
    Data = &g_data[g_dataCount++ % 64]; Data->Text = text; Data->Length = (long)strlen(text); ++g_strings;
}
CCharString::~CCharString() { --g_strings; Data = 0; }
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
class CThing {
public:
    class CPlayer& GetPlayer();                                          // 0x004C7A30
    unsigned char Raw[0xc0];                                            // type +0x10, component bits +0x20, component map +0x44, definition +0x70, bit 0 of +0x91: dead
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
static void* g_table[2][64];                                            // class tables; only the slots the function may call are filled in
template <class F> static void Slot(int table, int slot, F function) { memcpy(&g_table[table][slot], &function, sizeof(void*)); }

static CThing g_owner, g_item, g_held; static unsigned char g_action[0x140];
// the item's definition gives the index of its carryable definition, the manager the definition
class CDefClassBase;
template <class T> class CDefPointer { public: CDefPointer(T* object, int) : Object(object) { } CDefPointer(const CDefPointer& other); T* Object; };   // the copy constructor makes it a class that is returned in memory
static void* g_baseDef[8]; static void* g_carryDef[0x34 / 4]; static bool g_hasEffects; static long g_index = 77;
#define REFERENCES (*(long*)&g_carryDef[1])
class CDefinitionManager { protected: CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long index); };
static CDefinitionManager g_manager;
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index)     // 0x009ADA10
{
    if (this != &g_manager || index != 77) Word("definition? ");
    ++REFERENCES;
    return CDefPointer<CDefClassBase>((CDefClassBase*)g_carryDef, 0);
}
struct SBaseDef { const long* FindSubDef(const CCharString& name) { if ((void*)this != g_baseDef || strcmp(name.Data->Text, "CCarryableDef") != 0) Word("sub definition? "); return g_hasEffects ? &g_index : 0; } };
struct SCarryDef { void Destroy() { Word((void*)this == g_carryDef ? "definition gone; " : "gone? "); } };
class CPlayer { public: bool IsMainPlayer() const; void SetAggressiveMode(bool on); };
static CPlayer g_player; static bool g_main;
CPlayer& CThing::GetPlayer() { if (this != &g_owner) Word("player? "); return g_player; }
bool CPlayer::IsMainPlayer() const { return this == &g_player && g_main; }                                            // 0x00487520
void CPlayer::SetAggressiveMode(bool on) { Word(this == &g_player && on ? "aggressive; " : "aggressive? "); }         // 0x00487EB0
static const char* Name(const CThing* t) { return t == &g_item ? "item" : t == &g_held ? "held" : t == &g_owner ? "owner" : "nothing"; }
static unsigned char g_carrying[4]; static CThing* g_slot; static bool g_carried, g_stuck;                           // what is in the primary slot; the item is carried; the held thing stays
class CTCCarrying {
public:
    bool IsPrimarySlotFree() const;                                     // 0x006A1270
    CThing* GetThingInPrimarySlot() const;                              // 0x006A1440
    void RemoveThing(CThing& thing);                                    // 0x006A19B0
    bool IsCarryingThing(const CThing& thing) const;                    // 0x006A1060
    CThing* RemoveThingFromPrimarySlot(bool a);                         // 0x006A1E00
    void PutThingInCarrySlot(CThing& thing, long slot, bool a);         // 0x006A1F80
};
bool CTCCarrying::IsPrimarySlotFree() const { if ((void*)this != g_carrying) Word("carrying? "); return g_slot == 0; }
CThing* CTCCarrying::GetThingInPrimarySlot() const { if ((void*)this != g_carrying) Word("carrying? "); return g_slot; }
void CTCCarrying::RemoveThing(CThing& thing) { Word("remove "); Word(Name(&thing)); Word("; "); if (&thing == &g_item) g_carried = false; else if (!g_stuck) g_slot = 0; }
bool CTCCarrying::IsCarryingThing(const CThing& thing) const { return &thing == &g_item ? g_carried : g_slot == &thing; }
CThing* CTCCarrying::RemoveThingFromPrimarySlot(bool a) { Word(a ? "empty? " : "empty; "); g_slot = 0; return &g_held; }
void CTCCarrying::PutThingInCarrySlot(CThing& thing, long slot, bool a) { Word("put "); Word(Name(&thing)); Word(" "); Number(slot); Word(a ? "; " : "? "); }
class CCreatureAction_DropWeapon { public: static void __fastcall DropWeapon(CThing& weapon, CTCCarrying& carrying, CThing& owner); };
void CCreatureAction_DropWeapon::DropWeapon(CThing& weapon, CTCCarrying& carrying, CThing& owner)                    // 0x00845CE0
{
    Word((void*)&carrying == g_carrying && &owner == &g_owner ? "drop " : "drop? "); Word(Name(&weapon)); Word("; "); if (!g_stuck) g_slot = 0;
}
class CTCInventoryItem { public: void ReturnToInventory(); };
static unsigned char g_inventoryItem[4]; void CTCInventoryItem::ReturnToInventory() { Word((void*)this == g_inventoryItem ? "returned; " : "returned? "); }          // 0x005D8E50
class CTCInventoryWeapons { public: void RefreshSheathedWeapons(); };
static unsigned char g_weapons[4]; void CTCInventoryWeapons::RefreshSheathedWeapons() { Word((void*)this == g_weapons ? "sheathed; " : "sheathed? "); }            // 0x005C9962
class CTCCombat { public: void SetMeleeFlourishValid(bool valid); };
static unsigned char g_combat[4]; void CTCCombat::SetMeleeFlourishValid(bool valid) { Word((void*)this == g_combat && !valid ? "no flourish; " : "flourish? "); }     // 0x00733E10
class CTCCreatureModeManager { public: void RefreshCurrentMode(); };
static unsigned char g_modes[4]; void CTCCreatureModeManager::RefreshCurrentMode() { Word((void*)this == g_modes ? "mode; " : "mode? "); }                            // 0x0073A840
class CTCWillEnflame { public: void CancelMove(); };
static unsigned char g_enflame[0x10]; void CTCWillEnflame::CancelMove() { Word((void*)this == g_enflame ? "cancel; " : "cancel? "); }                                // 0x007A44C0
class CCombatActionBase { protected: virtual void FinishAction(); };
void CCombatActionBase::FinishAction() { Word((void*)this == g_action ? "base; " : "base? "); }                      // 0x00859A20
class CCreatureAction_CastWillEnflameSpell { public: virtual void FinishAction(); };

static SComponent g_ownerMap[5] = { { 0x13, g_weapons }, { 0x30, g_combat }, { 0x31, g_modes }, { 0x46, g_carrying }, { 0x95, g_enflame } };
static SComponent g_heldMap[2] = { { 0x1a, g_inventoryItem }, { 0x48, 0 } };
static void Setup(CThing* item, CThing* held)
{
    Slot(0, 14, &SBaseDef::FindSubDef); Slot(1, 1, &SCarryDef::Destroy);
    memset(&g_owner, 0, sizeof g_owner); memset(&g_item, 0, sizeof g_item); memset(&g_held, 0, sizeof g_held);
    for (int i = 0; i < 5; ++i) Give(g_owner, g_ownerMap[i].Type, g_ownerMap, 5);
    Put(&g_item, 0x70, (void*)g_baseDef); g_baseDef[0] = g_table[0]; g_baseDef[7] = &g_manager;
    g_carryDef[0] = g_table[1]; REFERENCES = 1; g_carryDef[10] = (void*)6; g_hasEffects = true;                      // the carry slot is at +0x28
    memset(g_action, 0x5a, sizeof g_action); PutPointer(g_action, 8, &g_owner); PutPointer(g_action, 0x2c, item);
    g_slot = held; g_carried = false; g_stuck = false; g_main = false; memset(g_enflame, 0, sizeof g_enflame); g_enflame[0xd] = 1;
    g_words[0] = 0; g_log[0] = 0; g_live = 0; g_strings = 0;
}
static void Run() { ((CCreatureAction_CastWillEnflameSpell*)g_action)->CCreatureAction_CastWillEnflameSpell::FinishAction(); }
#define DID(words) (strcmp(g_words, words) == 0 && g_live == 0 && g_strings == 0 && REFERENCES == 1)

int main()
{
    Setup(&g_item, 0); Run();                                           // the slot is free, the spell was released
    CHECK(DID("base; put item 6; sheathed; no flourish; mode; "));
    Setup(&g_item, 0); g_carried = true; g_main = true; g_enflame[0xd] = 0; Run();                                   // item still carried, main player, spell not released
    CHECK(DID("base; remove item; put item 6; sheathed; no flourish; mode; aggressive; cancel; "));
    Setup(&g_item, &g_held); Give(g_held, 0x1a, g_heldMap, 2); Run();   // an inventory item in the slot
    CHECK(DID("base; remove held; returned; put item 6; sheathed; no flourish; mode; "));
    Setup(&g_item, &g_held); Run();                                     // a thing that is no inventory item
    CHECK(DID("base; remove held; put item 6; sheathed; no flourish; mode; "));
    Setup(&g_item, &g_held); Give(g_held, 0x1a, g_heldMap, 2); Give(g_held, 0x48, g_heldMap, 2); Run();              // a weapon
    CHECK(DID("base; drop held; returned; put item 6; sheathed; no flourish; mode; "));
    Setup(&g_item, &g_held); Give(g_held, 0x1a, g_heldMap, 2); g_stuck = true; Run();                                // it is still carried: not returned, the slot is emptied
    CHECK(DID("base; remove held; empty; put item 6; sheathed; no flourish; mode; "));
    Setup(&g_item, 0); g_owner.Raw[0x20 + 0x13 / 8] &= ~(1 << (0x13 & 7)); g_owner.Raw[0x20 + 0x30 / 8] &= ~(1 << (0x30 & 7)); Run();   // neither weapons nor combat
    CHECK(DID("base; put item 6; mode; "));
    Setup(&g_item, 0); g_item.Raw[0x91] = 1; g_enflame[0xd] = 0; Run(); CHECK(DID("base; cancel; "));                 // a dead item
    Setup(0, &g_held); Run(); CHECK(DID("base; "));                      // no item
    Setup(0, 0); g_enflame[0xd] = 0; g_owner.Raw[0x20 + 0x95 / 8] = 0; Run(); CHECK(DID("base; "));                  // no enflame component
    Setup(&g_item, 0); REFERENCES = 0; Run();                           // the last reference to the carryable definition
    CHECK(strcmp(g_words, "base; put item 6; sheathed; no flourish; mode; definition gone; ") == 0 && g_live == 0);
    puts("008ba3c0_TEST PASS");
    return 0;
}
