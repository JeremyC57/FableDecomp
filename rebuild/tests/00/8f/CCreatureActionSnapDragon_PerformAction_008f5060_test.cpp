// Behaviour test for 0x008F5060 CCreatureAction_SnapDragon::PerformAction(), linked with the row's object: an obstruction at the dragon's mouth (at the owner's height) that lives 1.5 seconds and ignores the owner, then an explosion 2.5 units behind the mouth to which the owner is immune.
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
class C3DVector { public: float X, Y, Z; };
static void Decimals(const C3DVector& v) { Decimal(v.X); Decimal(v.Y); Decimal(v.Z); }
class CThing {
public:
    const C3DVector& GetPos() const;                                    // 0x004C73D0
    unsigned char Raw[0xc0];                                            // driver types +0x20 (bits), driver +0x5c, physics +0x60, graphic appearance +0x64, bit 0 of +0x91: dead
};
static void PutPointer(void* object, int at, void* item)                // a live intelligent pointer inside an object
{
    static CBaseIntelligentPointer plain; plain.Item = (CBaseObject*)item; memcpy((char*)object + at, &plain, 8);
}
static void* ItemAt(const void* object, int at) { return AT(void*, object, at + 4); }
static void GiveDriver(CThing& thing, long type, void* driver) { thing.Raw[0x20 + type / 8] |= 1 << (type & 7); Put(&thing, 0x5c, driver); }

static CThing g_owner, g_obstruction, g_old;
static C3DVector g_pos = { 1.0f, 2.0f, 3.0f };
const C3DVector& CThing::GetPos() const { if (this != &g_owner) Word("position? "); return g_pos; }
static unsigned char g_driver[0x40];                                    // the obstruction's driver (type 0xED), its things to ignore +0x2c
class CTCDPhysicalObstruction {
public:
    static CThing* __fastcall Create(const C3DVector& from, const C3DVector& to, float radius);                       // 0x007FD4B0
    void SetLifeTimeSeconds(float seconds);                                                                           // 0x007FD3D0
};
static CThing* g_created; static C3DVector g_from; static bool g_toOwner;
CThing* CTCDPhysicalObstruction::Create(const C3DVector& from, const C3DVector& to, float radius)
{
    g_from = from; g_toOwner = &to == &g_pos;
    Word("obstruction "); Decimals(from); Word(g_toOwner ? "to owner, radius " : "to? "); Decimal(radius); Word("; "); return g_created;
}
void CTCDPhysicalObstruction::SetLifeTimeSeconds(float seconds) { Word((void*)this == g_driver ? "life " : "life? "); Decimal(seconds); Word("; "); }
template <class T> class CIntelligentPointer;
namespace std {
template <class T> class allocator;
template <class T, class A> class vector { public: void push_back(const T& value); };
}
typedef CIntelligentPointer<CThing> TPointer; typedef std::vector<TPointer, std::allocator<TPointer> > TThings;
template <> void TThings::push_back(const TPointer& value)               // 0x004AD520
{
    Word((void*)this == g_driver + 0x2c && ((const CBaseIntelligentPointer&)value).Item == (CBaseObject*)&g_owner && g_live == 1 ? "ignores owner; " : "ignores? ");
}

static void* g_table[128];                                              // the class table of the physics; only slot 70 may be called
template <class F> static void Slot(int slot, F function) { memcpy(&g_table[slot], &function, sizeof(void*)); }
static void* g_physics[4]; static unsigned char g_graphics[4];
struct SPhysics { C3DVector GetFacingVector() { if ((void*)this != g_physics) Word("facing? "); C3DVector v; v.X = 0.5f; v.Y = -1.0f; v.Z = 0.25f; return v; } };
class CRightHandedSet { public: C3DVector Up, Forward; };
namespace NGraphicAppearance { class CTCGraphicAppearance { public: bool GetDummyObject(const CCharString& name, long a, unsigned long b, C3DVector& position, CRightHandedSet& orientation, float scale) const; }; }
bool NGraphicAppearance::CTCGraphicAppearance::GetDummyObject(const CCharString& name, long a, unsigned long b, C3DVector& position, CRightHandedSet& orientation, float scale) const   // 0x004C08C0
{
    if ((void*)this != g_graphics || a != 0 || b != 0 || scale != 1.0f || strcmp(name.Text, "DRAGON_MOUTH_DUMMY") != 0) Word("dummy? ");
    if (position.X != 1.0f || position.Y != 2.0f || position.Z != 3.0f) Word("start? ");                             // starts from the owner's position
    position.X = 10.0f; position.Y = 20.0f; position.Z = 30.0f; memset(&orientation, 0, sizeof orientation); return true;
}
class CDefinitionManager { public: long GetDefGlobalIndexFromName(const CCharString& name) const; };
class CGameDefinitionManager : public CDefinitionManager { public: static CGameDefinitionManager& __fastcall Get(); };
static CGameDefinitionManager g_manager;
CGameDefinitionManager& CGameDefinitionManager::Get() { return g_manager; }                                           // 0x0044C6B0
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name) const                                     // 0x009AD410
{
    Word(this == &g_manager ? "definition " : "definition? "); Word(name.Text); Word("; "); return 55;
}
static CThing g_explosion; static unsigned char g_explosionDriver[4]; static CThing* g_exploded;                     // its driver has type 0x41
class CTCDExplosion {
public:
    static CThing* __fastcall Create(long definition, const C3DVector& position, const C3DVector& from);              // 0x0080C500
    void SetThingAsImmune(CThing& thing);                                                                             // 0x0080CBF0
};
CThing* CTCDExplosion::Create(long definition, const C3DVector& position, const C3DVector& from)
{
    Word("explosion "); Number(definition); Word(" "); Decimals(position); Word(&from == &g_pos ? "from owner; " : "from? "); return g_exploded;
}
void CTCDExplosion::SetThingAsImmune(CThing& thing) { Word((void*)this == g_explosionDriver && &thing == &g_owner ? "owner immune; " : "immune? "); }

static unsigned char g_action[0x140];                                   // the action: owner +0x08
class CCreatureAction_SnapDragon { public: virtual void PerformAction(); };
static void Run(CThing* obstruction, CThing* explosion)
{
    Slot(70, &SPhysics::GetFacingVector); g_physics[0] = g_table;
    memset(&g_owner, 0, sizeof g_owner); Put(&g_owner, 0x60, (void*)g_physics); Put(&g_owner, 0x64, (void*)g_graphics);
    memset(&g_obstruction, 0, sizeof g_obstruction); GiveDriver(g_obstruction, 0xed, g_driver); g_created = obstruction;
    memset(&g_explosion, 0, sizeof g_explosion); GiveDriver(g_explosion, 0x41, g_explosionDriver); g_exploded = explosion;
    memset(g_action, 0x5a, sizeof g_action); PutPointer(g_action, 8, &g_owner);
    g_words[0] = 0; g_log[0] = 0; g_live = 0; g_strings = 0;
    ((CCreatureAction_SnapDragon*)g_action)->CCreatureAction_SnapDragon::PerformAction();
}

int main()
{
    Run(&g_obstruction, &g_explosion);
    CHECK(strcmp(g_words, "obstruction 10 20 3 to owner, radius 1.5 ; life 1.5 ; ignores owner; definition THING_EXPLOSION_JACK_DRAGON_BITE; explosion 55 8.75 22.5 2.375 from owner; owner immune; ") == 0 && g_live == 0 && g_strings == 0);
    CHECK(ItemAt(g_action, 8) == &g_owner);
    Run(0, &g_explosion);                                                       // no obstruction could be created
    CHECK(strcmp(g_words, "obstruction 10 20 3 to owner, radius 1.5 ; definition THING_EXPLOSION_JACK_DRAGON_BITE; explosion 55 8.75 22.5 2.375 from owner; owner immune; ") == 0 && g_live == 0 && g_strings == 0);
    Run(&g_obstruction, 0);                                             // no explosion
    CHECK(strcmp(g_words, "obstruction 10 20 3 to owner, radius 1.5 ; life 1.5 ; ignores owner; definition THING_EXPLOSION_JACK_DRAGON_BITE; explosion 55 8.75 22.5 2.375 from owner; ") == 0 && g_live == 0);
    puts("008f5060_TEST PASS");
    return 0;
}
