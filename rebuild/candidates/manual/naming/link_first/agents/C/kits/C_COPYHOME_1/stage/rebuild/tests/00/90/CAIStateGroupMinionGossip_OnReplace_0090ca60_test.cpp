// Behaviour test for 0x0090CA60, CAIStateGroup_MinionGossip::OnReplace. It links the row's object, its copy of FindMostRecentMessage (0x0090DEE0) included.
// The first message of the manager's list that asks for a gossip (type 0x2C) and comes from this creature is taken out, no other one; then the creature's
// gossip partner (CTCGossip +0x0C) is set to null, mode 0x1B is ended and the present frame goes to +0x14. Nothing else in the state group is written.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@OnReplace@8=?OnReplace@CAIStateGroup_MinionGossip@@MAEXXZ")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDestructor@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOriginatedByThing@@QBE_NABVCMessageEvent@@@Z=@IsOriginatedByThing@12")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z=@IsOfType@12")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerConstructor@4")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:?RemoveMode@CTCCreatureModeManager@@QAEXK@Z=@RemoveMode@12")
#pragma comment(linker, "/alternatename:?RemoveMessage@CMessageEventManager@@QAEXPBVCMessageEvent@@@Z=@RemoveMessage@12")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:??0CMessageEventFilter_IsOriginatedByThing@@QAE@ABVCThing@@@Z=@FilterConstructor@12")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Pointer { void* Table; void* Item; };
struct Message { Message* Next; Message* Prev; long Type; void* From; };   // the list node; the message starts at +0x08
struct Entry { long Key; void* Component; };
extern "C" void __fastcall OnReplace(void* group, int);

static void* g_group[0x40 / 4]; static void* g_brain[8]; static void* g_creature[0x80 / 4]; static void* g_world[0x80 / 4];
static Message g_messages[5]; static void* g_manager[2] = { 0, &g_messages[4] };
static void* g_gossip[8]; static int g_modes, g_bad, g_temporaries, g_other;
static Entry g_entries[5];
static Message* g_removed; static char g_log[16]; static int g_n;
static void Log(char c) { if (g_n < 15) g_log[g_n++] = c; g_log[g_n] = 0; }
extern "C" void* __fastcall PointerConstructor(Pointer* p) { ++g_temporaries; p->Item = &g_other; return p; }
extern "C" void __fastcall PointerDestructor(Pointer*) { --g_temporaries; }
extern "C" void* __fastcall GetPItem(Pointer* p) { return p->Item; }
extern "C" void __fastcall SetPItem(Pointer* p, int, void* item) { p->Item = item; if ((void*)p == &g_gossip[3]) Log('G'); }
extern "C" void* __fastcall FilterConstructor(void** filter, int, void* thing) { if (thing != g_creature) g_bad = 1; filter[0] = filter[1] = thing; return filter; }
extern "C" bool __fastcall IsOfType(const long* filter, int, const long* message) { return message[0] == *filter; }
extern "C" bool __fastcall IsOriginatedByThing(void* const* filter, int, void* const* message) { return message[1] == filter[0]; }
extern "C" void* __fastcall GetWorld(void* group) { if (group != g_group) g_bad = 1; return g_world; }
extern "C" void __fastcall RemoveMessage(void* manager, int, void* message) { Log('R'); if (manager != g_manager) g_bad = 1; g_removed = (Message*)((char*)message - 8); }
extern "C" void __fastcall RemoveMode(void* modes, int, unsigned long mode) { Log('M'); if (modes != &g_modes || mode != 0x1B) g_bad = 1; }
extern "C" long __fastcall GetFrame() { Log('F'); return 4711; }

static bool Run(const char* what, const long* types, const int* mine, int count, int removed, const char* log)
{
    Message* head = &g_messages[4]; head->Next = head->Prev = head; int i;
    for (i = 0; i < count; ++i) { Message* m = &g_messages[i]; m->Type = types[i]; m->From = mine[i] ? (void*)g_creature : (void*)&g_other; m->Next = head; m->Prev = head->Prev; head->Prev->Next = m; head->Prev = m; }
    std::memset(g_group, 0xCD, sizeof g_group); std::memset(g_gossip, 0xCD, sizeof g_gossip); g_group[1] = g_brain; g_removed = 0; g_n = 0; g_log[0] = 0; g_temporaries = 0;
    OnReplace(g_group, 0);
    bool good = !g_bad && g_temporaries == 0 && std::strcmp(g_log, log) == 0 && g_removed == (removed < 0 ? 0 : &g_messages[removed]) && g_gossip[4] == 0;
    for (i = 0; i < 0x40 / 4; ++i) good = good && g_group[i] == (i == 1 ? (void*)g_brain : i == 5 ? (void*)4711 : (void*)0xCDCDCDCD);
    if (!good) std::printf("0090ca60_TEST FAIL %s (%s)\n", what, g_log);
    return good;
}

int main()
{
    g_brain[6] = g_creature; g_world[0x60 / 4] = g_manager;
    ((unsigned char*)g_creature)[0x38] = 2; g_creature[0x24 / 4] = (void*)0x20000;                 // CTCGossip 0xC1, CTCCreatureModeManager 0x31
    static const Entry entries[5] = { { 3, &g_other }, { 0x31, &g_modes }, { 0x40, &g_other }, { 0xC1, g_gossip }, { 0xC2, &g_other } };
    std::memcpy(g_entries, entries, sizeof entries); g_creature[0x44 / 4] = g_entries; g_creature[0x48 / 4] = g_entries + 5; g_creature[0x4C / 4] = g_entries + 5;
    static const long types[4] = { 0x18, 0x2C, 0x2C, 0x2C }; static const int mine[4] = { 1, 0, 1, 1 };
    static const long others[2] = { 0x2B, 0x2C }; static const int notMine[2] = { 1, 0 };
    if (!Run("third message", types, mine, 4, 2, "RGMF") || !Run("no message of this kind", others, notMine, 2, -1, "GMF") || !Run("no message", 0, 0, 0, -1, "GMF")) return 1;
    std::printf("0090ca60_TEST PASS\n");
    return 0;
}
