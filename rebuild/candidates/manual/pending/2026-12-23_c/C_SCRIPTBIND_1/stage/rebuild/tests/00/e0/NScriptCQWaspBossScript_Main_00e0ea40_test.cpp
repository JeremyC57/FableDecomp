// Behaviour test for 0x00E0EA40 CQ_WaspBossScript::Main: runs the row's own function to its end and stopped at every frame; the bindings, their names and the threads are read back through the class tables in the row's object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>

#include "fable_compiler.h"
#include "engine/C3DVector.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);
    CCharString(const CCharString& other);
    ~CCharString();
};
void* __cdecl operator new(unsigned int size);
void operator delete(void* p);
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
FABLE_FORCEINLINE CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
class CScriptDataBase;
class CEntityScriptBase;
#include "engine/CEntityScriptBinding.h"
enum ETutorialCategory { TUTORIAL_CATEGORY_NONE };
enum EMusicSetType { MUSIC_SET_NONE };
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;
#include "engine/CTimer.h"
inline CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
namespace NScript {
}
#include "engine/CScriptBase.h"
namespace NScript {
class CQ_WaspBossScript : public CScriptBase {
public:
#define ALLOC(Name) struct Name { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_WaspBossScript& parent, CScriptDataBase* data, const CScriptThing& thing); };
    ALLOC(CGratefulVillagerSpawn)
    ALLOC(CWaspChaser)
    ALLOC(CWaspChaseWoman)
    ALLOC(CWaspAttacker)
    ALLOC(CWaspVictim)
    ALLOC(CFleeingWoman)
    ALLOC(CWaspHelper)
    ALLOC(CQueenHornet)
    ALLOC(CHornetDrone)
#undef ALLOC
    CGameScriptInterface* Game;
    void*                 Data;
    unsigned char         _pad48[0x58 - 0x48];
    CTimer                ReachedWaspHelper;
    void Main();
    void WatchForTermination();
    void DoMission();
    void WatchForCutscene();
};
}
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
// The log: one line for every call the script makes
static char g_log[400][160]; static int g_lines = 0;
static void Log(const char* format, ...) { va_list v; va_start(v, format); if (g_lines == 400) Unexpected(__LINE__); _vsnprintf(g_log[g_lines++], 159, format, v); va_end(v); }
CGameScriptInterfaceBase* pDSTGame;
static int g_strings = 0, g_held = 0, g_things = 0, g_frame = 0, g_stopAt = 1000;
static const void* Str(const char* text) { return text; }
CCharString::CCharString(const char* text, long) { ++g_strings; *(const void**)this = Str(text); }
CCharString::CCharString(const CCharString& other) { ++g_strings; *(const void**)this = *(const void* const*)&other; }
CCharString::~CCharString() { --g_strings; }
static const char* Text(const CCharString& s) { return *(const char* const*)&s; }
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots };
// Answers of the questions: a row of 0 and 1 for each, the last one stays
struct SAnswer { const char* Call; const char* Argument; const char* Values; int Asked; };
static SAnswer g_answers[] = { { "IsRegionLoaded", "LookoutPoint", "001", 0 }, { "GiveHeroTutorial", "", "001", 0 }, { "IsLevelLoaded", "PicnicArea", "001", 0 }, { 0, 0, 0, 0 } };
static bool Answer(const char* call, const char* argument = "")
{
    for (SAnswer* a = g_answers; a->Call; ++a)
        if (!std::strcmp(a->Call, call) && !std::strcmp(a->Argument, argument)) { int n = (int)std::strlen(a->Values); int i = a->Asked++; return a->Values[i < n ? i : n - 1] == '1'; }
    Unexpected(__LINE__); return false;
}
// Things: made objects carry their name in the second word
static void* g_thingSlots[90]; static void* g_hero[3];
static void* Make(void** thing, const char* name) { thing[0] = g_thingSlots; thing[1] = (void*)name; thing[2] = 0; return thing; }
static const char* Name(const CScriptThing& thing) { return ((const char* const*)&thing)[1]; }
struct Script : public NScript::CQ_WaspBossScript { void Run() { NScript::CQ_WaspBossScript::Main(); } void Frame(); void Begin(); };
static Script* g_script;
static void EachFrame() { g_script->Frame(); }
void Script::Frame() { }
static bool __fastcall IsRegionLoaded(void* self, int, const CCharString& a0) { CHECK(self == g_game); bool r = Answer("IsRegionLoaded", Text(a0)); Log("IsRegionLoaded %s = %d", Text(a0), r); return r; }
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); Log("frame"); ++g_frame; EachFrame(); }
static void __fastcall Pause(void* self, int, float a0) { CHECK(self == g_game); Log("Pause %g", a0); }
static bool __fastcall GiveHeroTutorial(void* self, int, int a0) { CHECK(self == g_game); bool r = Answer("GiveHeroTutorial", ""); Log("GiveHeroTutorial %d = %d", a0, r); return r; }
static void __fastcall PostAddScriptedEntities(void* self, int) { CHECK(self == g_game); Log("PostAddScriptedEntities"); }
static void __fastcall SetQuestCardObjective(void* self, int, const CCharString& a0, const CCharString& a1, const CCharString& a2, const CCharString& a3) { CHECK(self == g_game); Log("SetQuestCardObjective %s %s %s %s", Text(a0), Text(a1), Text(a2), Text(a3)); }
static void* __fastcall GetActiveQuestName(void* self, int, void* out) { CHECK(self == g_game); ++g_strings; *(const void**)out = Str("ActiveQuest"); return out; }
static void __fastcall HeroReceiveMessageFromGuildMaster(void* self, int, const CCharString& a0, const CCharString& a1, int a2, int a3) { CHECK(self == g_game); Log("HeroReceiveMessageFromGuildMaster %s %s %d %d", Text(a0), Text(a1), a2 & 0xff, a3 & 0xff); }
static bool __fastcall IsLevelLoaded(void* self, int, const CCharString& a0) { CHECK(self == g_game); bool r = Answer("IsLevelLoaded", Text(a0)); Log("IsLevelLoaded %s = %d", Text(a0), r); return r; }
static void __fastcall OverrideMusic(void* self, int, int a0, int a1, int a2) { CHECK(self == g_game); Log("OverrideMusic %d %d %d", a0, a1 & 0xff, a2 & 0xff); }
static void __fastcall SetTimer(void* self, int, int a0, int a1) { CHECK(self == g_game); Log("SetTimer %d %d", a0, a1); }
void NScript::CQ_WaspBossScript::WatchForCutscene() { Log("WatchForCutscene"); CHECK((void*)this == (void*)g_script); }
void NScript::CQ_WaspBossScript::DoMission() { Log("DoMission"); CHECK((void*)this == (void*)g_script); }
void NScript::CQ_WaspBossScript::WatchForTermination() { Log("WatchForTermination"); CHECK((void*)this == (void*)g_script); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_WaspBossScript::CGratefulVillagerSpawn::Alloc(NScript::CQ_WaspBossScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_WaspBossScript::CWaspChaser::Alloc(NScript::CQ_WaspBossScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_WaspBossScript::CWaspChaseWoman::Alloc(NScript::CQ_WaspBossScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_WaspBossScript::CWaspAttacker::Alloc(NScript::CQ_WaspBossScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_WaspBossScript::CWaspVictim::Alloc(NScript::CQ_WaspBossScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_WaspBossScript::CFleeingWoman::Alloc(NScript::CQ_WaspBossScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_WaspBossScript::CWaspHelper::Alloc(NScript::CQ_WaspBossScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_WaspBossScript::CQueenHornet::Alloc(NScript::CQ_WaspBossScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_WaspBossScript::CHornetDrone::Alloc(NScript::CQ_WaspBossScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
template <> CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<NScript::CQ_WaspBossScript >::CreateActiveEntityScript(const CScriptThing& thing, FableNScriptUInt64 id) { Unexpected(__LINE__); return CreateActiveEntityScript(thing, id); }
bool CScriptBase::IsActiveThreadTerminating() { CHECK((void*)this == (void*)g_script); return g_frame >= g_stopAt; }
void CScriptBase::PostAddScriptedEntities() { CHECK((void*)this == (void*)g_script); Log("post"); }
// A binding: name (through slot 0 of its table), script, Alloc function, flags
void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* binding)
{
    CEntityScriptBinding<NScript::CQ_WaspBossScript >* b = (CEntityScriptBinding<NScript::CQ_WaspBossScript >*)binding; const char* alloc = "?";
    CHECK((void*)this == (void*)g_script && b->PParentScript == g_script && b->ClassAllocValid && &binding->GetEntityScriptName() == &b->EntityScriptName);
    if (b->ClassAllocFunc == &NScript::CQ_WaspBossScript::CGratefulVillagerSpawn::Alloc) alloc = "CGratefulVillagerSpawn";
    if (b->ClassAllocFunc == &NScript::CQ_WaspBossScript::CWaspChaser::Alloc) alloc = "CWaspChaser";
    if (b->ClassAllocFunc == &NScript::CQ_WaspBossScript::CWaspChaseWoman::Alloc) alloc = "CWaspChaseWoman";
    if (b->ClassAllocFunc == &NScript::CQ_WaspBossScript::CWaspAttacker::Alloc) alloc = "CWaspAttacker";
    if (b->ClassAllocFunc == &NScript::CQ_WaspBossScript::CWaspVictim::Alloc) alloc = "CWaspVictim";
    if (b->ClassAllocFunc == &NScript::CQ_WaspBossScript::CFleeingWoman::Alloc) alloc = "CFleeingWoman";
    if (b->ClassAllocFunc == &NScript::CQ_WaspBossScript::CWaspHelper::Alloc) alloc = "CWaspHelper";
    if (b->ClassAllocFunc == &NScript::CQ_WaspBossScript::CQueenHornet::Alloc) alloc = "CQueenHornet";
    if (b->ClassAllocFunc == &NScript::CQ_WaspBossScript::CHornetDrone::Alloc) alloc = "CHornetDrone";
    ++g_held; Log("bind %s %s %d", Text(binding->GetEntityScriptName()), alloc, (int)b->Flags);
}
CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer() { }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CASuspendableProcess::CASuspendableProcess(bool, long, float) : StopRunning(false) { }
CASuspendableProcess::~CASuspendableProcess() { }
void CASuspendableProcess::SuspendableProcess() STUB
CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool a, long b, float c) : CASuspendableProcess(a, b, c) { }
CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread() { }
void CSuspendableProcessMicrothread::RunSuspendableProcess() STUB
bool CSuspendableProcessMicrothread::SuspendSuspendableProcess() STUBR(false)
void CSuspendableProcessMicrothread::Restart() STUB
void CSpawnedFuncBase::OnPredicateFail() STUB
void CSpawnedFuncBase::OnInterrupted() STUB
CSpawnedFuncBase::CSpawnedFuncBase(const CCharString& name, unsigned long id) : CSuspendableProcessMicrothread(true, 0x40, 0.1f), ID(id), Name(name), AssociatedRegionName("") { }
// A thread: its function is run through slot 4 of the table
void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* thread, const CCharString& region)
{
    CHECK((void*)this == (void*)g_script); g_held += 2; Log("spawn %s %d %s", Text(thread->Name), (int)thread->ID, Text(region));
    thread->SuspendableProcess(); CHECK(thread->StopRunning);
}
static const char* const g_expected[] = {
    "SetTimer 0 120",
    "IsRegionLoaded LookoutPoint = 0",
    "frame",
    "IsRegionLoaded LookoutPoint = 0",
    "frame",
    "IsRegionLoaded LookoutPoint = 1",
    "Pause 1",
    "GiveHeroTutorial 6 = 0",
    "bind GratefulVillagerSpawn CGratefulVillagerSpawn 1",
    "bind WaspChaser CWaspChaser 1",
    "bind WaspChaseWoman CWaspChaseWoman 1",
    "bind WaspAttacker CWaspAttacker 1",
    "bind WaspVictim CWaspVictim 1",
    "bind FleeingWoman CFleeingWoman 1",
    "bind WaspHelper CWaspHelper 1",
    "bind QueenHornet CQueenHornet 1",
    "bind HornetDrone CHornetDrone 1",
    "post",
    "PostAddScriptedEntities",
    "SetQuestCardObjective ActiveQuest TEXT_QUEST_WASP_MENACE_OBJECTIVE_01  HeroGuildComplexInside",
    "HeroReceiveMessageFromGuildMaster TEXT_QST_028_GUILDSEAL_WASP_MAP  1 1",
    "IsLevelLoaded PicnicArea = 0",
    "frame",
    "IsLevelLoaded PicnicArea = 0",
    "frame",
    "IsLevelLoaded PicnicArea = 1",
    "OverrideMusic 23 0 0",
    "spawn WatchForTermination 0 ",
    "WatchForTermination",
    "spawn DoMission 0 PicnicArea",
    "DoMission",
    "spawn WatchForCutscene 0 ",
    "WatchForCutscene",
    0
};
static unsigned char g_memory[0x400];
void Script::Begin() { *(void**)&Game = g_game;  }
static void Reset() { std::memset(g_memory, 0, sizeof(g_memory)); g_lines = g_strings = g_held = g_things = g_frame = 0; for (SAnswer* a = g_answers; a->Call; ++a) a->Asked = 0; g_script = (Script*)g_memory; g_script->Begin(); }
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never;
    g_slots[12] = (void*)IsRegionLoaded; g_slots[7] = (void*)NewScriptFrame; g_slots[376] = (void*)Pause; g_slots[141] = (void*)GiveHeroTutorial; g_slots[64] = (void*)PostAddScriptedEntities; g_slots[296] = (void*)SetQuestCardObjective; g_slots[655] = (void*)GetActiveQuestName; g_slots[274] = (void*)HeroReceiveMessageFromGuildMaster; g_slots[11] = (void*)IsLevelLoaded; g_slots[696] = (void*)OverrideMusic; g_slots[89] = (void*)SetTimer;
    for (int j = 0; j < 90; ++j) g_thingSlots[j] = (void*)Never;
    pDSTGame = (CGameScriptInterfaceBase*)g_game;
    int lines = 0; while (g_expected[lines]) ++lines;
    Reset(); g_script->Run(); int frames = g_frame;                      // to the end: exactly the expected calls
    CHECK(g_lines == lines && g_strings == g_held && g_things == 0);
    for (int n = 0; n < g_lines; ++n) if (n >= lines || std::strcmp(g_log[n], g_expected[n])) { ++g_failed; std::printf("LOG %s\n", g_log[n]); }
    for (int stop = 1; stop <= frames; ++stop) {                        // stopped in a frame: the calls up to it, nothing left behind
        Reset(); g_stopAt = stop; g_script->Run(); int seen = 0;
        for (int k = 0; k < g_lines && k < lines; ++k) { CHECK(!std::strcmp(g_log[k], g_expected[k])); if (!std::strcmp(g_log[k], "frame")) ++seen; }
        CHECK(g_frame == stop && seen == stop && g_strings == g_held && g_things == 0);
    }
    std::printf(g_failed ? "00e0ea40_TEST FAIL\n" : "00e0ea40_TEST PASS\n");
    return g_failed;
}
