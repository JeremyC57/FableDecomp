// Behaviour test for 0x007FBE50 CTCKraken::UpdateBeamExplosion() (private), linked with the row's object: nothing without a living target and beam effect or before the interval is over; else an explosion on the beam (from the mouth dummy against its up vector, or from the effect along its facing), to which the kraken is immune, and the BEAM_HIT effect where something is in the way of the beam.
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
static void Decimals(const C3DVector& v) { Decimal(v.X); Decimal(v.Y); Decimal(v.Z); }
class CThing {
public:
    const C3DVector& GetPos() const;                                    // 0x004C73D0
    unsigned char Raw[0xc0];                                            // driver types +0x20 (bits), driver +0x5c, physics +0x60, graphic appearance +0x64, definition +0x70, bit 0 of +0x91: dead
};
static void PutPointer(void* object, int at, void* item)                // a live intelligent pointer inside an object
{
    static CBaseIntelligentPointer plain; plain.Item = (CBaseObject*)item; memcpy((char*)object + at, &plain, 8);
}
static void* ItemAt(const void* object, int at) { return AT(void*, object, at + 4); }
static void GiveDriver(CThing& thing, long type, void* driver) { thing.Raw[0x20 + type / 8] |= 1 << (type & 7); Put(&thing, 0x5c, driver); }
static void* g_table[4][64];                                            // class tables; only the slots the function may call are filled in
template <class F> static void Slot(int table, int slot, F function) { memcpy(&g_table[table][slot], &function, sizeof(void*)); }

static CThing g_owner, g_target, g_beam;                                // the kraken's thing, its target, its beam effect
static C3DVector g_pos = { 1.0f, 2.0f, 3.0f };
const C3DVector& CThing::GetPos() const { if (this != &g_beam) Word("position? "); return g_pos; }
// the kraken's definition gives the index of its special-effects definition, the manager the definition, and its map (+0x28) the effect's number
class CDefClassBase;
template <class T> class CDefPointer { public: CDefPointer(T* object, int) : Object(object) { } CDefPointer(const CDefPointer& other); T* Object; };   // the copy constructor makes it a class that is returned in memory
static void* g_baseDef[8]; static bool g_held; static void* g_effectsDef[0x34 / 4]; static bool g_hasEffects, g_hasName; static long g_index = 77;
#define REFERENCES (*(long*)&g_effectsDef[1])
class CDefinitionManager {
public:
    long GetDefGlobalIndexFromName(const CCharString& name) const;      // 0x009AD410
protected:
    CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long index);
};
class CGameDefinitionManager : public CDefinitionManager { };
static CGameDefinitionManager g_manager;
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index)     // 0x009ADA10
{
    if (this != &g_manager || index != 77) Word("definition? ");
    ++REFERENCES;
    return CDefPointer<CDefClassBase>((CDefClassBase*)g_effectsDef, 0);
}
struct SBaseDef { const long* FindSubDef(const CCharString& name) { if ((void*)this != g_baseDef || strcmp(name.Data->Text, "CSpecialEffectsDef") != 0) Word("sub definition? "); g_held = g_baseDef[1] == (void*)4; return g_hasEffects ? &g_index : 0; } };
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
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name) const
{
    Word(this == &g_manager ? "definition " : "definition? "); Word(name.Data->Text); Word("; "); return 55;
}
static CThing g_explosion; static unsigned char g_explosionDriver[4]; static CThing* g_exploded;                     // its driver has type 0x41
class CTCDExplosion {
public:
    static CThing* __fastcall Create(long definition, const C3DVector& position, const C3DVector& to);              // 0x0080C500
    void SetThingAsImmune(CThing& thing);                                                                             // 0x0080CBF0
};
CThing* CTCDExplosion::Create(long definition, const C3DVector& position, const C3DVector& to)
{
    Word("explosion "); Number(definition); Word(" "); Decimals(position); Word("to "); Decimals(to); Word("; "); return g_exploded;
}
void CTCDExplosion::SetThingAsImmune(CThing& thing) { Word((void*)this == g_explosionDriver && &thing == &g_owner ? "owner immune; " : "immune? "); }
class CRightHandedSet { public: C3DVector Up, Forward; };
static void* g_physics[4]; static unsigned char g_graphics[4]; static bool g_dummy;
struct SPhysics { C3DVector GetFacingVector() { if ((void*)this != g_physics) Word("facing? "); C3DVector v; v.X = 0.5f; v.Y = -1.0f; v.Z = 0.25f; return v; } };
namespace NGraphicAppearance { class CTCGraphicAppearance { public: bool GetDummyObject(const CCharString& name, long a, unsigned long b, C3DVector& position, CRightHandedSet& orientation, float scale) const; }; }
bool NGraphicAppearance::CTCGraphicAppearance::GetDummyObject(const CCharString& name, long a, unsigned long b, C3DVector& position, CRightHandedSet& orientation, float scale) const   // 0x004C08C0
{
    if ((void*)this != g_graphics || a != 0 || b != 0 || scale != 1.0f || strcmp(name.Data->Text, "MOUTH_DUMMY") != 0) Word("dummy? ");
    position.X = 10.0f; position.Y = 20.0f; position.Z = 30.0f; orientation.Up.X = 0.5f; orientation.Up.Y = -1.0f; orientation.Up.Z = 0.25f;
    orientation.Forward.X = orientation.Forward.Y = orientation.Forward.Z = 77.0f; return g_dummy;
}
static unsigned char g_kraken[0x80], g_krakenDef[0x80]; static void* g_world[16]; static void* g_camera[2]; static unsigned char g_cameraManager[0x80];
class CWorld { public: static long __fastcall GetFrame(); };
long CWorld::GetFrame() { return 500; }                                                                              // 0x0049D870
long g_LastBeamExplosionFrame;                                                                                       // 0x013BAF10
class CTCBase { protected: CWorld& GetWorld() const; const CGameDefinitionManager& GetDefinitionManager() const; };
CWorld& CTCBase::GetWorld() const { if ((void*)this != g_kraken) Word("world? "); return *(CWorld*)g_world; }         // 0x00686A70
const CGameDefinitionManager& CTCBase::GetDefinitionManager() const { if ((void*)this != g_kraken) Word("manager? "); return g_manager; }   // 0x006869D0
struct SCamera { void GetCameraManager(const void** manager) { if ((void*)this != g_camera) Word("camera? "); *manager = g_cameraManager; } };
namespace NCameraModes { class CTools { public: enum ELOSTest { TEST_FORCE = 0x7fffffff };
    bool IsLineOfSight(const C3DVector& from, const C3DVector& to, C3DVector& hitPos, C3DVector& hitNormal, float& distance, const CThing** hitThing, ELOSTest test, bool flag) const; }; }
static bool g_free;
bool NCameraModes::CTools::IsLineOfSight(const C3DVector& from, const C3DVector& to, C3DVector& hitPos, C3DVector& hitNormal, float& distance, const CThing** hitThing, ELOSTest test, bool flag) const   // 0x00877C40
{
    Word((void*)this == g_cameraManager + 0x78 && test == 0xf && !flag ? "line " : "line? "); Decimals(from); Word("to "); Decimals(to); Word("; ");
    hitPos.X = 100.0f; hitPos.Y = 200.0f; hitPos.Z = 300.0f; hitNormal.X = hitNormal.Y = hitNormal.Z = 2.0f; distance = 3.0f; *hitThing = 0;
    return g_free;
}
class CTCDParticleEmitter { public: static CThing* __fastcall Create(long effect, const C3DVector& position, bool flag); };   // 0x006E0880
CThing* CTCDParticleEmitter::Create(long effect, const C3DVector& position, bool flag) { Word(flag ? "effect? " : "effect "); Number(effect); Word(" "); Decimals(position); Word("; "); return 0; }
class CTCKraken { friend struct SCaller; void UpdateBeamExplosion(); public: void AddStrikeExplosion(CThing* explosion); };
void CTCKraken::AddStrikeExplosion(CThing* explosion) { Word((void*)this == g_kraken && explosion == &g_explosion ? "strike; " : "strike? "); }   // 0x007FBA20
struct SCaller { static void Call() { ((CTCKraken*)g_kraken)->UpdateBeamExplosion(); } };

static void Setup(long mode, bool dummy, bool free)
{
    Slot(0, 14, &SBaseDef::FindSubDef); Slot(1, 1, &SEffectsDef::Destroy); Slot(2, 70, &SPhysics::GetFacingVector); Slot(3, 10, &SCamera::GetCameraManager);
    memset(&g_owner, 0, sizeof g_owner); memset(&g_target, 0, sizeof g_target); memset(&g_beam, 0, sizeof g_beam); memset(&g_explosion, 0, sizeof g_explosion);
    Put(&g_owner, 0x64, (void*)g_graphics); Put(&g_owner, 0x70, (void*)g_baseDef); g_physics[0] = g_table[2]; Put(&g_beam, 0x60, (void*)g_physics); GiveDriver(g_explosion, 0x41, g_explosionDriver);
    g_baseDef[0] = g_table[0]; g_baseDef[1] = (void*)3; g_baseDef[7] = &g_manager; g_world[13] = g_camera; g_camera[0] = g_table[3];
    g_effectsDef[0] = g_table[1]; REFERENCES = 1; g_effectsDef[10] = g_end; g_hasEffects = g_hasName = true;
    g_node[4] = (long)CCRC::Calc(0, "BEAM_HIT", 8); g_node[5] = 1234; g_end[5] = 4321;
    memset(g_krakenDef, 0x5a, sizeof g_krakenDef); Put(g_krakenDef, 0x54, 2.0f); Put(g_krakenDef, 0x60, 4.0f); Put(g_krakenDef, 0x64, 8.0f); Put(g_krakenDef, 0x68, 30L);
    memset(g_kraken, 0x5a, sizeof g_kraken); Put(g_kraken, 4, &g_owner); Put(g_kraken, 0xc, (void*)g_krakenDef); PutPointer(g_kraken, 0x20, &g_target); PutPointer(g_kraken, 0x34, &g_beam); Put(g_kraken, 0x64, mode);
    g_dummy = dummy; g_free = free; g_held = false; g_exploded = &g_explosion; g_LastBeamExplosionFrame = 469;
    g_words[0] = 0; g_log[0] = 0; g_live = 0; g_strings = 0;
}
#define DID(words, frame) (strcmp(g_words, words) == 0 && g_LastBeamExplosionFrame == frame && g_live == 0 && g_strings == 0 && REFERENCES == 1 && g_baseDef[1] == (void*)3)
#define LOW "definition KRAKEN_BEAM_EXPLOSION; explosion 55 8 24 29 to 7 26 28.5 ; "
#define LOWLINE "line 10 20 30 to 7 26 28.5 ; "

int main()
{
    Setup(4, true, false); SCaller::Call();                             // the low beam from the mouth, something is in the way
    CHECK(DID(LOW "owner immune; strike; " LOWLINE "effect 1234 100 200 300 ; ", 500) && g_held);                     // the definition is held during the question
    Setup(4, true, true); SCaller::Call();                              // nothing in the way
    CHECK(DID(LOW "owner immune; strike; " LOWLINE, 500));
    Setup(3, false, false); SCaller::Call();                            // the high beam, no mouth dummy: from the effect along its facing
    CHECK(DID("definition KRAKEN_BEAM_EXPLOSION; explosion 55 5 -6 5 to 6 -8 5.5 ; owner immune; strike; line 1 2 3 to 6 -8 5.5 ; effect 1234 100 200 300 ; ", 500));
    Setup(4, true, false); g_exploded = 0; SCaller::Call();             // no explosion could be created: the frame stays
    CHECK(DID(LOW LOWLINE "effect 1234 100 200 300 ; ", 469));
    Setup(4, true, false); g_hasEffects = false; SCaller::Call(); CHECK(DID(LOW "owner immune; strike; ", 500));
    Setup(4, true, false); g_hasName = false; SCaller::Call(); CHECK(DID(LOW "owner immune; strike; ", 500));
    Setup(4, true, false); g_LastBeamExplosionFrame = 470; SCaller::Call(); CHECK(DID("", 470));                      // exactly the interval: too early
    Setup(4, true, false); g_target.Raw[0x91] = 1; SCaller::Call(); CHECK(DID("", 469));
    Setup(4, true, false); PutPointer(g_kraken, 0x20, 0); SCaller::Call(); CHECK(DID("", 469));
    Setup(4, true, false); g_beam.Raw[0x91] = 1; SCaller::Call(); CHECK(DID("", 469));
    Setup(4, true, false); PutPointer(g_kraken, 0x34, 0); SCaller::Call(); CHECK(DID("", 469));
    puts("007fbe50_TEST PASS");
    return 0;
}
