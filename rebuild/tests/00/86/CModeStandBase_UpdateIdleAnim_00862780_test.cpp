// Behaviour test for 0x00862780: CModeStandBase::UpdateIdleAnim(CAnimateThing&) -- which animation a standing creature plays
// 200,000 drawn situations against the rule written out in the test: the pose of a player character that fights without a weapon and of all others, the wave of a CThingAICreature (type bit 10h) with information when the hero is three units away or more, the idle animation after its time, and when each of them is started anew.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, void* animation);
#pragma comment(linker, "/alternatename:@Function@12=?UpdateIdleAnim@CModeStandBase@@AAEXAAVCAnimateThing@@@Z")
static unsigned long g_seed = 1; static long Next(long range) { g_seed = g_seed * 1103515245 + 12345; return (long)((g_seed >> 16) % range); }
struct Text { char* Data; }; static int g_texts;                               // a string: null or a block of its own; its text stands at the start of the block
static void Put(Text* t, const char* text) { if (t->Data) { free(t->Data); --g_texts; } t->Data = 0; if (*text) { t->Data = (char*)malloc(32); strcpy(t->Data, text); ++g_texts; } }
static const char* Get(const Text* t) { return t->Data ? t->Data : ""; }
extern "C" Text* __fastcall Empty(Text* t) { t->Data = 0; return t; }
extern "C" Text* __fastcall From(Text* t, void*, const char* text, long length) { CHECK(length == -1); t->Data = 0; Put(t, text); return t; }
extern "C" void __fastcall End(Text* t) { Put(t, ""); }
extern "C" Text* __fastcall Copy(Text* t, void*, const Text* from) { if (t != from) Put(t, Get(from)); return t; }
extern "C" Text* __fastcall Assign(Text* t, void*, const char* text) { Put(t, text); return t; }
extern "C" bool __fastcall Differs(const Text* t, void*, const Text* other) { return strcmp(Get(t), Get(other)) != 0; }
extern "C" bool __fastcall DiffersFrom(const Text* t, void*, const char* text) { return strcmp(Get(t), text) != 0; }
extern "C" bool __fastcall Equal(const char* data, void*, const char* text) { return !strcmp(data, text); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@Empty@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@From@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@End@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@Copy@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=@Assign@12")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NABV0@@Z=@Differs@12")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=@DiffersFrom@12")
#pragma comment(linker, "/alternatename:??8?$CBasicString@D@@QBE_NPBD@Z=@Equal@12")
extern "C" { unsigned char g_game[0x40]; void* g_gamePointer = g_game; }
static unsigned char g_mode[0x68], g_creature[0x100], g_hero[0x100], g_player[0x40], g_anim[0x60]; static char g_manager, g_combat; static long g_map[2][2], g_other; static void* g_modeTable[2]; static void* g_creatureTable[78];
static bool g_isPlayer, g_unarmed, g_information, g_wave, g_heroThere, g_busy, g_loaded; static long g_waveFrames, g_idleFrames; static float g_heroPos[3], g_pos[3]; static char g_name[32]; struct Entry { long Bank; }; static Entry g_entry = { 321 };
static void __fastcall Wrong() { CHECK(!"wrong slot"); }
static long __fastcall Type(const void* self) { CHECK(self == g_mode); return 17; }
static bool __fastcall IsPlayerCharacter(void* self) { CHECK(self == g_creature); return g_isPlayer; }
extern "C" void __fastcall ResetModes(void* self, void*, long from, long to) { CHECK(self == g_anim && from == 4 && to == 2); Log("modes"); }
extern "C" bool __fastcall Unarmed(const void* self) { CHECK(self == &g_combat); return g_unarmed; }
extern "C" bool __fastcall HasInformation(const void* self) { CHECK(self == g_creature); return g_information; }
extern "C" bool __fastcall Waves(const void* self) { CHECK(self == g_creature); return g_wave; }
extern "C" long __fastcall WaveFrames(void* self, void*, long mode) { CHECK(self == g_mode && mode == 17); return g_waveFrames; }
extern "C" long __fastcall IdleFrames(void* self, void*, long mode) { CHECK(self == g_mode && mode == 17); return g_idleFrames; }
extern "C" void* __fastcall MainPlayer(void* self) { CHECK(self == &g_manager); return g_player; }
extern "C" void* __fastcall Item(const void* self) { CHECK(self == g_player + 0x34); return g_heroThere ? g_hero : 0; }
extern "C" const float* __fastcall Position(const void* self) { CHECK(self == g_hero || self == g_creature); return self == g_hero ? g_heroPos : g_pos; }
extern "C" bool __fastcall Busy(const void* self) { CHECK(self == g_creature); return g_busy; }
extern "C" const Entry* __fastcall Random(const void* self, void*, const Text* name, bool loaded) { CHECK(self == g_creature && !loaded); strcpy(g_name, Get(name)); Log("draw"); return g_loaded ? &g_entry : 0; }
extern "C" unsigned long __fastcall Flags(const Entry* self) { CHECK(self == &g_entry); return 0x55; }
extern "C" long __fastcall BlendIn(const Entry* self, void*, const void* thing) { CHECK(self == &g_entry && thing == g_creature); return 11; }
extern "C" long __fastcall Delay(const Entry* self) { CHECK(self == &g_entry); return 22; }
static void Arguments(void* self, long type, unsigned long a, long bank, long mode, bool b, unsigned long flags, long rate, long want) { CHECK((type & 0xFF) == want && a == 0 && bank == 321 && mode == 1 && !b && flags == 0x55 && rate == 100); *(void**)self = self; }
extern "C" void* __fastcall MakeInit(void* self, void*, long type, unsigned long a, long bank, long mode, bool b, unsigned long flags, long rate) { Arguments(self, type, a, bank, mode, b, flags, rate, 0x19); Log("special"); return self; }
extern "C" void __fastcall SetInit(void* self, void*, long type, unsigned long a, long bank, long mode, bool b, unsigned long flags, long rate) { Arguments(self, type, a, bank, mode, b, flags, rate, 6); Log("pose"); }
extern "C" void __fastcall SetMain(void* self, void*, void* const* init, long blend, long delay) { CHECK(self == g_anim && *init == (void*)init && blend == 11 && delay == 22); Log("set"); }
#pragma comment(linker, "/alternatename:?ResetTransistionAnimationModes@CAnimateThing@@QAEXW4EAnimUpdateMode@@0@Z=@ResetModes@16")
#pragma comment(linker, "/alternatename:?IsUsingUnarmedCombatIdle@CTCCombat@@QBE_NXZ=@Unarmed@4")
#pragma comment(linker, "/alternatename:?GetHasInformation@CThingAICreature@@QBE_NXZ=@HasInformation@4")
#pragma comment(linker, "/alternatename:?GetWaveWithInformation@CThingAICreature@@QBE_NXZ=@Waves@4")
#pragma comment(linker, "/alternatename:?GetNoFramesBeforePlayingWaveAnims@CModeBase@CTCCreatureModeManager@@IAEJW4EMode@NCreatureMode@@@Z=@WaveFrames@12")
#pragma comment(linker, "/alternatename:?GetNoFramesBeforePlayingIdleAnims@CModeBase@CTCCreatureModeManager@@IAEJW4EMode@NCreatureMode@@@Z=@IdleFrames@12")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@MainPlayer@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Position@4")
#pragma comment(linker, "/alternatename:?IsPerformingAnyAction@CThingCreatureBase@@QBE_NXZ=@Busy@4")
#pragma comment(linker, "/alternatename:?GetRandomLoadedAnimFromName@CThingCreatureBase@@QBEPBVCAnimationEntry@@ABVCCharString@@_N@Z=@Random@16")
#pragma comment(linker, "/alternatename:?GetAnimateThingFlags@CAnimationEntry@@QBEKXZ=@Flags@4")
#pragma comment(linker, "/alternatename:?GetTimeToBlendIn@CAnimationEntry@@QBEJABVCThing@@@Z=@BlendIn@12")
#pragma comment(linker, "/alternatename:?GetDelayTime@CAnimationEntry@@QBEJXZ=@Delay@4")
#pragma comment(linker, "/alternatename:??0CAnimInit@@QAE@EKJW4EAnimUpdateMode@@_NKJ@Z=@MakeInit@36")
#pragma comment(linker, "/alternatename:?Init@CAnimInit@@QAEXEKJW4EAnimUpdateMode@@_NKJ@Z=@SetInit@36")
#pragma comment(linker, "/alternatename:?SetMainAnim@CAnimateThing@@QAEXABVCAnimInit@@JJ@Z=@SetMain@20")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_gamePointer")
int main()
{
    int i, seen[4] = { 0, 0, 0, 0 }; g_modeTable[0] = (void*)Wrong; g_modeTable[1] = (void*)Type; for (i = 0; i < 77; ++i) g_creatureTable[i] = (void*)Wrong; g_creatureTable[77] = (void*)IsPlayerCharacter;
    At<void*>(g_mode, 0) = g_modeTable; At<void*>(g_mode, 4) = g_creature; At<void*>(g_creature, 0) = g_creatureTable; At<void*>(g_game, 0x1C) = &g_manager; At<void*>(g_creature, 0x44) = g_map; At<void*>(g_creature, 0x48) = g_map + 1; Text* last = &At<Text>(g_mode, 0x34);
    static float places[7] = { 0, 1, 2.9f, 3, 3.1f, 50 }; *(unsigned long*)&places[6] = 0x7FC00000;      // the last one: not a number, counts as far away
     static const char* poses[3] = { "", "ST_IDLE_MELEE", "ST_IDLE_SUBTLE" };
    for (int round = 0; round < 200000 && !g_fails; ++round) {
        g_isPlayer = Next(2) != 0; bool combat = Next(4) != 0; g_unarmed = Next(4) != 0; At<long>(g_creature, 0x24) = combat ? 0x10000 : 0xFFFEFFFF; int entry = combat ? Next(3) : 0; g_map[0][0] = 0x2F + entry; g_map[0][1] = entry == 1 ? (long)&g_combat : (long)&g_other; g_map[1][1] = entry == 1 ? (long)&g_other : (long)&g_combat;      // the flag without a component: the code takes the entry behind the last
        g_information = Next(4) != 0; g_wave = Next(4) != 0; bool ofType = Next(4) != 0; g_creature[0x6C] = ofType ? 0x10 : 0xEF; g_waveFrames = Next(3); g_idleFrames = Next(4) + 1; long idle = Next(6); At<long>(g_mode, 0x1C) = idle;
        g_heroThere = Next(8) != 0; bool dead = !Next(8); g_hero[0x91] = dead ? 1 : 0xFE; for (i = 0; i < 3; ++i) { g_pos[i] = (float)Next(100); g_heroPos[i] = g_pos[i]; } int axis = Next(2); float far_ = places[Next(7)]; g_pos[axis] = 0; g_heroPos[axis] = far_ * (Next(2) ? 1 : -1); g_heroPos[2] = 1000;
        g_busy = !Next(4); g_loaded = Next(8) != 0; bool force = !Next(4), none = !Next(4); g_mode[0x24] = force; At<char*>(g_anim, 4) = (char*)g_anim; At<char*>(g_anim, 8) = (char*)g_anim + (none ? 0 : 4); bool playing = Next(4) != 0; g_anim[0x50] = playing ? 0x19 : 6; int flags = Next(8); if (Next(2)) flags = 4; g_anim[0x51] = (unsigned char)flags; const char* before = poses[Next(3)]; Put(last, before);
        bool subtle = !(g_isPlayer && combat && g_unarmed); const char* pose = subtle ? "ST_IDLE_SUBTLE" : "ST_IDLE_MELEE"; const char* special = "";
        if (ofType && g_information && g_wave && idle > g_waveFrames && g_heroThere && !dead && !(far_ * far_ < 9.0f)) special = "STANDARD_WAVE_INFO"; else if (idle > g_idleFrames) special = "ST_IDLE";
        int plays = 0; if (!g_busy) { if (subtle && *special && (none || (flags & 3) || !playing || force)) plays = 1; else if (strcmp(pose, before) || none || (flags & 3) || force) plays = 2; }
        g_name[0] = 0; Function(g_mode, 0, g_anim); EXPECT(!plays ? "modes " : !g_loaded ? "modes draw " : plays == 1 ? "modes draw special set " : "modes draw pose set ");
        CHECK(!strcmp(g_name, plays == 1 ? special : plays == 2 ? pose : "")); CHECK(At<long>(g_mode, 0x1C) == (!g_busy && *special ? 0 : idle) && !strcmp(Get(last), pose) && g_texts == 1); ++seen[plays]; if (special[0] == 'S' && special[3] == 'N') ++seen[3];
    }
    CHECK(seen[0] > 1000 && seen[1] > 1000 && seen[2] > 1000 && seen[3] > 1000); Put(last, "");
    printf(g_fails ? "00862780_TEST FAIL\n" : "00862780_TEST PASS\n");
    return g_fails ? 1 : 0;
}
