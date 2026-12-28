// Behaviour test for 0x009683A0, CAIStateGroup_TavernKeeper::GetPaymentRequest. It links the row's object, its copies of AIAction_WaitForMessageCallback (0x00969760)
// and FindMostRecentMessage (0x008D46D0) included.
// One look for a payment request (message type 0x30) aimed at the tavern keeper. Found: PaymentRequestMessage (+0x64) is that message, PPayee (+0x2C) its sender when that is
// an AI creature (all five low bits of the type flags +0x6C) and nobody otherwise, JugSlot (+0x5C) its extra data; true. Not found: the brain waits a frame; false.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@GetPaymentRequest@8=?GetPaymentRequest@CAIStateGroup_TavernKeeper@@QAE_NXZ")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsTargettedAtThing@@QBE_NABVCMessageEvent@@@Z=@IsTargettedAtThing@12")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z=@IsOfType@12")
#pragma comment(linker, "/alternatename:??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z=@TargettedAtThing@12")
#pragma comment(linker, "/alternatename:?PeekWorld@CAIStateGroupBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:?IsStopping@CAIStateGroupBase@@IBE_NXZ=@IsStopping@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerCtor@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDtor@4")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" bool __fastcall GetPaymentRequest(void* group, int);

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
static bool g_stop; static int g_waits, g_made, g_gone; static void* g_sender[0x80 / 4];
extern "C" bool __fastcall IsStopping(void* group) { if (group != g_group) g_bad = true; return g_stop; }
extern "C" void* __fastcall GetPItem(void** pointer) { return pointer[1]; }
extern "C" void __fastcall SetPItem(void** pointer, int, void* item) { pointer[1] = item; }
extern "C" void* __fastcall PointerCtor(void** pointer) { ++g_made; pointer[1] = 0; return pointer; }
extern "C" void __fastcall PointerDtor(void** pointer) { ++g_gone; pointer[1] = (void*)0xDDDDDDDD; }
static void __fastcall Wait(void* brain) { ++g_waits; if (brain != g_brain) g_bad = true; }
static void Never() { Unexpected(); }
static void* g_brainTable[4] = { (void*)&Never, (void*)&Never, (void*)&Wait, (void*)&Never };

static bool Run(const char* what, bool stop, bool aimed, bool sender, unsigned long flags, bool payee, int waits, bool want)
{
    void* after[0x70 / 4]; std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = g_brain; std::memcpy(after, g_group, sizeof after);
    Queue(0, 0x30, 71, 73, 71, 72); Queue(1, 0x2F, 71, 72, 0, 0); if (aimed) Queue(2, 0x30, 71, 72, 5, 5);   // only the last one is a payment request aimed at this creature
    g_nodes[2].Message[15] = 7; g_nodes[2].Message[19] = (long)(sender ? g_sender : 0); g_sender[0x6C / 4] = (void*)flags; g_stop = stop; g_waits = g_made = g_gone = 0;
    if (want) { after[12] = payee ? g_sender : 0; after[23] = (void*)7; after[25] = g_nodes[2].Message; } else if (!stop) after[25] = 0;
    bool got = GetPaymentRequest(g_group, 0), good = !g_bad && got == want && g_waits == waits && g_made == g_gone && std::memcmp(after, g_group, sizeof after) == 0;
    if (!good) std::printf("009683a0_TEST FAIL %s\n", what);
    return good;
}

int main()
{
    g_brain[0] = g_brainTable; g_brain[6] = g_creature; g_creature[6] = (void*)71; g_creature[7] = (void*)72; g_world[0x60 / 4] = g_manager;
    if (!Run("a request", false, true, true, 0xFF, true, 0, true) || !Run("the sender is no AI creature", false, true, true, 0x0F, false, 0, true) || !Run("no sender", false, true, false, 0xFF, false, 0, true)
        || !Run("no request", false, false, true, 0xFF, false, 1, false) || !Run("the group stops", true, true, true, 0xFF, false, 0, false)) return 1;
    std::printf("009683a0_TEST PASS\n");
    return 0;
}
