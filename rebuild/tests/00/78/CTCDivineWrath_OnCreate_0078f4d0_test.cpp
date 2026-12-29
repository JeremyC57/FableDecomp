// Behaviour test for 0x0078F4D0 CTCDivineWrath::OnCreate(), linked with the row's object: creates an obstruction with the parent's radius at the parent's position; a living one ignores the parent and is kept (+0xc0).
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

static unsigned char g_wrath[0x120], g_before[0x120]; static unsigned char g_physics[0x40];
class CTCDivineWrath { public: virtual void OnCreate(); };
static void Run(CThing* created, bool dead)
{
    memset(&g_owner, 0, sizeof g_owner); memset(&g_obstruction, 0, sizeof g_obstruction);
    Put(&g_owner, 0x60, (void*)g_physics); Put(g_physics, 0x34, 0.75f); GiveDriver(g_obstruction, 0xed, g_driver); g_obstruction.Raw[0x91] = dead ? 1 : 0xfe; g_created = created;
    memset(g_wrath, 0x5a, sizeof g_wrath); Put(g_wrath, 4, &g_owner); PutPointer(g_wrath, 0xc0, &g_old); memcpy(g_before, g_wrath, sizeof g_wrath);
    g_words[0] = 0; g_log[0] = 0; g_live = 0;
    ((CTCDivineWrath*)g_wrath)->CTCDivineWrath::OnCreate();
}
static bool OnlyPointer() { for (int i = 0; i < 0x120; ++i) if (g_wrath[i] != g_before[i] && !(i >= 0xc4 && i < 0xc8)) return false; return true; }

int main()
{
    Run(&g_obstruction, false);
    CHECK(strcmp(g_words, "obstruction 1 2 3 to owner, radius 0.75 ; ignores owner; ") == 0 && g_live == 0);
    CHECK(ItemAt(g_wrath, 0xc0) == &g_obstruction && OnlyPointer());
    Run(&g_obstruction, true);                                          // a dead one is not kept
    CHECK(strcmp(g_words, "obstruction 1 2 3 to owner, radius 0.75 ; ") == 0 && ItemAt(g_wrath, 0xc0) == &g_old && OnlyPointer() && g_live == 0);
    Run(0, false);                                                      // none was created
    CHECK(strcmp(g_words, "obstruction 1 2 3 to owner, radius 0.75 ; ") == 0 && ItemAt(g_wrath, 0xc0) == &g_old && OnlyPointer() && g_live == 0);
    puts("0078f4d0_TEST PASS");
    return 0;
}
