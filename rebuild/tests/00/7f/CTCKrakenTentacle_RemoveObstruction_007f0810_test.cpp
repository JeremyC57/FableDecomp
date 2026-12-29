// Behaviour test for 0x007F0810 CTCKrakenTentacle::RemoveObstruction(), linked with the row's object: a living obstruction (+0x18) is killed; dead or none, it is only let go; the queued strike tick (+0x2c) goes to 0 each time.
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

static unsigned char g_object[64], g_before[64];
static bool OnlyChanged(int from, int to, int from2, int to2)           // no byte outside the two ranges differs from before
{
    for (int i = 0; i < 64; ++i) if (g_object[i] != g_before[i] && !(i >= from && i < to) && !(i >= from2 && i < to2)) return false;
    return true;
}
static void Fill() { memset(g_object, 0x5a, 64); }
static void PutPointer(int at, CBaseObject* item)                       // a live pointer inside the object
{
    static CBaseIntelligentPointer plain; plain.Item = item; memcpy(g_object + at, &plain, 8);
}
static CBaseObject* ItemAt(int at) { return ((CBaseIntelligentPointer*)(g_object + at))->Item; }
static void Start() { memcpy(g_before, g_object, 64); g_log[0] = 0; g_live = 0; }
class CThing { public: void Kill(bool force); };                          // 0x004C9B80
static int g_kills = 0; static void* g_killed = 0; static bool g_force = false;
void CThing::Kill(bool force) { Log('K'); ++g_kills; g_killed = this; g_force = force; }
class CTCKrakenTentacle { public: void RemoveObstruction(); };

static unsigned char g_thing[0x100];                                    // a thing; bit 0 of the byte at +0x91 says that it is dead
static void Run(CBaseObject* obstruction, bool dead)
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x91] = (unsigned char)(dead ? 1 : 0xfe);
    Fill(); PutPointer(0x18, obstruction); Start(); g_kills = 0; g_killed = 0; g_force = false;
    ((CTCKrakenTentacle*)g_object)->RemoveObstruction();
}
static bool Emptied() { long tick; memcpy(&tick, g_object + 0x2c, 4); return ItemAt(0x18) == 0 && tick == 0 && g_live == 0 && OnlyChanged(0x1c, 0x20, 0x2c, 0x30); }

int main()
{
    CBaseObject* thing = (CBaseObject*)g_thing;
    Run(thing, false); CHECK(g_kills == 1 && g_killed == g_thing && g_force && Emptied());
    CHECK(strcmp(g_log, "GGGKCSGSD") == 0);                             // killed first, then let go
    Run(thing, true);  CHECK(g_kills == 0 && Emptied() && strcmp(g_log, "GGCSGSD") == 0);
    Run(0, false);     CHECK(g_kills == 0 && Emptied() && strcmp(g_log, "GCSGSD") == 0);
    puts("007f0810_TEST PASS");
    return 0;
}
