// Behaviour test for 0x008CFFE0 CGameScriptThing::InitFromThing(const CThing&) (private), linked with the row's object: the script thing holds the thing (+0x0c) and takes its script name, unique id and script data; a home position that is still zero comes from a creature's initial position; position and facing come from its physics.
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
    const CCharString& operator=(const CCharString& other);             // 0x0099EFB0
    const char* Text;
};
static int g_strings = 0;                                               // live strings
CCharString::CCharString(const char* text, long length) : Text(text) { if (length != -1) Word("length?"); ++g_strings; }
CCharString::~CCharString() { --g_strings; }
const CCharString& CCharString::operator=(const CCharString& other) { Word("= "); Word(other.Text); Word("; "); Text = other.Text; return *this; }
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
class CThing {
public:
    unsigned char Raw[0x100];                                            // type +0x10, unique id +0x18, physics +0x60, script name +0x74, script data +0x78, initial position +0xe8 (creatures)
};
static void PutPointer(void* object, int at, void* item)                // a live intelligent pointer inside an object
{
    static CBaseIntelligentPointer plain; plain.Item = (CBaseObject*)item; memcpy((char*)object + at, &plain, 8);
}
static void* ItemAt(const void* object, int at) { return AT(void*, object, at + 4); }
static void* g_table[1][64];                                            // class tables; only the slots the function may call are filled in
template <class F> static void Slot(int table, int slot, F function) { memcpy(&g_table[table][slot], &function, sizeof(void*)); }

extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
class CGameScriptThing { friend struct SCaller; void InitFromThing(const CThing& thing); };
struct SCaller { static void Call(void* object, const CThing& thing) { ((CGameScriptThing*)object)->InitFromThing(thing); } };
static CThing g_thing, g_old; static unsigned char g_script[0x48], g_physics[0x20];
struct SPhysics { float GetFacingAngleXY() const { Word((void*)this == g_physics ? "angle; " : "angle? "); return -1.75f; } };
static void Put3(void* object, int at, float x, float y, float z) { Put(object, at, x); Put(object, at + 4, y); Put(object, at + 8, z); }
static bool Is3(const void* object, int at, float x, float y, float z) { return AT(float, object, at) == x && AT(float, object, at + 4) == y && AT(float, object, at + 8) == z; }
static void Run(int type, bool physics, float home)
{
    Slot(0, 63, &SPhysics::GetFacingAngleXY); memset(&g_thing, 0, sizeof g_thing); memset(g_physics, 0, sizeof g_physics);
    Put(g_physics, 0, (void*)g_table[0]); Put3(g_physics, 0xc, 1.0f, 2.0f, 3.0f);
    g_thing.Raw[0x10] = (unsigned char)type; Put(&g_thing, 0x18, 0x9abcdef0UL); Put(&g_thing, 0x1c, 0x12345678UL); Put(&g_thing, 0x60, physics ? (void*)g_physics : (void*)0);
    Put(&g_thing, 0x74, "name"); Put(&g_thing, 0x78, "data"); Put3(&g_thing, 0xe8, 11.0f, -4.0f, 7.0f);
    memset(g_script, 0x5a, sizeof g_script); PutPointer(g_script, 0xc, &g_old); Put3(g_script, 0x28, 6.0f, 6.0f, 6.0f); Put3(g_script, 0x34, 0.0f, home, 0.0f); Put(g_script, 0x40, 6.0f);
    g_words[0] = 0; g_log[0] = 0; g_live = 0;
    SCaller::Call(g_script, g_thing);
}
static bool Identity() { return ItemAt(g_script, 0xc) == &g_thing && AT(unsigned long, g_script, 0x18) == 0x9abcdef0UL && AT(unsigned long, g_script, 0x1c) == 0x12345678UL && AT(long, g_script, 0x14) == 0x5a5a5a5a && AT(long, g_script, 0x44) == 0x5a5a5a5a && g_live == 0; }

int main()
{
    Run(1, true, 0.0f);                                                 // a creature with physics, no home yet
    CHECK(strcmp(g_words, "= name; = data; angle; ") == 0 && Identity());
    CHECK(strcmp(AT(const char*, g_script, 0x20), "name") == 0 && strcmp(AT(const char*, g_script, 0x24), "data") == 0);
    CHECK(Is3(g_script, 0x28, 1.0f, 2.0f, 3.0f) && Is3(g_script, 0x34, 11.0f, -4.0f, 7.0f) && AT(float, g_script, 0x40) == -1.75f);
    Run(1, true, 0.00005f); CHECK(Is3(g_script, 0x34, 11.0f, -4.0f, 7.0f));                       // as good as zero
    Run(1, true, 2.0f);     CHECK(Is3(g_script, 0x34, 0.0f, 2.0f, 0.0f) && Is3(g_script, 0x28, 1.0f, 2.0f, 3.0f) && Identity());   // a home stays
    Run(2, true, 0.0f);     CHECK(Is3(g_script, 0x34, 0.0f, 0.0f, 0.0f) && Is3(g_script, 0x28, 1.0f, 2.0f, 3.0f) && Identity());   // not a creature
    Run(1, false, 0.0f);                                                // no physics: position and angle stay
    CHECK(strcmp(g_words, "= name; = data; ") == 0 && Is3(g_script, 0x28, 6.0f, 6.0f, 6.0f) && AT(float, g_script, 0x40) == 6.0f && Is3(g_script, 0x34, 11.0f, -4.0f, 7.0f) && Identity());
    puts("008cffe0_TEST PASS");
    return 0;
}
