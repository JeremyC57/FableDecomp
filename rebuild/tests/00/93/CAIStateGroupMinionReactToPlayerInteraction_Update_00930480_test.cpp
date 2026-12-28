// Behaviour test for 0x00930480, CAIStateGroup_MinionReactToPlayerInteraction::Update. It links the row's object, its copy of FindMostRecentMessage (0x008D46D0) included.
// A player interaction (message type 0x14) aimed at the creature is taken out of the manager, then: no living hero, the group ends. A trader puts up the subtitle, unless the region loads,
// a text stands there already or the hero boasts. A creature that is too far or too near goes to its distance (10 seconds at most) and looks at the hero; for a gift (extra data 5) it
// looks 5 seconds. Then it waits for its own talk, greets as a wife, interacts, and notes that in its opinion of the hero. The log has one letter for each call.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Update@4=?Update@CAIStateGroup_MinionReactToPlayerInteraction@@UAEXXZ")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsTargettedAtThing@@QBE_NABVCMessageEvent@@@Z=@IsTargettedAtThing@12")
#pragma comment(linker, "/alternatename:??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z=@IsOfType@12")
#pragma comment(linker, "/alternatename:??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z=@TargettedAtThing@12")
#pragma comment(linker, "/alternatename:?GFastOneOverSqrtTable@@3PAKA=_g_table")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_component")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_ConstantFPS")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_guiPointer")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerCtor@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDtor@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?PeekWorld@CAIStateGroupBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?PeekPlayerManager@CAIStateGroupBase@@IBEABVCPlayerManager@@XZ=@PeekPlayerManager@4")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@GetMainPlayer@4")
#pragma comment(linker, "/alternatename:?RemoveMessage@CMessageEventManager@@QAEXPBVCMessageEvent@@@Z=@RemoveMessage@12")
#pragma comment(linker, "/alternatename:?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCCharString@@KM_N2@Z=@SetText@32")
#pragma comment(linker, "/alternatename:?UpdateWaitingForConfirmation@CAIStateGroup_MinionReactToPlayerInteraction@@QAEXAAV?$CIntelligentPointer@VCThingPlayerCreature@@@@@Z=@UpdateWaiting@12")
#pragma comment(linker, "/alternatename:?IsTooFarFromThePlayer@CAIStateGroup_MinionReactToPlayerInteraction@@ABE_NABVCThingPlayerCreature@@@Z=@IsTooFar@12")
#pragma comment(linker, "/alternatename:?IsTooNearToThePlayer@CAIStateGroup_MinionReactToPlayerInteraction@@ABE_NABVCThingPlayerCreature@@@Z=@IsTooNear@12")
#pragma comment(linker, "/alternatename:?CalculateNavigableWidthOfLine@CTCCreatureNavigation@@QAEXABVC3DVector@@0AAM1@Z=@NavigableWidth@24")
#pragma comment(linker, "/alternatename:?IsFreeToFinishAction@CThingCreatureBase@@QBE_NXZ=@IsFreeToFinish@4")
#pragma comment(linker, "/alternatename:?FinishCurrentAction@CThingCreatureBase@@QAEXXZ=@FinishAction@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?PeekPos@CThingPhysical@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:?GetPersonalSpaceRadius@CThingCreatureBase@@SIMXZ=@GetRadius@0")
#pragma comment(linker, "/alternatename:?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z=@MoveTo@60")
#pragma comment(linker, "/alternatename:?AIAction_LookAtThing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@$$CBVCThing@@@@JM@Z=@LookAt@28")
#pragma comment(linker, "/alternatename:?AIAction_DoNothing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ=@DoNothing@4")
#pragma comment(linker, "/alternatename:?Terminate@CAIStateGroupBase@@QAEXXZ=@Terminate@4")
#pragma comment(linker, "/alternatename:?IsTalking@CTCTalk@@QBE_NXZ=@IsTalking@4")
#pragma comment(linker, "/alternatename:?OnGreet@CTCWife@@QAEXXZ=@OnGreet@4")
#pragma comment(linker, "/alternatename:?TestOrDoInteraction@CAIStateGroup_MinionReactToPlayerInteraction@@AAE_N_NPAVCThingPlayerCreature@@@Z=@TestOrDo@16")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingPlayerCreature@@@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void __fastcall Update(void* group);

struct Node { Node* Next; Node* Prev; long Message[0x58 / 4]; };   // a node of the manager's list; in the message: Type +0x08, TargetUID +0x28, ExtraData +0x3C
struct Component { long Type; void* Pointer; };                    // a thing's component map, sorted by type
struct Thing { unsigned long Data[0xA0 / 4]; Component Map[6]; int Count; float Pos[3]; } static g_creature, g_hero;
static Node g_nodes[6]; static void* g_manager[2] = { 0, &g_nodes[5] }; static unsigned long g_world[0x110 / 4]; static void* g_brain[8]; static unsigned char g_group[0x40]; static void* g_player[0x40 / 4];
static unsigned char g_gui[0x100]; static unsigned char g_game[0x16150]; static int g_font, g_nav, g_talk, g_wife; static unsigned char g_boast[0x30], g_opinion[0x344];
extern "C" { unsigned long g_table[128] = { 0 }; void* g_component = g_game; long ConstantFPS = 2; void* g_guiPointer = g_gui; }

static char g_log[60]; static int g_n, g_pointers, g_strings; static bool g_bad;
static void Log(char c) { if (g_n < 59) g_log[g_n++] = c; g_log[g_n] = 0; }
static void Check(bool good) { if (!good) g_bad = true; }
static struct { bool Far, Near, Free, Interacts, Clears; float Left, Right; int Extra, Moving, MoveResult, MoveStep, LookResult, Talks, Idle; long Frame; } s;   // what the callees answer
static void Add(Thing& thing, long type, void* pointer) { thing.Data[(0x20 / 4) + type / 32] |= 1ul << (type % 32); thing.Map[thing.Count].Type = type; thing.Map[thing.Count].Pointer = pointer; ++thing.Count; thing.Data[0x48 / 4] = (unsigned long)(thing.Map + thing.Count); }
static void Clear(Thing& thing, long low, float x, float y, float z) { std::memset(&thing, 0, sizeof thing); thing.Data[6] = low; thing.Data[7] = 72; thing.Data[0x44 / 4] = thing.Data[0x48 / 4] = (unsigned long)thing.Map; thing.Pos[0] = x; thing.Pos[1] = y; thing.Pos[2] = z; }
static void Queue(int at, long type, long low, long extra)
{
    Node* head = &g_nodes[5]; Node* n = &g_nodes[at];
    if (at == 0) head->Next = head->Prev = head;
    std::memset(n->Message, 0, sizeof n->Message); n->Message[2] = type; n->Message[10] = low; n->Message[11] = 72; n->Message[15] = extra; n->Next = head; n->Prev = head->Prev; head->Prev->Next = n; head->Prev = n;
}
extern "C" bool __fastcall IsOfType(const long* filter, int, const long* message) { return message[2] == *filter; }
extern "C" bool __fastcall IsTargettedAtThing(const long* filter, int, const long* message) { return message[10] == filter[0] && message[11] == filter[1]; }
extern "C" void* __fastcall TargettedAtThing(void** filter, int, void* const* thing) { filter[0] = thing[6]; filter[1] = thing[7]; return filter; }
extern "C" void* __fastcall PointerCtor(void** pointer) { ++g_pointers; pointer[1] = 0; return pointer; }
extern "C" void __fastcall PointerDtor(void** pointer) { --g_pointers; pointer[1] = (void*)0xDDDDDDDD; }
extern "C" void* __fastcall GetPItem(void** pointer) { return pointer[1]; }
extern "C" void __fastcall SetPItem(void** pointer, int, void* item) { Check(*pointer != 0); pointer[1] = item; }
extern "C" const char** __fastcall StringConstructor(const char** string, int, const char* text, long length) { ++g_strings; Check(length == -1); *string = text; return string; }
extern "C" void __fastcall StringDestructor(const char** string) { --g_strings; *string = "gone"; }
extern "C" void* __fastcall PeekWorld(void* group) { Check(group == g_group); return g_world; }
extern "C" void* __fastcall GetWorld(void* group) { Check(group == g_group); return g_world; }
extern "C" void* __fastcall PeekPlayerManager(void* group) { Check(group == g_group); return &g_font; }
extern "C" void* __fastcall GetMainPlayer(void* manager) { Check(manager == &g_font); return g_player; }
extern "C" void __fastcall RemoveMessage(void* manager, int, const long* message) { Log('R'); Check(manager == g_manager && message == g_nodes[2].Message); std::memset(g_nodes[2].Message, 0xDD, sizeof g_nodes[2].Message); }
extern "C" void __fastcall SetText(void* renderer, int, void* font, const char* const* text, unsigned long lines, float time, int a, int b)
{
    Log('S'); Check(renderer == g_gui + 0x18 && font == &g_font && std::strcmp(*text, "TEXT_GUI_TRADE_START_TRADING") == 0 && lines == 4 && time == 0 && (a & 255) == 0 && (b & 255) == 1);
}
extern "C" void __fastcall UpdateWaiting(void* group, int, void** hero) { Log('U'); Check(group == g_group && hero[1] == &g_hero && g_group[0x2C] == 1); if (s.Clears) g_group[0x2C] = 0; }
extern "C" bool __fastcall IsTooFar(void* group, int, void* hero) { Check(group == g_group && hero == &g_hero); return s.Far; }
extern "C" bool __fastcall IsTooNear(void* group, int, void* hero) { Check(group == g_group && hero == &g_hero); return s.Near; }
extern "C" void __fastcall NavigableWidth(void* navigation, int, const float* from, const float* to, float* left, float* right) { Log('n'); Check(navigation == &g_nav && from == g_creature.Pos && to == g_hero.Pos); *left = s.Left; *right = s.Right; }
extern "C" bool __fastcall IsFreeToFinish(void* thing) { Check(thing == &g_creature); return s.Free; }
extern "C" void __fastcall FinishAction(void* thing) { Log('f'); Check(thing == &g_creature); }
extern "C" const float* __fastcall GetPos(Thing* thing) { Check(thing == &g_creature || thing == &g_hero); return thing->Pos; }
extern "C" long __fastcall GetFrame() { return s.Frame; }
extern "C" float __fastcall GetRadius() { return 2.0f; }
static bool Near(float a, float b) { return a - b < 0.001f && b - a < 0.001f; }
extern "C" int __fastcall MoveTo(void* group, int, int repeat, float x, float y, float z, float distance, bool* reached, int movement, int far_, int b, int c, const void* avoid, int d, float speed)
{
    Log('M'); Check(group == g_group && repeat == 2 && Near(x, 3.2f) && Near(y, 4.0f) && Near(z, 9.6f) && distance == 0.1f && movement == 3 && ((far_ & 255) != 0) == s.Far && (b & 255) == 0 && (c & 255) == 1 && avoid == &g_hero && (d & 255) == 1 && speed == 0);
    *reached = true; s.Frame += s.MoveStep; return s.Moving-- > 0 ? 4 : s.MoveResult;                              // 2 units from the hero, on the line from the hero to the creature
}
extern "C" int __fastcall LookAt(void* group, int, int repeat, void* table, void* thing, long part, float angle) { Log('L'); --g_pointers; Check(group == g_group && repeat == 1 && table != 0 && thing == &g_hero && part == 11 && angle == 0.0027777f); s.Frame += 4; return s.LookResult; }
extern "C" int __fastcall DoNothing(void* group) { Log('z'); Check(group == g_group); return s.Idle; }
extern "C" void __fastcall Terminate(void* group) { Log('T'); Check(group == g_group); }
extern "C" bool __fastcall IsTalking(void* talk) { Log('t'); Check(talk == &g_talk); return s.Talks-- > 0; }
extern "C" void __fastcall OnGreet(void* wife) { Log('G'); Check(wife == &g_wife); }
extern "C" bool __fastcall TestOrDo(void* group, int, int test, void* hero) { Log('I'); Check(group == g_group && (test & 255) == 0 && hero == &g_hero); return s.Interacts; }

static void Scene()                                                                                               // an interaction, a living hero, an ordinary villager who stands right
{
    std::memset(&s, 0, sizeof s); s.Left = s.Right = 1.0f; s.Extra = 1; s.MoveResult = s.LookResult = 2; s.MoveStep = 1; s.Idle = 4; s.Frame = 200; g_n = 0; g_log[0] = 0;
    std::memset(g_group, 0, sizeof g_group); *(void**)(g_group + 4) = g_brain; g_group[0x28] = 1; g_brain[6] = &g_creature; g_world[0x60 / 4] = (unsigned long)g_manager; g_world[0x104 / 4] = 0; g_gui[0xFD] = 0; *(void**)(g_game + 0x1614C) = &g_font;
    Clear(g_creature, 71, 5, 4, 12); Clear(g_hero, 81, 2, 4, 8); Add(g_creature, 0x0F, &g_talk); g_player[0x38 / 4] = &g_hero; g_boast[0x2A] = 0; std::memset(g_opinion, 0, sizeof g_opinion);
}
static bool Run(const char* what, const char* log, bool waiting = false, bool interacted = false, bool message = true)
{
    Queue(0, 0x14, 81, 5); Queue(1, 0x15, 71, 5); if (message) Queue(2, 0x14, 71, s.Extra); Update(g_group);     // the first two are for the hero, and of another type
    bool good = !g_bad && std::strcmp(g_log, log) == 0 && g_pointers == 0 && g_strings == 0 && g_group[0x2C] == (waiting ? 1 : 0) && g_opinion[0x340] == (interacted ? 1 : 0);
    if (!good) std::printf("00930480_TEST FAIL %s (%s)\n", what, g_log);
    return good;
}
static bool Trader(const char* what, bool subtitle, bool clears)
{
    s.Clears = clears; g_group[0x28] = 3; const float* pos = (const float*)(g_group + 0x2E);
    return Run(what, subtitle ? clears ? "RSUtIT" : "RSUtIUT" : "RtIT", subtitle && !clears) && (subtitle ? pos[0] == 2 && pos[1] == 4 && pos[2] == 8 : pos[0] == 0 && pos[1] == 0 && pos[2] == 0);
}

int main()
{
    for (int i = 0; i < 128; ++i) { float x = (i & 64 ? 1.0f : 2.0f) * (1.0f + ((i & 63) + 0.5f) / 64.0f), r = 1.0f; for (int k = 0; k < 20; ++k) r = r * (3.0f - x * r * r) * 0.5f; g_table[i] = (unsigned long)((r * 2.0f - 1.0f) * 256.0f); }   // GFFastOneOverSqrt's start values
    Scene(); if (!Run("no interaction", "T", false, false, false)) return 1;
    Scene(); g_player[0x38 / 4] = 0; if (!Run("no hero", "RT")) return 1;
    Scene(); g_hero.Data[0x90 / 4] = 0x100; if (!Run("the hero is dead", "RT")) return 1;
    Scene(); if (!Run("nothing special", "RtIT")) return 1;
    Scene(); if (!Trader("a trader", true, true)) return 1;
    Scene(); if (!Trader("a trader who still waits", true, false)) return 1;
    Scene(); g_world[0x104 / 4] = 1; if (!Trader("the region loads", false, false)) return 1;
    Scene(); g_world[0x104 / 4] = 9; if (!Trader("the region has loaded", true, true)) return 1;
    Scene(); g_gui[0xFD] = 1; if (!Trader("a text stands there", false, false)) return 1;
    Scene(); Add(g_hero, 0xE8, g_boast); if (!Trader("the hero does not boast", true, true)) return 1;
    Scene(); Add(g_hero, 0xE8, g_boast); g_boast[0x2A] = 1; if (!Trader("the hero boasts", false, false)) return 1;
    Scene(); g_group[0x2C] = 1; if (!Run("waits already", "RtIUT", true)) return 1;
    Scene(); s.Free = true; s.Talks = 2; if (!Run("finishes its action and its talk", "RftztztIT")) return 1;
    Scene(); s.Talks = 9; s.Idle = 1; if (!Run("cannot wait for its talk", "RtzIT")) return 1;
    Scene(); Add(g_creature, 0x4F, g_opinion); Add(g_creature, 0xD7, &g_wife); s.Interacts = true; if (!Run("a wife", "RtGIT", false, true)) return 1;
    Scene(); Add(g_creature, 0x4F, g_opinion); if (!Run("did not interact", "RtIT")) return 1;
    Scene(); Add(g_creature, 0x4F, g_opinion); g_group[0x2D] = 1; if (!Run("a trader has interacted", "RtIT", false, true)) return 1;
    Scene(); s.Far = true; s.Moving = 2; if (!Run("too far", "RMMMLtIT")) return 1;
    Scene(); s.Near = true; if (!Run("too near", "RMLtIT")) return 1;
    Scene(); s.Far = true; s.Moving = 99; s.MoveStep = 7; if (!Run("20 frames are over", "RMMMLtIT")) return 1;
    Scene(); s.Far = true; s.MoveResult = 3; s.Extra = 5; if (!Run("no way to a gift", "RMT")) return 1;
    Scene(); s.Far = true; s.MoveResult = 3; if (!Run("no way", "RMLtIT")) return 1;
    Scene(); s.Far = true; s.Extra = 5; if (!Run("waits for a gift", "RMLLLtIT")) return 1;
    Scene(); s.Far = true; s.LookResult = 3; if (!Run("cannot look", "RMLT")) return 1;
    for (int k = 0; k < 4; ++k)                                                                                   // a shop keeper stays when there is no room on one side
    {
        Scene(); s.Far = s.Near = true; g_creature.Count = 0; Add(g_creature, 7, &g_nav); Add(g_creature, 0x0F, &g_talk); if (k != 3) Add(g_creature, 0x90, &g_font);
        s.Left = k == 0 ? 0.0f : 1.0f; s.Right = k == 1 ? 0.0f : 1.0f; if (!Run("a shop keeper", k < 2 ? "RntIT" : k == 2 ? "RnMLtIT" : "RMLtIT")) return 1;
    }
    std::printf("00930480_TEST PASS\n");
    return 0;
}
