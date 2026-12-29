// Behaviour test for 0x00921630 CAIStateGroup_MinionWalkToMarker::IsRunnable(), linked with the row's object: runs when the scratchpad (type 0xAA) asks for a walk to a marker (state 8 or 9 at +0x38) and a thing with the script name at +0x50 exists.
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
    CCharString(const CCharString& other);                              // 0x0099EC30
    ~CCharString();                                                     // 0x0099EAE0
    const char* Text;
};
static int g_strings = 0;                                               // live strings
CCharString::CCharString(const char* text, long length) : Text(text) { if (length != -1) Word("length?"); ++g_strings; }
CCharString::CCharString(const CCharString& other) : Text(other.Text) { ++g_strings; }
CCharString::~CCharString() { --g_strings; }
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
class CThing {
public:
    unsigned char Raw[0xc0];                                            // type +0x10, component bits +0x20, component map +0x44, bit 0 of +0x91: dead
};
struct SComponent { long Type; void* Component; };
static void Give(CThing& thing, long type, SComponent* map, int count)  // the thing has the component
{
    thing.Raw[0x20 + type / 8] |= 1 << (type & 7);
    Put(&thing, 0x44, map); Put(&thing, 0x48, map + count);
}
class CThingFilter_HasScriptName { public: bool operator()(const CThing& thing) const; CCharString Name; };
class CThingSearchTools { public: template <class TFilter, class TThing> bool GetPFirstThing(const TFilter& filter, TThing** thing) const; };
static CThing g_creature; static unsigned char g_pad[0x60], g_tools[4]; static bool g_found;
template <> bool CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName, CThing>(const CThingFilter_HasScriptName& filter, CThing** thing) const   // 0x0056D050
{
    Word((void*)this == g_tools && g_strings == 2 ? "search " : "search? "); Word(filter.Name.Text); Word("; "); *thing = 0; return g_found;
}
static unsigned char g_group[0x60], g_before[0x60], g_brain[0x20];    // the state group: brain +0x04; the brain: creature +0x18
static bool OnlyChanged(int from, int to, int from2 = 0, int to2 = 0, int from3 = 0, int to3 = 0)
{
    for (int i = 0; i < 0x60; ++i) if (g_group[i] != g_before[i] && !(i >= from && i < to) && !(i >= from2 && i < to2) && !(i >= from3 && i < to3)) return false;
    return true;
}
static void Prepare(void* creature) { memset(g_group, 0x5a, sizeof g_group); Put(g_brain, 0x18, creature); Put(g_group, 4, (void*)g_brain); }
static void Ready() { memcpy(g_before, g_group, sizeof g_group); g_words[0] = 0; g_log[0] = 0; g_live = 0; }
class CWorld;
class CAIStateGroupBase { protected: const CThingSearchTools& PeekThingSearchTools() const; };
const CThingSearchTools& CAIStateGroupBase::PeekThingSearchTools() const { if ((void*)this != g_group) Word("group? "); return *(const CThingSearchTools*)g_tools; }   // 0x008FD000
class CAIStateGroup_MinionWalkToMarker { friend struct SCaller; protected: virtual bool IsRunnable(); };
struct SCaller { static bool Call() { return ((CAIStateGroup_MinionWalkToMarker*)g_group)->CAIStateGroup_MinionWalkToMarker::IsRunnable(); } };
static bool Run(long state, bool found)
{
    static SComponent map[3] = { { 8, 0 }, { 0xaa, g_pad }, { 0xab, 0 } };
    memset(&g_creature, 0, sizeof g_creature); Give(g_creature, 0xaa, map, 3); Prepare(&g_creature); g_found = found; g_strings = 0;
    memset(g_pad, 0, sizeof g_pad); Put(g_pad, 0x38, state); Put(g_pad, 0x50, "MARKER"); Ready();
    return SCaller::Call();
}

int main()
{
    CHECK(Run(8, true) && strcmp(g_words, "search MARKER; ") == 0 && g_strings == 0 && OnlyChanged(0, 0));
    CHECK(Run(9, true) && strcmp(g_words, "search MARKER; ") == 0 && g_strings == 0);
    CHECK(!Run(8, false) && strcmp(g_words, "search MARKER; ") == 0 && g_strings == 0);
    CHECK(!Run(7, true) && g_words[0] == 0);
    CHECK(!Run(10, true) && g_words[0] == 0 && OnlyChanged(0, 0));
    puts("00921630_TEST PASS");
    return 0;
}
