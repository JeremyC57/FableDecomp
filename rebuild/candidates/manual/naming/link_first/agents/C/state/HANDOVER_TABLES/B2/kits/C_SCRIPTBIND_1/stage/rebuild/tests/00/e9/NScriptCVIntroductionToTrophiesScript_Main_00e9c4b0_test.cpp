// Behaviour test for 0x00E9C4B0 CV_IntroductionToTrophiesScript::Main: runs the row's own function to its end and stopped at every frame; the bindings, their names and the threads are read back through the class tables in the row's object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>

#include "fable_compiler.h"
class CCharStringData;
class CCharString {
public:
    CCharStringData* PStringData;
    CCharString(const char* text, long length = -1);
    CCharString(const CCharString& other);
    ~CCharString();
};
void* __cdecl operator new(unsigned int bytes);
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
class CScriptThing;
class CScriptDataBase;
class CEntityScriptBase;
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CEntityScriptBinding.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
class CScriptBase {
public:
    virtual ~CScriptBase();
    virtual void RegisterMain();
    virtual void Main() = 0;
    virtual void Init();
    unsigned char _body[0x3c];
    bool IsActiveThreadTerminating();
    void AddSpawnedFunction(CSpawnedFuncBase* func, const CCharString& regionName);
    void AddEntityScriptBinding(CEntityScriptBindingBase* binding);
    void PostAddScriptedEntities();
    FABLE_FORCEINLINE void SpawnFunction(CSpawnedFuncBase* func, const char* regionName = "") { AddSpawnedFunction(func, CCharString(regionName)); }
};
#include "engine/CTimer.h"
namespace NScript {
class CV_IntroductionToTrophiesScript : public CScriptBase {
public:
    class CBriarRose {
    public:
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_IntroductionToTrophiesScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    class CTrophiesIntroWatcher {
    public:
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_IntroductionToTrophiesScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    class CTrophiesBriarTrophy {
    public:
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_IntroductionToTrophiesScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    class CTrophiesIntroTable {
    public:
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_IntroductionToTrophiesScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    CGameScriptInterface* Game;
    void* PMasterData;
    bool DoneBriarIntroSpeech;
    bool DoneBriarTrophySpeech;
    bool AttackedByHero;
    bool DoneApproachMessage1;
    bool DoneApproachMessage2;
    bool AttackSpeechComplete;
    long HitByHeroCount;
    bool HitWarningComplete;
    bool InsideTavern;
    bool QuestComplete;
    long OpinionCurrent;
    long OpinionRequired;
    bool CutsceneStarted;
    bool OpinionTimerReset;
    bool OutsideTavernTimerReset;
    CTimer OpinionTimer;
    CTimer OutsideTavernTimer;
    virtual void Main();
    void WatchForQuestComplete();
    void WatchForCrowdVolume();
    void WatchForInsideTavern();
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
static SAnswer g_answers[] = { { 0, 0, 0, 0 } };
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
struct Script : public NScript::CV_IntroductionToTrophiesScript { void Run() { NScript::CV_IntroductionToTrophiesScript::Main(); } void Frame(); void Begin(); };
static Script* g_script;
static void EachFrame() { g_script->Frame(); }
void Script::Frame() { if (g_frame == 2) { QuestComplete = true; } }
static void __fastcall PostAddScriptedEntities(void* self, int) { CHECK(self == g_game); Log("PostAddScriptedEntities"); }
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); Log("frame"); ++g_frame; EachFrame(); }
static void __fastcall ActivateQuest(void* self, int, const CCharString& a0) { CHECK(self == g_game); Log("ActivateQuest %s", Text(a0)); }
static void __fastcall DeactivateQuestLater(void* self, int, const CCharString& a0, int a1) { CHECK(self == g_game); Log("DeactivateQuestLater %s %d", Text(a0), a1); }
static void* __fastcall GetActiveQuestName(void* self, int, void* out) { CHECK(self == g_game); ++g_strings; *(const void**)out = Str("ActiveQuest"); return out; }
void NScript::CV_IntroductionToTrophiesScript::WatchForQuestComplete() { Log("WatchForQuestComplete"); CHECK((void*)this == (void*)g_script); }
void NScript::CV_IntroductionToTrophiesScript::WatchForCrowdVolume() { Log("WatchForCrowdVolume"); CHECK((void*)this == (void*)g_script); }
void NScript::CV_IntroductionToTrophiesScript::WatchForInsideTavern() { Log("WatchForInsideTavern"); CHECK((void*)this == (void*)g_script); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CV_IntroductionToTrophiesScript::CBriarRose::Alloc(NScript::CV_IntroductionToTrophiesScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CV_IntroductionToTrophiesScript::CTrophiesIntroWatcher::Alloc(NScript::CV_IntroductionToTrophiesScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CV_IntroductionToTrophiesScript::CTrophiesBriarTrophy::Alloc(NScript::CV_IntroductionToTrophiesScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CV_IntroductionToTrophiesScript::CTrophiesIntroTable::Alloc(NScript::CV_IntroductionToTrophiesScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
template <> CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<NScript::CV_IntroductionToTrophiesScript >::CreateActiveEntityScript(const CScriptThing& thing, FableNScriptUInt64 id) { Unexpected(__LINE__); return CreateActiveEntityScript(thing, id); }
bool CScriptBase::IsActiveThreadTerminating() { CHECK((void*)this == (void*)g_script); return g_frame >= g_stopAt; }
void CScriptBase::PostAddScriptedEntities() { CHECK((void*)this == (void*)g_script); Log("post"); }
// A binding: name (through slot 0 of its table), script, Alloc function, flags
void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* binding)
{
    CEntityScriptBinding<NScript::CV_IntroductionToTrophiesScript >* b = (CEntityScriptBinding<NScript::CV_IntroductionToTrophiesScript >*)binding; const char* alloc = "?";
    CHECK((void*)this == (void*)g_script && b->PParentScript == g_script && b->ClassAllocValid && &binding->GetEntityScriptName() == &b->EntityScriptName);
    if (b->ClassAllocFunc == &NScript::CV_IntroductionToTrophiesScript::CBriarRose::Alloc) alloc = "CBriarRose";
    if (b->ClassAllocFunc == &NScript::CV_IntroductionToTrophiesScript::CTrophiesIntroWatcher::Alloc) alloc = "CTrophiesIntroWatcher";
    if (b->ClassAllocFunc == &NScript::CV_IntroductionToTrophiesScript::CTrophiesBriarTrophy::Alloc) alloc = "CTrophiesBriarTrophy";
    if (b->ClassAllocFunc == &NScript::CV_IntroductionToTrophiesScript::CTrophiesIntroTable::Alloc) alloc = "CTrophiesIntroTable";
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
    "bind BriarRose CBriarRose 0",
    "bind TrophiesIntroWatcher CTrophiesIntroWatcher 0",
    "bind TrophiesBriarTrophy CTrophiesBriarTrophy 0",
    "bind TrophiesIntroTable CTrophiesIntroTable 0",
    "post",
    "PostAddScriptedEntities",
    "spawn WatchForInsideTavern 0 ",
    "WatchForInsideTavern",
    "spawn WatchForCrowdVolume 0 ",
    "WatchForCrowdVolume",
    "spawn WatchForQuestComplete 0 ",
    "WatchForQuestComplete",
    "frame",
    "frame",
    "ActivateQuest V_TalentlessBard",
    "DeactivateQuestLater ActiveQuest 0",
    0
};
static unsigned char g_memory[0x400];
void Script::Begin() { *(void**)&Game = g_game;  }
static void Reset() { std::memset(g_memory, 0, sizeof(g_memory)); g_lines = g_strings = g_held = g_things = g_frame = 0; for (SAnswer* a = g_answers; a->Call; ++a) a->Asked = 0; g_script = (Script*)g_memory; g_script->Begin(); }
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never;
    g_slots[64] = (void*)PostAddScriptedEntities; g_slots[7] = (void*)NewScriptFrame; g_slots[276] = (void*)ActivateQuest; g_slots[281] = (void*)DeactivateQuestLater; g_slots[655] = (void*)GetActiveQuestName;
    for (int j = 0; j < 90; ++j) g_thingSlots[j] = (void*)Never;
    int lines = 0; while (g_expected[lines]) ++lines;
    Reset(); g_script->Run(); int frames = g_frame;                      // to the end: exactly the expected calls
    CHECK(g_lines == lines && g_strings == g_held && g_things == 0);
    for (int n = 0; n < g_lines; ++n) if (n >= lines || std::strcmp(g_log[n], g_expected[n])) { ++g_failed; std::printf("LOG %s\n", g_log[n]); }
    for (int stop = 1; stop <= frames; ++stop) {                        // stopped in a frame: the calls up to it, nothing left behind
        Reset(); g_stopAt = stop; g_script->Run(); int seen = 0;
        for (int k = 0; k < g_lines && k < lines; ++k) { CHECK(!std::strcmp(g_log[k], g_expected[k])); if (!std::strcmp(g_log[k], "frame")) ++seen; }
        CHECK(g_frame == stop && seen == stop && g_strings == g_held && g_things == 0);
    }
    std::printf(g_failed ? "00e9c4b0_TEST FAIL\n" : "00e9c4b0_TEST PASS\n");
    return g_failed;
}
