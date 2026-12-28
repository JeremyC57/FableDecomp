// Behaviour test for 0x00919A70, CAIStateGroup_BuyFromSeller::GetSellersReply. It links the row's object, its copies of AIAction_WaitForMessageCallback (0x0091A670) and
// FindMostRecentMessage (0x0091A5B0) included.
// One look for an answer (message type 0x10) from the seller aimed at this creature: the message, or 0 when there is none, and then the brain waits a frame.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Ask@12=?GetSellersReply@CAIStateGroup_BuyFromSeller@@AAEPBVCMessageEvent@@PBVCThingCreatureBase@@@Z")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsTargettedAtThing@@QBE_NABVCMessageEvent@@@Z=@IsTargettedAtThing@12")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOriginatedByThing@@QBE_NABVCMessageEvent@@@Z=@IsOriginatedByThing@12")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z=@IsOfType@12")
#pragma comment(linker, "/alternatename:??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z=@TargettedAtThing@12")
#pragma comment(linker, "/alternatename:??0CMessageEventFilter_IsOriginatedByThing@@QAE@ABVCThing@@@Z=@OriginatedByThing@12")
#pragma comment(linker, "/alternatename:?PeekWorld@CAIStateGroupBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?IsStopping@CAIStateGroupBase@@IBE_NXZ=@IsStopping@4")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" const long* __fastcall Ask(void* group, int, const void* seller);

struct Node { Node* Next; Node* Prev; long Message[0x58 / 4]; };   // a node of the manager's list; in the message: Type +0x08, OriginatorUID +0x20, TargetUID +0x28
static Node g_nodes[8]; static void* g_manager[2] = { 0, &g_nodes[7] }; static void* g_world[0x80 / 4]; static bool g_bad, g_stop; static int g_waits;
static void* g_brain[8]; static void* g_group[0x70 / 4]; static void* g_creature[0xA0 / 4]; static void* g_partner[0xA0 / 4];
static void Queue(int at, long type, void* const* from, void* const* to)
{
    Node* head = &g_nodes[7]; Node* n = &g_nodes[at];
    if (at == 0) head->Next = head->Prev = head;
    std::memset(n->Message, 0, sizeof n->Message); n->Message[2] = type; n->Message[8] = (long)from[6]; n->Message[9] = (long)from[7]; n->Message[10] = (long)to[6]; n->Message[11] = (long)to[7];
    n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n;
}
extern "C" bool __fastcall IsOfType(const long* filter, int, const long* message) { return message[2] == *filter; }
extern "C" bool __fastcall IsOriginatedByThing(const long* filter, int, const long* message) { return message[8] == filter[0] && message[9] == filter[1]; }
extern "C" bool __fastcall IsTargettedAtThing(const long* filter, int, const long* message) { return message[10] == filter[0] && message[11] == filter[1]; }
extern "C" void* __fastcall TargettedAtThing(void** filter, int, void* const* thing) { filter[0] = thing[6]; filter[1] = thing[7]; return filter; }
extern "C" void* __fastcall OriginatedByThing(void** filter, int, void* const* thing) { filter[0] = thing[6]; filter[1] = thing[7]; return filter; }
extern "C" void* __fastcall PeekWorld(void* group) { if (group != g_group) g_bad = true; return g_world; }
extern "C" bool __fastcall IsStopping(void* group) { if (group != g_group) g_bad = true; return g_stop; }
static void __fastcall Wait(void* brain) { ++g_waits; if (brain != g_brain) g_bad = true; }
static void Never() { Unexpected(); }
static void* g_brainTable[4] = { (void*)&Never, (void*)&Never, (void*)&Wait, (void*)&Never };

static bool Run(const char* what, bool there, bool stop, int waits)
{
    void* after[0x70 / 4]; std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = g_brain; std::memcpy(after, g_group, sizeof after); g_stop = stop; g_waits = 0;
    Queue(0, 0x10, g_partner, g_partner); Queue(1, 0x10, g_creature, g_creature); Queue(2, 0x30, g_partner, g_creature); if (there) Queue(3, 0x10, g_partner, g_creature); Queue(4, 0x30, g_partner, g_creature);   // only number 3 is right in all three
    const long* got = Ask(g_group, 0, g_partner); bool good = !g_bad && got == (there && !stop ? g_nodes[3].Message : 0) && g_waits == waits && std::memcmp(after, g_group, sizeof after) == 0;
    if (!good) std::printf("00919a70_TEST FAIL %s\n", what);
    return good;
}

int main()
{
    g_brain[0] = g_brainTable; g_brain[6] = g_creature; g_creature[6] = (void*)71; g_creature[7] = (void*)72; g_partner[6] = (void*)81; g_partner[7] = (void*)72; g_world[0x60 / 4] = g_manager;
    if (!Run("the answer is there", true, false, 0)) return 1;
    if (!Run("no answer", false, false, 1)) return 1;
    if (!Run("the group stops", true, true, 0)) return 1;
    std::printf("00919a70_TEST PASS\n");
    return 0;
}
