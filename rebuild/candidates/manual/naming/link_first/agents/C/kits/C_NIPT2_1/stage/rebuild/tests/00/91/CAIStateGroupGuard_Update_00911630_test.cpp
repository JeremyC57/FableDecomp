// Behaviour test for 0x00911630 CAIStateGroup_Guard::Update(), linked with the row's object: the group looks at the loudest sound the creature can detect, then walks to within 2 units of its source, and ends when it is there. The two actions get their own pointer to the source.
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


class CThingAICreature; class CThingGameObject; class CThing;
static char g_creature[4], g_sound[4]; static void* g_heard;
static unsigned char g_brain[0x20], g_group[0x20], g_before[0x20];     // the brain: creature +0x18; the state group: brain +0x04
struct SPointer { void* Table; CBaseIntelligentPointer& Base() { return *(CBaseIntelligentPointer*)this; } void* Item; };   // a pointer passed by value: 8 bytes in the argument area
static long g_look, g_walk; static bool g_there, g_wrong, g_ended;
static void Wrong(int line) { printf("wrong argument, line %d\n", line); g_wrong = true; }
#define WANT(c) do { if (!(c)) Wrong(__LINE__); } while (0)
extern "C" void* __fastcall Loudest(void* self) { Log('L'); WANT(self == g_creature); return g_heard; }
#pragma comment(linker, "/alternatename:?PeekPLoudestDetectableSound@CThingAICreature@@QBEPBVCThingGameObject@@XZ=@Loudest@4")
extern "C" long __fastcall LookAt(void* self, int, long repeat, SPointer thing, long frames, float speed)
{
    Log('A'); WANT(self == g_group && repeat == 1 && thing.Item == g_sound && frames == 17 && speed == 0.0027777f);
    thing.Base().~CBaseIntelligentPointer(); return g_look;             // the called function ends its by-value argument
}
#pragma comment(linker, "/alternatename:?AIAction_LookAtThing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@$$CBVCThing@@@@JM@Z=@LookAt@28")
extern "C" long __fastcall WalkTo(void* self, int, long repeat, SPointer thing, float proximity, bool* arrived, long movement, long a, long b, long c, long d, float e)
{
    Log('W'); WANT(self == g_group && repeat == 1 && thing.Item == g_sound && proximity == 2.0f && !*arrived && movement == 3 && (a & 0xFF) == 1 && (b & 0xFF) == 0 && (c & 0xFF) == 1 && (d & 0xFF) == 1 && e == 0.0f);
    *arrived = g_there; thing.Base().~CBaseIntelligentPointer(); return g_walk;
}
#pragma comment(linker, "/alternatename:?AIAction_MoveToThingProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@$$CBVCThing@@@@MAA_NW4EMovementType@@_N444M@Z=@WalkTo@52")
extern "C" void __fastcall End(void* self) { Log('E'); WANT(self == g_group); g_ended = true; }
#pragma comment(linker, "/alternatename:?Terminate@CAIStateGroupBase@@QAEXXZ=@End@4")
class CAIStateGroup_Guard { public: virtual void Update(); };
static void Dirty() { long below[64]; memset(below, 0x5A, sizeof below); }   // the stack the row gets does not hold 0
static bool Run(void* heard, long look, long walk, bool there, const char* calls, bool ended)
{
    memset(g_group, 0x5A, sizeof g_group); void* brain = g_brain; memcpy(g_group + 4, &brain, 4); void* creature = g_creature; memcpy(g_brain + 0x18, &creature, 4); memcpy(g_before, g_group, sizeof g_group);
    g_heard = heard; g_look = look; g_walk = walk; g_there = there; g_wrong = g_ended = false; g_log[0] = 0; g_live = 0;
    Dirty(); ((CAIStateGroup_Guard*)g_group)->CAIStateGroup_Guard::Update();
    return !g_wrong && g_ended == ended && g_live == 0 && strcmp(g_log, calls) == 0 && memcmp(g_before, g_group, sizeof g_group) == 0;
}
int main()
{
    CHECK(Run(0, 2, 2, false, "LCSGD", false));                                              // nothing heard
    for (long result = 0; result <= 4; ++result)                                             // the action results: 2 = finished
    {
        if (result != 2) CHECK(Run(g_sound, result, 2, true, "LCSGCGSADD", false));             // still looking, or looking failed: no walk
        CHECK(Run(g_sound, 2, result, true, result == 2 ? "LCSGCGSADCGSWDED" : "LCSGCGSADCGSWDD", result == 2));   // the group ends with the walk
    }
    CHECK(Run(g_sound, 2, 2, false, "LCSGCGSADCGSWDED", true));                                  // the flag that the walk writes is not read
    puts("00911630_TEST PASS");
    return 0;
}
