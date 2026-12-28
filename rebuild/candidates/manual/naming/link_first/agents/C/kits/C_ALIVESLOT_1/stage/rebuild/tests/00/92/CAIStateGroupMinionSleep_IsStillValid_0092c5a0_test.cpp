// Behaviour test for 0x0092C5A0, CAIStateGroup_MinionSleep::IsStillValid. It links the row's object, its copy of FindMostRecentMessage (0x008D46D0) included.
// False when the creature has a village and an attack (message type 4) is aimed at it, when it sleeps in a bed (mode 13) more than 0.1 from BedPos (+0x3C, height not
// counted), when it died (event 6) or was hit (event 1), and when the bed (+0x14) is gone or dead (+0x91 bit 0). Otherwise true. The group is not written.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@IsStillValid@8=?IsStillValid@CAIStateGroup_MinionSleep@@UBE_NXZ")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsTargettedAtThing@@QBE_NABVCMessageEvent@@@Z=@IsTargettedAtThing@12")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z=@IsOfType@12")
#pragma comment(linker, "/alternatename:??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z=@TargettedAtThing@12")
#pragma comment(linker, "/alternatename:?PeekWorld@CAIStateGroupBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:?HasEventOfType@CTCEntityEvents@@QBE_NW4EEventType@NEntityEvents@@@Z=@HasEventOfType@12")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ=@GetCurrentMode@4")
#pragma comment(linker, "/alternatename:?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ=@GetPVillage@4")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" bool __fastcall IsStillValid(const void* group, int);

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
static int g_member, g_modes, g_events, g_other;
static Entry g_entries[7] = { { 0x22, &g_other }, { 0x23, &g_member }, { 0x24, &g_other }, { 0x31, &g_modes }, { 0x32, &g_other }, { 0x42, &g_events }, { 0x43, &g_other } };
static unsigned char g_bed[0xA0]; static bool g_village, g_far; static long g_mode, g_event; static float g_pos[3];
extern "C" void* __fastcall GetPVillage(void* member) { if (member != &g_member) g_bad = true; return g_village ? &g_other : 0; }
static unsigned long __fastcall GetType(void*) { return g_mode; }
static void Never() { Unexpected(); }
static void* g_modeTable[8] = { (void*)&Never, (void*)&GetType, (void*)&Never, (void*)&Never, (void*)&Never, (void*)&Never, (void*)&Never, (void*)&Never }; static void* g_modeObject[2] = { g_modeTable, 0 };
extern "C" void* __fastcall GetCurrentMode(void* modes) { if (modes != &g_modes) g_bad = true; return g_modeObject; }
extern "C" const float* __fastcall GetPos(void* thing) { if (thing != g_creature) g_bad = true; return g_pos; }
extern "C" bool __fastcall HasEventOfType(void* events, int, long type) { if (events != &g_events || (type != 1 && type != 6)) g_bad = true; return type == g_event; }
extern "C" void* __fastcall GetPItem(void** pointer) { if (pointer != g_group + 5) g_bad = true; return pointer[1]; }

static bool Run(const char* what, bool aimed, bool village, long mode, float dx, float dy, long event, int bed, bool want)
{
    void* before[0x70 / 4]; float place[3] = { 10.0f, 20.0f, 30.0f };
    std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = g_brain; g_group[6] = bed ? g_bed : 0; std::memcpy(g_group + 15, place, sizeof place); std::memcpy(before, g_group, sizeof before);
    Queue(0, 4, 71, 73, 71, 72); Queue(1, 5, 71, 72, 0, 0); if (aimed) Queue(2, 4, 71, 72, 5, 5);   // only the last one is an attack aimed at this creature
    g_bed[0x91] = bed == 2 ? 0x0D : 0x0C; g_village = village; g_mode = mode; g_event = event; g_pos[0] = 10.0f + dx; g_pos[1] = 20.0f + dy; g_pos[2] = 99.0f;
    bool got = IsStillValid(g_group, 0), good = !g_bad && got == want && std::memcmp(before, g_group, sizeof before) == 0;
    if (!good) std::printf("0092c5a0_TEST FAIL %s\n", what);
    return good;
}

int main()
{
    g_brain[6] = g_creature; g_creature[6] = (void*)71; g_creature[7] = (void*)72; g_world[0x60 / 4] = g_manager;
    g_creature[0x24 / 4] = (void*)0x20008; g_creature[0x28 / 4] = (void*)4; g_creature[0x44 / 4] = g_entries; g_creature[0x48 / 4] = g_creature[0x4C / 4] = g_entries + 7;
    if (!Run("asleep at the bed", false, true, 13, 0.0625f, 0.0625f, 0, 1, true) || !Run("attack", true, true, 13, 0, 0, 0, 1, false) || !Run("attack, no village", true, false, 13, 0, 0, 0, 1, true)
        || !Run("off the bed in x", false, true, 13, 0.125f, 0, 0, 1, false) || !Run("off the bed in y", false, true, 13, 0, -0.125f, 0, 1, false) || !Run("off the bed in both", false, true, 13, 0.09375f, 0.09375f, 0, 1, false)
        || !Run("far, not in bed", false, true, 12, 50, 50, 0, 1, true) || !Run("died", false, true, 13, 0, 0, 6, 1, false) || !Run("hit", false, true, 13, 0, 0, 1, 1, false)
        || !Run("no bed", false, true, 13, 0, 0, 0, 0, false) || !Run("dead bed", false, true, 13, 0, 0, 0, 2, false)) return 1;
    std::printf("0092c5a0_TEST PASS\n");
    return 0;
}
