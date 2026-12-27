// Behaviour test for 0x00EC3D40 CV_RockTrollFirstEncounterScript::Main: runs the row's own function to its end and stopped at every frame; the bindings, their names and the threads are read back through the class tables in the row's object.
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
    CCharString();
    CCharString(const char* text, long length = -1);
    CCharString(const CCharString& other);
    ~CCharString();
};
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
    virtual void Init();
    virtual void Main() = 0;
    unsigned char _body[0x3c];
    bool IsActiveThreadTerminating();
    void AddSpawnedFunction(CSpawnedFuncBase* func, const CCharString& regionName);
    void AddEntityScriptBinding(CEntityScriptBindingBase* binding);
    void PostAddScriptedEntities();
    FABLE_FORCEINLINE void SpawnFunction(CSpawnedFuncBase* func, const char* regionName = "") { AddSpawnedFunction(func, CCharString(regionName)); }
};
namespace NScript {
class CV_RockTrollFirstEncounterScript : public CScriptBase {
public:
    class CM_RTFERockTrollTrigger {
    public:
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_RockTrollFirstEncounterScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    class CRTFE_RockTroll {
    public:
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_RockTrollFirstEncounterScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    class CRTFE_Sparrow {
    public:
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_RockTrollFirstEncounterScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    CGameScriptInterface* Game;
    void* PMasterData;
    bool MissionSucceeded;
    bool MissionFailed;
    bool MissionOver;
    bool TrollAlive;
    bool TrollAwake;
    bool Activated;
    bool RockTrollTriggered;
    long RockTrollHealthBarID;
    bool PlayedExhumeCutScene;
    bool AddedItemsToRockTroll;
    virtual void Main();
    void WatchForRegionExit();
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
CCharString::CCharString() { ++g_strings; *(const void**)this = Str(""); }
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots };
// Answers of the questions: a row of 0 and 1 for each, the last one stays
struct SAnswer { const char* Call; const char* Argument; const char* Values; int Asked; };
static SAnswer g_answers[] = { { "IsRegionLoaded", "Witchwood1", "001", 0 }, { "MsgOnRegionLoaded", "", "001", 0 }, { 0, 0, 0, 0 } };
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
struct Script : public NScript::CV_RockTrollFirstEncounterScript { void Run() { NScript::CV_RockTrollFirstEncounterScript::Main(); } void Frame(); void Begin(); bool Done(); };
static Script* g_script;
static void EachFrame() { g_script->Frame(); }
void Script::Frame() { if (g_frame == 4) { MissionOver = true; } }
bool Script::Done() { return Activated; }   // the members Main writes
static void __fastcall PostAddScriptedEntities(void* self, int) { CHECK(self == g_game); Log("PostAddScriptedEntities"); }
static bool __fastcall IsRegionLoaded(void* self, int, const CCharString& a0) { CHECK(self == g_game); bool r = Answer("IsRegionLoaded", Text(a0)); Log("IsRegionLoaded %s = %d", Text(a0), r); return r; }
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); Log("frame"); ++g_frame; EachFrame(); }
static void __fastcall ActivateQuest(void* self, int, const CCharString& a0) { CHECK(self == g_game); Log("ActivateQuest %s", Text(a0)); }
static void __fastcall RemoveQuestInfoElement(void* self, int, int a0) { CHECK(self == g_game); Log("RemoveQuestInfoElement %d", a0); }
static void __fastcall DisplayQuestInfo(void* self, int, int a0) { CHECK(self == g_game); Log("DisplayQuestInfo %d", a0 & 0xff); }
static bool __fastcall MsgOnRegionLoaded(void* self, int, CCharString& a0) { CHECK(self == g_game); bool r = Answer("MsgOnRegionLoaded"); if (r) *(const void**)&a0 = Str("Witchwood1"); Log("MsgOnRegionLoaded = %d", r); return r; }
static void __fastcall SetCreatureGeneratorsEnabled(void* self, int, const CCharString& a0, int a1) { CHECK(self == g_game); Log("SetCreatureGeneratorsEnabled %s %d", Text(a0), a1 & 0xff); }
static void __fastcall DeactivateQuestLater(void* self, int, const CCharString& a0, int a1) { CHECK(self == g_game); Log("DeactivateQuestLater %s %d", Text(a0), a1); }
static void* __fastcall GetActiveQuestName(void* self, int, void* out) { CHECK(self == g_game); ++g_strings; *(const void**)out = Str("ActiveQuest"); return out; }
void NScript::CV_RockTrollFirstEncounterScript::WatchForRegionExit() { Log("WatchForRegionExit"); CHECK((void*)this == (void*)g_script); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CV_RockTrollFirstEncounterScript::CRTFE_Sparrow::Alloc(NScript::CV_RockTrollFirstEncounterScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CV_RockTrollFirstEncounterScript::CRTFE_RockTroll::Alloc(NScript::CV_RockTrollFirstEncounterScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CV_RockTrollFirstEncounterScript::CM_RTFERockTrollTrigger::Alloc(NScript::CV_RockTrollFirstEncounterScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
template <> CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<NScript::CV_RockTrollFirstEncounterScript >::CreateActiveEntityScript(const CScriptThing& thing, FableNScriptUInt64 id) { Unexpected(__LINE__); return CreateActiveEntityScript(thing, id); }
bool CScriptBase::IsActiveThreadTerminating() { CHECK((void*)this == (void*)g_script); return g_frame >= g_stopAt; }
void CScriptBase::PostAddScriptedEntities() { CHECK((void*)this == (void*)g_script); Log("post"); }
// A binding: name (through slot 0 of its table), script, Alloc function, flags
void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* binding)
{
    CEntityScriptBinding<NScript::CV_RockTrollFirstEncounterScript >* b = (CEntityScriptBinding<NScript::CV_RockTrollFirstEncounterScript >*)binding; const char* alloc = "?";
    CHECK((void*)this == (void*)g_script && b->PParentScript == g_script && b->ClassAllocValid && &binding->GetEntityScriptName() == &b->EntityScriptName);
    if (b->ClassAllocFunc == &NScript::CV_RockTrollFirstEncounterScript::CRTFE_Sparrow::Alloc) alloc = "CRTFE_Sparrow";
    if (b->ClassAllocFunc == &NScript::CV_RockTrollFirstEncounterScript::CRTFE_RockTroll::Alloc) alloc = "CRTFE_RockTroll";
    if (b->ClassAllocFunc == &NScript::CV_RockTrollFirstEncounterScript::CM_RTFERockTrollTrigger::Alloc) alloc = "CM_RTFERockTrollTrigger";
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
    "bind RTFE_Sparrow CRTFE_Sparrow 0",
    "bind RTFE_RockTroll CRTFE_RockTroll 0",
    "bind M_RTFERockTrollTrigger CM_RTFERockTrollTrigger 0",
    "post",
    "PostAddScriptedEntities",
    "IsRegionLoaded Witchwood1 = 0",
    "frame",
    "IsRegionLoaded Witchwood1 = 0",
    "frame",
    "IsRegionLoaded Witchwood1 = 1",
    "spawn WatchForRegionExit 0 ",
    "WatchForRegionExit",
    "ActivateQuest V_RockTrollFirstEncounter_Activate",
    "frame",
    "frame",
    "RemoveQuestInfoElement 0",
    "DisplayQuestInfo 0",
    "MsgOnRegionLoaded = 0",
    "frame",
    "MsgOnRegionLoaded = 0",
    "frame",
    "MsgOnRegionLoaded = 1",
    "SetCreatureGeneratorsEnabled Witchwood1 1",
    "DeactivateQuestLater V_RockTrollFirstEncounter_Activate 0",
    "DeactivateQuestLater ActiveQuest 0",
    0
};
static unsigned char g_memory[0x400];
void Script::Begin() { *(void**)&Game = g_game;  }
static void Reset() { std::memset(g_memory, 0, sizeof(g_memory)); g_lines = g_strings = g_held = g_things = g_frame = 0; for (SAnswer* a = g_answers; a->Call; ++a) a->Asked = 0; g_script = (Script*)g_memory; g_script->Begin(); }
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never;
    g_slots[64] = (void*)PostAddScriptedEntities; g_slots[12] = (void*)IsRegionLoaded; g_slots[7] = (void*)NewScriptFrame; g_slots[276] = (void*)ActivateQuest; g_slots[338] = (void*)RemoveQuestInfoElement; g_slots[321] = (void*)DisplayQuestInfo; g_slots[22] = (void*)MsgOnRegionLoaded; g_slots[558] = (void*)SetCreatureGeneratorsEnabled; g_slots[281] = (void*)DeactivateQuestLater; g_slots[655] = (void*)GetActiveQuestName;
    for (int j = 0; j < 90; ++j) g_thingSlots[j] = (void*)Never;
    int lines = 0; while (g_expected[lines]) ++lines;
    Reset(); g_script->Run(); int frames = g_frame;                      // to the end: exactly the expected calls
    CHECK(g_lines == lines && g_strings == g_held && g_things == 0 && g_script->Done());
    for (int n = 0; n < g_lines; ++n) if (n >= lines || std::strcmp(g_log[n], g_expected[n])) { ++g_failed; std::printf("LOG %s\n", g_log[n]); }
    for (int stop = 1; stop <= frames; ++stop) {                        // stopped in a frame: the calls up to it, nothing left behind
        Reset(); g_stopAt = stop; g_script->Run(); int seen = 0;
        for (int k = 0; k < g_lines && k < lines; ++k) { CHECK(!std::strcmp(g_log[k], g_expected[k])); if (!std::strcmp(g_log[k], "frame")) ++seen; }
        CHECK(g_frame == stop && seen == stop && g_strings == g_held && g_things == 0);
    }
    std::printf(g_failed ? "00ec3d40_TEST FAIL\n" : "00ec3d40_TEST PASS\n");
    return g_failed;
}
