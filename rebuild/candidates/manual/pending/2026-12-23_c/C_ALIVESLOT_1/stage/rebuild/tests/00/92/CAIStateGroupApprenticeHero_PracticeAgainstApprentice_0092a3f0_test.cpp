// Behaviour test for 0x0092A3F0, CAIStateGroup_ApprenticeHero::PracticeAgainstApprentice. It links the row's object, its copy of FindMostRecentMessage (0x0091A5B0) included.
// No marker: true at once. No way to it: false. Two apprentices meet over the two static pointers: the first one waits until the second one stands there, at most 40 seconds, and
// clears both; the second one enters itself and draws the interaction and the number of rounds (10 to 19). Then the sword is made, and for every round the interaction is asked
// until it is over; half way the two change parts. A practice message (type 0x2F) from the partner aimed at this creature ends it well; a failed round or a stop sends one.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Practice@4=?PracticeAgainstApprentice@CAIStateGroup_ApprenticeHero@@IAE_NXZ")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsTargettedAtThing@@QBE_NABVCMessageEvent@@@Z=@IsTargettedAtThing@12")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOriginatedByThing@@QBE_NABVCMessageEvent@@@Z=@IsOriginatedByThing@12")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z=@IsOfType@12")
#pragma comment(linker, "/alternatename:??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z=@TargettedAtThing@12")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_ConstantFPS")
#pragma comment(linker, "/alternatename:?PracticeOpponent1@CAIStateGroup_ApprenticeHero@@1PAVCThingAICreature@@A=_g_first")
#pragma comment(linker, "/alternatename:?PracticeOpponent2@CAIStateGroup_ApprenticeHero@@1PAVCThingAICreature@@A=_g_second")
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Turn@4")
#pragma comment(linker, "/alternatename:?GFFloatRandom@@YIMMPAK@Z=@FloatRandom@8")
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ=@GetSeed@4")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerCtor@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDtor@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@StringAssign@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=@StringAssignText@12")
#pragma comment(linker, "/alternatename:?GetObjectWithScriptName@CAIStateGroup_ApprenticeHero@@IAEPAVCThingGameObject@@ABVCCharString@@@Z=@GetObjectWithScriptName@12")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z=@MoveTo@60")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:?IsStopping@CAIStateGroupBase@@IBE_NXZ=@IsStopping@4")
#pragma comment(linker, "/alternatename:?Terminate@CAIStateGroupBase@@QAEXXZ=@Terminate@4")
#pragma comment(linker, "/alternatename:?AIAction_DoNothing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ=@DoNothing@4")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z=@AddMessage@40")
#pragma comment(linker, "/alternatename:?CreateItem@CAIStateGroupBase@@IAEXABVCCharString@@0@Z=@CreateItem@16")
#pragma comment(linker, "/alternatename:?DestroyItem@CAIStateGroupBase@@IAEXABVCCharString@@@Z=@DestroyItem@12")
#pragma comment(linker, "/alternatename:?AIAction_InteractWith@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@VCThingAICreature@@@@VCCharString@@H_N@Z=@InteractWith@32")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" bool __fastcall Practice(void* group);

struct Node { Node* Next; Node* Prev; long Message[0x58 / 4]; };   // a node of the manager's list; in the message: Type +0x08, OriginatorUID +0x20, TargetUID +0x28
static Node g_nodes[6]; static void* g_manager[2] = { 0, &g_nodes[5] }; static void* g_world[0x80 / 4]; static bool g_bad;
static void* g_brain[8]; static unsigned long g_group[0x30 / 4]; static void* g_self[16]; static void* g_other[16]; static void* g_third[16]; static float g_marker[3] = { 1.0f, 2.0f, 3.0f };
static void Queue(int at, long type, long low, long high, long fromLow, long fromHigh)
{
    Node* head = &g_nodes[5]; Node* n = &g_nodes[at];
    if (at == 0) head->Next = head->Prev = head;
    std::memset(n->Message, 0, sizeof n->Message); n->Message[2] = type; n->Message[8] = fromLow; n->Message[9] = fromHigh; n->Message[10] = low; n->Message[11] = high;
    n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n;
}
extern "C" bool __fastcall IsOfType(const long* filter, int, const long* message) { return message[2] == *filter; }
extern "C" bool __fastcall IsOriginatedByThing(const long* filter, int, const long* message) { return message[8] == filter[0] && message[9] == filter[1]; }
extern "C" bool __fastcall IsTargettedAtThing(const long* filter, int, const long* message) { return message[10] == filter[0] && message[11] == filter[1]; }
extern "C" void* __fastcall TargettedAtThing(void** filter, int, void* const* thing) { filter[0] = thing[6]; filter[1] = thing[7]; return filter; }

// The scene: who comes when, what the partner does. The log has one letter for each call
extern "C" { long ConstantFPS = 2; void* g_first = 0; void* g_second = 0; }
static char g_log[120]; static int g_n; static void Log(char c) { if (g_n < 119) g_log[g_n++] = c; g_log[g_n] = 0; }
static void Check(bool good) { if (!good) g_bad = true; }
static bool Is(const char* const* string, const char* text) { return std::strcmp(*string, text) == 0; }
static int g_strings, g_pointers, g_stopAt, g_asked, g_idles, g_comesAt, g_goesAt, g_step, g_fights, g_blockAt, g_again, g_eventAt, g_draws;
static bool g_hasMarker, g_way, g_over, g_static, g_waiting;   // g_waiting: the first one stands in the first pointer
 static long g_frame, g_style, g_rounds; static unsigned long g_seed;

extern "C" const char** __fastcall StringConstructor(const char** s, int, const char* text, long length) { ++g_strings; Check(length == -1); *s = text; return s; }
extern "C" const char** __fastcall StringCopy(const char** s, int, const char* const* other) { ++g_strings; *s = *other; return s; }
extern "C" void __fastcall StringDestructor(const char** s) { --g_strings; *s = "gone"; }
extern "C" const char** __fastcall StringAssign(const char** s, int, const char* const* other) { *s = *other; return s; }
extern "C" const char** __fastcall StringAssignText(const char** s, int, const char* text) { *s = text; return s; }
extern "C" void* __fastcall PointerCtor(void** pointer) { ++g_pointers; pointer[1] = 0; return pointer; }
extern "C" void __fastcall PointerDtor(void**) { Unexpected(); }                                                      // only the interaction destroys the pointer it gets, and that is the stub
extern "C" void __fastcall SetPItem(void** pointer, int, void* item) { pointer[1] = item; }
extern "C" void* __fastcall GetObjectWithScriptName(void* group, int, const char* const* name) { Log('L'); Check(group == g_group && Is(name, "MeleePractice")); return g_hasMarker ? g_marker : 0; }
extern "C" const float* __fastcall GetPos(void* thing) { Check(thing == g_marker); return g_marker; }
extern "C" unsigned long* __fastcall GetSeed(void* group) { Check(group == g_group); return &g_seed; }
extern "C" float __fastcall FloatRandom(float limit, unsigned long* seed) { Check(limit == 15.0f && seed == &g_seed); return 6.5f; }
extern "C" long __fastcall Turn(unsigned long value) { Check(value == g_seed); return ++g_draws == 1 ? g_style : g_rounds; }   // the caller has moved the seed on
extern "C" int __fastcall MoveTo(void* group, int, int repeat, float x, float y, float z, float distance, bool* reached, int movement, int a, int b, int c, const void* avoid, int d, float speed)
{
    Log('M'); Check(group == g_group && repeat == 1 && x == 1.0f && y == 2.0f && z == 3.0f && distance == 11.5f && movement == 3 && (a & 255) == 1 && (b & 255) == 0 && (c & 255) == 1 && !avoid && (d & 255) == 1 && speed == 0);
    *reached = true; return g_way ? 2 : 3;
}
extern "C" long __fastcall GetFrame() { return g_frame; }
extern "C" bool __fastcall IsStopping(void* group) { Log('?'); Check(group == g_group); ++g_asked; return (g_stopAt && g_asked >= g_stopAt) || g_over; }
extern "C" void __fastcall Terminate(void* group) { Log('T'); Check(group == g_group); g_over = true; }
extern "C" int __fastcall DoNothing(void* group)
{
    Log('z'); Check(group == g_group && (!g_waiting || g_first == g_self)); ++g_idles; g_frame += g_step;
    if (g_idles == g_comesAt) g_second = g_other;
    if (g_idles == g_goesAt) g_second = 0;
    return 2;
}
extern "C" void* __fastcall GetWorld(void* group) { Check(group == g_group); return g_world; }
extern "C" void* __fastcall AddMessage(void* manager, int, long type, unsigned long life, const float* pos, void* from, void* to, float sight, float hearing, long extra)
{
    Log('A'); Check(manager == g_manager && type == 0x2F && life == 1000 && pos[0] == 0 && pos[1] == 0 && pos[2] == 0 && from == g_self && to == g_other && sight == 0 && hearing == 0 && extra == 0); return 0;
}
static bool Critical() { return ((unsigned char*)g_group)[0x2D] == 1; }
extern "C" void __fastcall CreateItem(void* group, int, const char* const* object, const char* const* slot)
{
    Log('C'); g_static = true; Check(group == g_group && Critical() && Is(object, "OBJECT_IRON_LONGSWORD") && Is(slot, "CARRY_SLOT_RIGHT_HAND"));
}
extern "C" void __fastcall DestroyItem(void* group, int, const char* const* slot) { Log('D'); Check(group == g_group && Critical() && Is(slot, "CARRY_SLOT_RIGHT_HAND")); }
extern "C" int __fastcall InteractWith(void* group, int, int repeat, void* table, void* thing, const char* name, int frames, int submissive)   // the pointer (class table and thing) and the name come by value and are destroyed here
{
    Log((submissive & 255) ? 'I' : 'i'); --g_pointers; --g_strings;
    Check(group == g_group && Critical() && repeat == 2 && table != 0 && thing == g_other && frames == 30 && std::strcmp(name, (const char*)g_group[9]) == 0);
    ++g_fights; if (g_fights == g_eventAt) { Queue(3, 0x2F, 71, 72, 81, 82); return 4; }
    if (g_fights == g_blockAt) return 3;
    return g_again-- > 0 ? 4 : 2;
}

static void Fights(char* log, int rounds, bool submissive) { int i; log += std::strlen(log); for (i = 0; i < rounds; ++i) { if (i == rounds / 2) submissive = !submissive; *log++ = submissive ? 'I' : 'i'; *log++ = 'z'; } *log = 0; }
static void Scene(void* first, void* second)
{
    g_first = first; g_second = second; g_hasMarker = g_way = true; g_over = g_waiting = false; g_n = g_asked = g_idles = g_fights = g_draws = g_stopAt = g_comesAt = g_goesAt = g_blockAt = g_again = g_eventAt = 0; g_step = 1; g_log[0] = 0;
    g_frame = 100; g_style = g_rounds = 0; g_seed = 5; Queue(0, 0x2F, 71, 72, 71, 72); Queue(1, 0x2F, 81, 82, 81, 82); Queue(2, 0x2E, 71, 72, 81, 82);   // none of these is a practice message from the partner to this creature
    std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = (unsigned long)g_brain; g_group[8] = (unsigned long)g_other; g_group[9] = (unsigned long)"before";
}
static bool Run(const char* what, const char* log, bool want, void* first, void* second)
{
    bool got = Practice(g_group), good = !g_bad && got == want && std::strcmp(g_log, log) == 0 && g_first == first && g_second == second && g_strings == (g_static ? 1 : 0) && g_pointers == 0 && g_group[0] == 0xCDCDCDCD && g_group[5] == 0xCDCDCDCD;
    if (!good) std::printf("0092a3f0_TEST FAIL %s (%s, %d)\n", what, g_log, got);
    return good;
}
static bool Fought(const char* name, long rounds, int submissive)
{
    const unsigned char* flags = (const unsigned char*)g_group + 0x2C; bool good = g_group[8] == (unsigned long)g_other && std::strcmp((const char*)g_group[9], name) == 0 && (long)g_group[10] == rounds && flags[0] == submissive && flags[1] == 0;
    if (!good) std::printf("0092a3f0_TEST FAIL members (%s, %ld, %d)\n", (const char*)g_group[9], (long)g_group[10], flags[0]);
    return good;
}

int main()
{
    static const char one[] = "VILLAGER_INTERACTION_HERO_APPRENTICE_PRACTICE_FIGHT_01", two[] = "VILLAGER_INTERACTION_HERO_APPRENTICE_PRACTICE_FIGHT_02"; char log[120];
    g_brain[6] = g_self; g_self[6] = (void*)71; g_self[7] = (void*)72; g_other[6] = (void*)81; g_other[7] = (void*)82; g_third[6] = (void*)91; g_third[7] = (void*)92; g_world[0x60 / 4] = g_manager;
    Scene(0, 0); g_hasMarker = false; if (!Run("no marker", "L", true, 0, 0)) return 1;
    Scene(0, 0); g_way = false; if (!Run("no way", "LM", false, 0, 0)) return 1;
    Scene(0, 0); g_stopAt = 1; if (!Run("stops at once", "LM?", false, 0, 0)) return 1;
    Scene(0, 0); g_step = 40; g_waiting = true; if (!Run("the first one waits too long", "LM?z?z?zT??", false, 0, 0)) return 1;
    Scene(g_other, g_third); g_step = 40; if (!Run("the third one waits too long", "LM?z??z??zT??", false, g_other, g_third)) return 1;
    Scene(0, 0); g_comesAt = 1; g_stopAt = 2; if (!Run("stops when the partner comes", "LM?z??A", false, 0, 0)) return 1;
    Scene(g_other, 0); g_stopAt = 2; if (!Run("the second one stops", "LM??", false, g_other, g_self)) return 1;
    Scene(g_other, 0); std::strcpy(log, "LM??C"); Fights(log, 10, true); std::strcat(log, "D?z"); if (!Run("the second one", log, true, g_other, g_self) || !Fought(one, 10, 0) || g_draws != 2) return 1;
    Scene(0, 0); g_comesAt = 2; std::strcpy(log, "LM?z?z???C"); Fights(log, 10, false); std::strcat(log, "D?z"); if (!Run("the first one", log, true, 0, 0) || !Fought(one, 10, 1) || g_draws != 0) return 1;
    Scene(g_other, g_third); g_goesAt = 1; g_style = 7; g_rounds = 13; std::strcpy(log, "LM?z???C"); Fights(log, 13, true); std::strcat(log, "D?z"); if (!Run("the third one", log, true, g_other, g_self) || !Fought(two, 13, 0)) return 1;
    Scene(0, 0); g_comesAt = 1; g_blockAt = 3; if (!Run("a round fails", "LM?z???CiziziDAz", false, 0, 0) || !Fought(two, 13, 0)) return 1;
    Scene(0, 0); g_comesAt = 1; g_again = 2; std::strcpy(log, "LM?z???Ci?i?"); Fights(log, 13, false); std::strcat(log, "D?z"); if (!Run("a round takes longer", log, true, 0, 0)) return 1;
    Scene(0, 0); g_comesAt = 1; g_again = 9; g_stopAt = 6; if (!Run("stops in a round", "LM?z???Ci?i?DAz", false, 0, 0)) return 1;
    Scene(0, 0); g_comesAt = 1; g_eventAt = 2; if (!Run("the partner has ended it", "LM?z???CiziDz", true, 0, 0)) return 1;
    Scene(g_other, 0); g_stopAt = 3; g_style = 1; std::strcpy(log, "LM??C"); Fights(log, 10, true); std::strcat(log, "D?Az"); if (!Run("stops behind the last round", log, false, g_other, g_self)) return 1;
    std::printf("0092a3f0_TEST PASS\n");
    return 0;
}
