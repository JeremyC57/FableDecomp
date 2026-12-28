// Behaviour test for 0x00947E20, CAIStateGroup_GoToPub::GetPaymentRequestReplyMessage. It links the row's object, its copies of AIAction_WaitForMessageCallback (0x0091A670) and
// FindMostRecentMessage (0x0091A5B0) included.
// One look for a payment request (message type 0x30) from the barman (PBarman, +0x2C) aimed at this creature. Found: it is taken out of the manager, true. Not found: the brain waits a frame, false.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Ask@4=?GetPaymentRequestReplyMessage@CAIStateGroup_GoToPub@@IAE_NXZ")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsTargettedAtThing@@QBE_NABVCMessageEvent@@@Z=@IsTargettedAtThing@12")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOriginatedByThing@@QBE_NABVCMessageEvent@@@Z=@IsOriginatedByThing@12")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z=@IsOfType@12")
#pragma comment(linker, "/alternatename:??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z=@TargettedAtThing@12")
#pragma comment(linker, "/alternatename:??0CMessageEventFilter_IsOriginatedByThing@@QAE@ABVCThing@@@Z=@OriginatedByThing@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:?RemoveMessage@CMessageEventManager@@QAEXPBVCMessageEvent@@@Z=@RemoveMessage@12")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?PeekWorld@CAIStateGroupBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?IsStopping@CAIStateGroupBase@@IBE_NXZ=@IsStopping@4")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" bool __fastcall Ask(void* group);

struct Node { Node* Next; Node* Prev; long Message[0x58 / 4]; };   // a node of the manager's list; in the message: Type +0x08, OriginatorUID +0x20, TargetUID +0x28
static Node g_nodes[8]; static void* g_manager[2] = { 0, &g_nodes[7] }; static void* g_world[0x80 / 4]; static bool g_bad, g_stop; static int g_waits;
static void* g_brain[8]; static void* g_group[0x70 / 4]; static void* g_creature[0xA0 / 4]; static void* g_partner[0xA0 / 4]; static int g_removed; static const long* g_message;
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
extern "C" void* __fastcall GetPItem(void** pointer) { if (pointer != g_group + 11) g_bad = true; return pointer[1]; }
extern "C" void* __fastcall GetWorld(void* group) { if (group != g_group) g_bad = true; return g_world; }
extern "C" void __fastcall RemoveMessage(void* manager, int, const long* message) { ++g_removed; g_message = message; if (manager != g_manager) g_bad = true; }
extern "C" void* __fastcall PeekWorld(void* group) { if (group != g_group) g_bad = true; return g_world; }
extern "C" bool __fastcall IsStopping(void* group) { if (group != g_group) g_bad = true; return g_stop; }
static void __fastcall Wait(void* brain) { ++g_waits; if (brain != g_brain) g_bad = true; }
static void Never() { Unexpected(); }
static void* g_brainTable[4] = { (void*)&Never, (void*)&Never, (void*)&Wait, (void*)&Never };

static bool Run(const char* what, void* partner, bool there, bool stop, int waits, bool want)
{
    void* after[0x70 / 4]; std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = g_brain; g_group[12] = partner; std::memcpy(after, g_group, sizeof after); g_stop = stop; g_waits = g_removed = 0; g_message = 0;
    Queue(0, 0x30, g_partner, g_partner); Queue(1, 0x30, g_creature, g_creature); Queue(2, 0x31, g_partner, g_creature); if (there) Queue(3, 0x30, g_partner, g_creature); Queue(4, 0x31, g_partner, g_creature);   // only number 3 is right in all three
    bool got = Ask(g_group), good = !g_bad && got == want && g_waits == waits && g_removed == (want ? 1 : 0) && g_message == (want ? g_nodes[3].Message : 0) && std::memcmp(after, g_group, sizeof after) == 0;
    if (!good) std::printf("00947e20_TEST FAIL %s\n", what);
    return good;
}

int main()
{
    g_brain[0] = g_brainTable; g_brain[6] = g_creature; g_creature[6] = (void*)71; g_creature[7] = (void*)72; g_partner[6] = (void*)81; g_partner[7] = (void*)72; g_world[0x60 / 4] = g_manager;
    if (!Run("the message is there", g_partner, true, false, 0, true)) return 1;
    if (!Run("no such message", g_partner, false, false, 1, false)) return 1;
    if (!Run("the group stops", g_partner, true, true, 0, false)) return 1;
    std::printf("00947e20_TEST PASS\n");
    return 0;
}
