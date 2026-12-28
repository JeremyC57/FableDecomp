// Behaviour test for 0x009415B0, CAIStateGroup_KidPlayHopscotch::Cleanup. It links the row's object, its copy of FindMostRecentMessage (0x0090DEE0) included.
// While the hopscotch board (+0x15) is there and not dead (+0x91 bit 0): a place of the board that is still taken is given free (the index at +0x20), and the first
// message of the manager's list that says "hopscotch playing" (type 0x18) and comes from this kid is taken out. Without a living board nothing happens.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Cleanup@8=?Cleanup@CAIStateGroup_KidPlayHopscotch@@UAEXXZ")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOriginatedByThing@@QBE_NABVCMessageEvent@@@Z=@IsOriginatedByThing@12")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z=@IsOfType@12")
#pragma comment(linker, "/alternatename:?RemoveMessage@CMessageEventManager@@QAEXPBVCMessageEvent@@@Z=@RemoveMessage@12")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?SetActionPointAsFree@CTCUserActionPointBase@@QAEXJ@Z=@SetActionPointAsFree@12")
#pragma comment(linker, "/alternatename:?IsActionPointFree@CTCUserActionPointBase@@QBE_NXZ=@IsActionPointFree@4")

struct Message { Message* Next; Message* Prev; long Type; long Id[2]; };   // the list node; the message starts at +0x08
struct Entry { long Key; void* Component; };
extern "C" void __fastcall Cleanup(void* group, int);

static unsigned char g_group[0x68]; static void* g_brain[8]; static void* g_kid[0x80 / 4]; static void* g_board[0xA0 / 4]; static void* g_world[0x80 / 4];
static Message g_messages[5]; static void* g_manager[2] = { 0, &g_messages[4] };
static int g_points, g_other, g_bad; static bool g_free;
static Entry g_entries[3] = { { 0x2C, &g_other }, { 0x2D, &g_points }, { 0x2E, &g_other } };
static Message* g_removed; static char g_log[16]; static int g_n;
static void Log(char c) { if (g_n < 15) g_log[g_n++] = c; g_log[g_n] = 0; }
extern "C" void* __fastcall GetPItem(void** pointer) { if ((unsigned char*)pointer != g_group + 0x15) g_bad = 1; void* item; std::memcpy(&item, &pointer[1], 4); return item; }
extern "C" bool __fastcall IsOfType(const long* filter, int, const long* message) { return message[0] == *filter; }
extern "C" bool __fastcall IsOriginatedByThing(const long* filter, int, const long* message) { return message[1] == filter[0] && message[2] == filter[1]; }
extern "C" void* __fastcall GetWorld(void* group) { if (group != g_group) g_bad = 1; return g_world; }
extern "C" void __fastcall RemoveMessage(void* manager, int, void* message) { Log('R'); if (manager != g_manager) g_bad = 1; g_removed = (Message*)((char*)message - 8); }
extern "C" bool __fastcall IsActionPointFree(void* points) { Log('?'); if (points != &g_points) g_bad = 1; return g_free; }
extern "C" void __fastcall SetActionPointAsFree(void* points, int, long index) { Log('S'); if (points != &g_points || index != 5) g_bad = 1; }

static bool Run(const char* what, bool there, bool dead, bool isFree, long secondId, int removed, const char* log)
{
    static const long types[4] = { 0x2C, 0x18, 0x18, 0x18 }; long index = 5; void* brain = g_brain; void* board = there ? (void*)g_board : 0;
    Message* head = &g_messages[4]; head->Next = head->Prev = head; int i;
    for (i = 0; i < 4; ++i) { Message* m = &g_messages[i]; m->Type = types[i]; m->Id[0] = 71; m->Id[1] = i == 1 ? 73 : secondId; m->Next = head; m->Prev = head->Prev; head->Prev->Next = m; head->Prev = m; }
    std::memset(g_group, 0xCD, sizeof g_group); std::memcpy(g_group + 4, &brain, 4); std::memcpy(g_group + 0x19, &board, 4); std::memcpy(g_group + 0x20, &index, 4);
    unsigned char before[sizeof g_group]; std::memcpy(before, g_group, sizeof before);
    ((unsigned char*)g_board)[0x91] = dead ? 0x0D : 0x0C; g_free = isFree; g_removed = 0; g_n = 0; g_log[0] = 0;
    Cleanup(g_group, 0);
    bool good = !g_bad && std::strcmp(g_log, log) == 0 && g_removed == (removed < 0 ? 0 : &g_messages[removed]) && std::memcmp(before, g_group, sizeof before) == 0;
    if (!good) std::printf("009415b0_TEST FAIL %s (%s)\n", what, g_log);
    return good;
}

int main()
{
    g_brain[6] = g_kid; g_kid[6] = (void*)71; g_kid[7] = (void*)72; g_world[0x60 / 4] = g_manager;
    g_board[0x24 / 4] = (void*)0x2000; g_board[0x44 / 4] = g_entries; g_board[0x48 / 4] = g_entries + 3; g_board[0x4C / 4] = g_entries + 3;
    if (!Run("place taken", true, false, false, 72, 2, "?SR") || !Run("place free", true, false, true, 72, 2, "?R") || !Run("no message of this kid", true, false, false, 74, -1, "?S")
        || !Run("dead board", true, true, false, 72, -1, "") || !Run("no board", false, false, false, 72, -1, "")) return 1;
    std::printf("009415b0_TEST PASS\n");
    return 0;
}
