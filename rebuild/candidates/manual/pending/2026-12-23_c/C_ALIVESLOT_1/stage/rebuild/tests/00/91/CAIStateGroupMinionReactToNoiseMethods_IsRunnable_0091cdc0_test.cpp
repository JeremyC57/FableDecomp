// Behaviour test for 0x0091CDC0, CAIStateGroup_MinionReactToNoise::IsRunnable. It links the row's object, its copy of FindMostRecentMessage (0x008D46D0) included.
// More than 120 seconds after FrameOfLastInteraction (+0x24): false, nothing else is asked. A group that investigates already (+0x20): true. Else a thing that was heard
// (perception component, interface 0x34, +0x32) inside the creature's home starts it, unless a "dealing with noise in house" message (type 0x1F) is aimed at the home:
// NoisePosition (+0x14) is taken, the message is sent for two seconds, +0x20 is set and FoundNoiseMaker (+0x21) cleared.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@IsRunnable@8=?IsRunnable@CAIStateGroup_MinionReactToNoise@@UAE_NXZ")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsTargettedAtThing@@QBE_NABVCMessageEvent@@@Z=@IsTargettedAtThing@12")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z=@IsOfType@12")
#pragma comment(linker, "/alternatename:??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z=@TargettedAtThing@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ=@GetPerceivedThing@4")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:?IsPointInside@CThingBuilding@@QBE_NABVC3DVector@@@Z=@IsPointInside@12")
#pragma comment(linker, "/alternatename:?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z=@AddMessage@40")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_ConstantFPS")

extern "C" bool __fastcall IsRunnable(void* group, int);

struct Node { Node* Next; Node* Prev; long Message[0x58 / 4]; };   // a node of the manager's list; in the message: Type +0x08, OriginatorUID +0x20, TargetUID +0x28
static Node g_nodes[6]; static void* g_manager[2] = { 0, &g_nodes[5] }; static void* g_world[0x80 / 4]; static bool g_bad;
static void* g_brain[8]; static void* g_group[0x70 / 4]; static void* g_creature[0x170 / 4];
static void Queue(int at, long type, long low, long high, long fromLow, long fromHigh)
{
    Node* head = &g_nodes[5]; Node* n = &g_nodes[at];
    if (at == 0) head->Next = head->Prev = head;
    std::memset(n->Message, 0, sizeof n->Message); n->Message[2] = type; n->Message[8] = fromLow; n->Message[9] = fromHigh; n->Message[10] = low; n->Message[11] = high;
    n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n;
}
extern "C" bool __fastcall IsOfType(const long* filter, int, const long* message) { return message[2] == *filter; }
extern "C" bool __fastcall IsTargettedAtThing(const long* filter, int, const long* message) { return message[10] == filter[0] && message[11] == filter[1]; }
extern "C" void* __fastcall TargettedAtThing(void** filter, int, void* const* thing) { filter[0] = thing[6]; filter[1] = thing[7]; return filter; }
extern "C" void* __fastcall PeekWorld(void* group) { if (group != g_group) g_bad = true; return g_world; }
struct Entry { long Key; void* Component; };
extern "C" long ConstantFPS = 30;
static unsigned char g_perceive[0x40]; static int g_other; static Entry g_entries[3] = { { 0x33, &g_other }, { 0x34, g_perceive }, { 0x35, &g_other } };
static long g_frame; static void* g_home[16]; static void* g_noise; static float g_noisePos[3] = { 1.5f, -2.5f, 3.5f }; static bool g_inside; static int g_sent;
extern "C" long __fastcall GetFrame() { return g_frame; }
extern "C" void* __fastcall GetPItem(void** pointer) { if (pointer != g_creature + 0x168 / 4) g_bad = true; return pointer[1]; }
extern "C" void* __fastcall GetPerceivedThing(void* perceive) { if (perceive != g_perceive) g_bad = true; return g_noise; }
extern "C" const float* __fastcall GetPos(void* thing) { if (thing != &g_noise) g_bad = true; return g_noisePos; }
extern "C" bool __fastcall IsPointInside(void* home, int, const float* pos) { if (home != g_home || std::memcmp(pos, g_noisePos, 12) != 0) g_bad = true; return g_inside; }
extern "C" void* __fastcall AddMessage(void* manager, int, long type, unsigned long life, const float* pos, void* from, void* to, float sight, float hearing, long extra)
{
    ++g_sent; if (manager != g_manager || type != 0x1F || life != 60 || std::memcmp(pos, g_noisePos, 12) != 0 || from != g_creature || to != g_home || sight != 0 || hearing != 0 || extra != 0) g_bad = true;
    return 0;
}

static bool Run(const char* what, long frame, bool investigates, bool noise, bool home, bool aimed, bool heard, bool inside, bool starts, bool want)
{
    void* after[0x70 / 4]; long last = 1000;
    std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = g_brain; g_group[9] = (void*)last; ((unsigned char*)g_group)[0x20] = investigates; std::memcpy(after, g_group, sizeof after);
    if (starts) { std::memcpy(after + 5, g_noisePos, 12); ((unsigned char*)after)[0x20] = 1; ((unsigned char*)after)[0x21] = 0; }
    Queue(0, 0x1F, 81, 83, 81, 82); Queue(1, 0x1E, 81, 82, 0, 0); Queue(2, 0x1F, 71, 72, 81, 82); if (aimed) Queue(3, 0x1F, 81, 82, 5, 5);   // only the last one is this kind of message aimed at the home
    g_frame = frame; g_noise = noise ? &g_noise : 0; g_creature[0x16C / 4] = home ? g_home : 0; std::memset(g_perceive, 0xCD, sizeof g_perceive); g_perceive[0x32] = heard; g_inside = inside; g_sent = 0;
    bool got = IsRunnable(g_group, 0), good = !g_bad && got == want && g_sent == (starts ? 1 : 0) && std::memcmp(after, g_group, sizeof after) == 0;
    if (!good) std::printf("0091cdc0_TEST FAIL %s\n", what);
    return good;
}

int main()
{
    g_brain[6] = g_creature; g_creature[6] = (void*)71; g_creature[7] = (void*)72; g_home[6] = (void*)81; g_home[7] = (void*)82; g_world[0x60 / 4] = g_manager;
    g_creature[0x24 / 4] = (void*)0x100000; g_creature[0x44 / 4] = g_entries; g_creature[0x48 / 4] = g_creature[0x4C / 4] = g_entries + 3;
    if (!Run("a noise at home", 1000, false, true, true, false, true, true, true, true) || !Run("the last frame of the two minutes", 4600, false, true, true, false, true, true, true, true)
        || !Run("too late", 4601, false, true, true, false, true, true, false, false) || !Run("too late, investigates", 4601, true, true, true, false, true, true, false, false)
        || !Run("investigates", 1000, true, true, true, false, true, true, false, true) || !Run("no noise", 1000, false, false, true, false, true, true, false, false)
        || !Run("no home", 1000, false, true, false, false, true, true, false, false) || !Run("known already", 1000, false, true, true, true, true, true, false, false)
        || !Run("not heard", 1000, false, true, true, false, false, true, false, false) || !Run("outside", 1000, false, true, true, false, true, false, false, false)) return 1;
    std::printf("0091cdc0_TEST PASS\n");
    return 0;
}
