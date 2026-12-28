// Behaviour test for 0x00922600, CAIStateGroup_Drunk::IsRunnable. It links the row's object, its copy of FindMostRecentMessage (0x008D46D0) included.
// The group can start when no player interaction (message type 0x14) is aimed at the creature, the brain runs no state group, and the creature has a drunkenness
// component (interface 0xC3) that says drunk (+0x0C). A message from the creature, or one of the same type for another thing, does not count. The group is not written.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@IsRunnable@8=?IsRunnable@CAIStateGroup_Drunk@@UAE_NXZ")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsTargettedAtThing@@QBE_NABVCMessageEvent@@@Z=@IsTargettedAtThing@12")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z=@IsOfType@12")
#pragma comment(linker, "/alternatename:??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z=@TargettedAtThing@12")
#pragma comment(linker, "/alternatename:?PeekWorld@CAIStateGroupBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?PeekCurrentStateGroupName@CAIBrain@@QBEPBVCCharString@@XZ=@PeekName@4")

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
static unsigned char g_drunk[0x10], g_other[0x10]; static Entry g_entries[3] = { { 0xC2, g_other }, { 0xC3, g_drunk }, { 0xC4, g_other } };
static void* g_name; extern "C" void* __fastcall PeekName(void* brain) { if (brain != g_brain) g_bad = true; return g_name; }
static bool Run(const char* what, bool aimed, bool named, bool there, bool drunk, bool want)
{
    void* before[0x70 / 4]; std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = g_brain; std::memcpy(before, g_group, sizeof before); std::memset(g_drunk, 0xCD, sizeof g_drunk); g_drunk[0xC] = drunk;
    Queue(0, 0x14, 71, 73, 71, 72); Queue(1, 0x15, 71, 72, 0, 0); Queue(2, 0x14, 70, 72, 71, 72); if (aimed) Queue(3, 0x14, 71, 72, 5, 5);   // only the last one is a player interaction aimed at this creature
    g_name = named ? g_other : 0; g_creature[0x38 / 4] = (void*)(there ? 8 : 0xFFFFFFF7);
    bool got = IsRunnable(g_group, 0), good = !g_bad && got == want && std::memcmp(before, g_group, sizeof before) == 0;
    if (!good) std::printf("00922600_TEST FAIL %s\n", what);
    return good;
}

int main()
{
    g_brain[6] = g_creature; g_creature[6] = (void*)71; g_creature[7] = (void*)72; g_world[0x60 / 4] = g_manager;
    g_creature[0x44 / 4] = g_entries; g_creature[0x48 / 4] = g_creature[0x4C / 4] = g_entries + 3;
    if (!Run("drunk", false, false, true, true, true) || !Run("sober", false, false, true, false, false) || !Run("message", true, false, true, true, false)
        || !Run("another group runs", false, true, true, true, false) || !Run("no component", false, false, false, true, false)) return 1;
    std::printf("00922600_TEST PASS\n");
    return 0;
}
