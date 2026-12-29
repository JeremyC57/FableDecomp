// Behaviour test for 0x008C8380 CCreatureAction_BanditKingStuck::Initialise(), linked with the row's object: names the animation, unless a living effect is kept already (+0x118) creates the STUCKLOOP effect of the owner's definition at the owner's position, keeps it, attaches a living one to the owner, base Initialise.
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
class C3DVector { public: float X, Y, Z; };
class CThing {
public:
    const C3DVector& GetPos() const;                                    // 0x004C73D0
    unsigned char Raw[0xc0];                                            // component bits +0x20, component map +0x44, definition +0x70, bit 0 of +0x91: dead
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
static void* g_table[4][64];                                            // class tables; only the slots the function may call are filled in
template <class F> static void Slot(int table, int slot, F function) { memcpy(&g_table[table][slot], &function, sizeof(void*)); }

static CThing g_owner, g_effect, g_old;
static C3DVector g_pos = { 1.0f, 2.0f, 3.0f };
static unsigned char g_action[0x140];                                   // the action: owner +0x08
const C3DVector& CThing::GetPos() const { if (this != &g_owner) Word("position? "); return g_pos; }

// the owner's definition gives the index of its special-effects definition, the manager the definition, and its map (+0x28) the effect's number
class CDefClassBase;
template <class T> class CDefPointer { public: CDefPointer(T* object, int) : Object(object) { } CDefPointer(const CDefPointer& other); T* Object; };   // the copy constructor makes it a class that is returned in memory
static void* g_baseDef[8]; static void* g_effectsDef[0x34 / 4]; static bool g_hasEffects, g_hasName; static long g_index = 77;
#define REFERENCES (*(long*)&g_effectsDef[1])
class CDefinitionManager { protected: CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long index); };
static CDefinitionManager g_manager;
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index)     // 0x009ADA10
{
    if (this != &g_manager || index != 77) Word("definition? ");
    ++REFERENCES;
    return CDefPointer<CDefClassBase>((CDefClassBase*)g_effectsDef, 0);
}
struct SBaseDef { const long* FindSubDef(const CCharString& name) { if ((void*)this != g_baseDef || strcmp(name.Data->Text, "CSpecialEffectsDef") != 0) Word("sub definition? "); return g_hasEffects ? &g_index : 0; } };
struct SEffectsDef { void Destroy() { Word((void*)this == g_effectsDef ? "definition gone; " : "gone? "); } };
class CCRC { public: static unsigned long __fastcall Calc(unsigned long start, const void* data, unsigned long length); };
unsigned long CCRC::Calc(unsigned long start, const void* data, unsigned long length)  // 0x004014A0; any function of the text will do here
{
    unsigned long crc = start; for (unsigned long i = 0; i < length; ++i) crc = crc * 31 + ((const unsigned char*)data)[i];
    return crc;
}
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class P> struct _Select1st; template <class K> struct less; template <class T> class allocator; template <class T> struct _Const_traits;
template <class V, class Traits> struct _Rb_tree_iterator { _Rb_tree_iterator(void* node) : _M_node(node) { } _Rb_tree_iterator(const _Rb_tree_iterator& other); void* _M_node; };
template <class K, class V, class KeyOfValue, class Compare, class Alloc> class _Rb_tree { public: _Rb_tree_iterator<V, _Const_traits<V> > find(const K& key) const; };
}
typedef std::pair<const unsigned long, long> TEffect;
typedef std::_Rb_tree<unsigned long, TEffect, std::_Select1st<TEffect>, std::less<unsigned long>, std::allocator<TEffect> > TEffects;
static long g_node[8], g_end[8];                                        // a node: links 16 bytes, key +0x10, number +0x14
template <> std::_Rb_tree_iterator<TEffect, std::_Const_traits<TEffect> > TEffects::find(const unsigned long& key) const   // 0x006699C0
{
    if ((void*)this != &g_effectsDef[10]) Word("map? ");
    return std::_Rb_tree_iterator<TEffect, std::_Const_traits<TEffect> >(g_hasName && key == (unsigned long)g_node[4] ? g_node : g_end);
}
static unsigned char g_emitter[4];
class CTCDParticleEmitter {
public:
    static CThing* __fastcall Create(long effect, const C3DVector& position, bool flag);                              // 0x006E0880
    void AttachToThing(CThing& thing, long mode, const CCharString& dummy, long a, float b);                          // 0x006E0BE0
};
static CThing* g_created;
CThing* CTCDParticleEmitter::Create(long effect, const C3DVector& position, bool flag)
{
    Word("create "); Number(effect); Word(&position == &g_pos && !flag ? "; " : "? "); return g_created;
}
void CTCDParticleEmitter::AttachToThing(CThing& thing, long mode, const CCharString& dummy, long a, float b)
{
    Word((void*)this == g_emitter && &thing == &g_owner && a == 0 && b == 0.0f ? "attach " : "attach? "); Number(mode); Word(" '"); Word(dummy.Data->Text); Word("'; ");
}
class CCombatActionBase { public: virtual void Initialise(); void SetCombatAnimation(const CCharString& name); };
void CCombatActionBase::Initialise() { Word((void*)this == g_action ? "base; " : "base? "); }                       // 0x00857520
void CCombatActionBase::SetCombatAnimation(const CCharString& name) { Word((void*)this == g_action ? "animation " : "animation? "); Word(name.Data->Text); Word("; "); }   // 0x008574D0

static SComponent g_map[3] = { { 9, 0 }, { 0x4b, g_emitter }, { 0x4c, 0 } };
static void Setup(CThing* held, bool heldDead, bool createdDead)
{
    Slot(0, 14, &SBaseDef::FindSubDef); Slot(1, 1, &SEffectsDef::Destroy);
    memset(&g_owner, 0, sizeof g_owner); memset(&g_effect, 0, sizeof g_effect); memset(&g_old, 0, sizeof g_old);
    Put(&g_owner, 0x70, (void*)g_baseDef); g_baseDef[0] = g_table[0]; g_baseDef[7] = &g_manager;
    g_effectsDef[0] = g_table[1]; REFERENCES = 1; g_effectsDef[10] = g_end; g_hasEffects = g_hasName = true;
    g_node[4] = (long)CCRC::Calc(0, "STUCKLOOP", (unsigned long)strlen("STUCKLOOP")); g_node[5] = 1234; g_end[5] = 4321;
    Give(g_effect, 0x4b, g_map, 3); g_effect.Raw[0x91] = createdDead ? 1 : 0xfe; g_created = &g_effect; g_old.Raw[0x91] = heldDead ? 1 : 0xfe;
    memset(g_action, 0x5a, sizeof g_action); PutPointer(g_action, 8, &g_owner); PutPointer(g_action, 0x118, held);
    g_words[0] = 0; g_log[0] = 0; g_live = 0; g_strings = 0;
}
#define CLEAN (g_live == 0 && g_strings == 0 && REFERENCES == 1)

class CCreatureAction_BanditKingStuck { public: virtual void Initialise(); };
static void Run() { ((CCreatureAction_BanditKingStuck*)g_action)->CCreatureAction_BanditKingStuck::Initialise(); }

int main()
{
    Setup(0, false, false); Run();                                      // the effect is created, kept and attached
    CHECK(strcmp(g_words, "animation BK_STUCK; create 1234; attach 42 ''; base; ") == 0 && CLEAN);
    CHECK(ItemAt(g_action, 0x118) == &g_effect && ItemAt(g_action, 8) == &g_owner);
    Setup(&g_old, true, false); Run();                                  // a dead effect is replaced
    CHECK(strcmp(g_words, "animation BK_STUCK; create 1234; attach 42 ''; base; ") == 0 && ItemAt(g_action, 0x118) == &g_effect && CLEAN);
    Setup(0, false, true); Run();                                       // the new effect is dead: kept, not attached
    CHECK(strcmp(g_words, "animation BK_STUCK; create 1234; base; ") == 0 && ItemAt(g_action, 0x118) == &g_effect && CLEAN);
    Setup(0, false, false); g_created = 0; Run();                       // no new effect
    CHECK(strcmp(g_words, "animation BK_STUCK; create 1234; base; ") == 0 && ItemAt(g_action, 0x118) == 0 && CLEAN);
    Setup(&g_old, true, false); g_hasName = false; Run();               // the definition does not know the name
    CHECK(strcmp(g_words, "animation BK_STUCK; base; ") == 0 && ItemAt(g_action, 0x118) == &g_old && CLEAN);
    Setup(&g_old, true, false); g_hasEffects = false; Run();            // no special-effects definition
    CHECK(strcmp(g_words, "animation BK_STUCK; base; ") == 0 && ItemAt(g_action, 0x118) == &g_old && CLEAN);
    Setup(0, false, false); REFERENCES = 0; Run();                      // the last reference: the definition goes before the base Initialise
    CHECK(strcmp(g_words, "animation BK_STUCK; create 1234; attach 42 ''; definition gone; base; ") == 0 && g_live == 0 && g_strings == 0 && REFERENCES == 0);
    Setup(&g_old, false, false); Run();                                 // a living effect stays
    CHECK(strcmp(g_words, "animation BK_STUCK; base; ") == 0 && ItemAt(g_action, 0x118) == &g_old && CLEAN);
    puts("008c8380_TEST PASS");
    return 0;
}
