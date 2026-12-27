// Behaviour test for 0x00DF13A0 CQ_SummoningTheShipScript::Main: runs the row's own function to its end and stopped at every frame; the bindings, their names and the threads are read back through the class tables in the row's object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>

class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);
    CCharString(const CCharString& other);
    ~CCharString();
};
void* __cdecl operator new(unsigned int size);
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
class CScriptThing;
class CScriptDataBase;
class CEntityScriptBase;
class CActiveEntityScriptBase;
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CEntityScriptBinding.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
namespace NScript {
}
#include "engine/CScriptBase.h"
namespace NScript {
class CQ_SummoningTheShipScript : public CScriptBase { public:
    struct CSTS_BriarRose {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_SummoningTheShipScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    struct CSummonerAttacker {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_SummoningTheShipScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    struct CSummonerMinion {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_SummoningTheShipScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    struct CFireHeartHolder {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_SummoningTheShipScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    struct CFireHeart {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_SummoningTheShipScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    struct CM_ActivateLighthouse {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_SummoningTheShipScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    CGameScriptInterface* GSI;
    void*                 Data;
    void Main();
    void DoMission();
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
struct Script : public NScript::CQ_SummoningTheShipScript { void Run() { NScript::CQ_SummoningTheShipScript::Main(); } void Frame(); void Begin(); };
static Script* g_script;
static void EachFrame() { g_script->Frame(); }
void Script::Frame() { }
static void __fastcall PostAddScriptedEntities(void* self, int) { CHECK(self == g_game); Log("PostAddScriptedEntities"); }
void NScript::CQ_SummoningTheShipScript::DoMission() { Log("DoMission"); CHECK((void*)this == (void*)g_script); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_SummoningTheShipScript::CSTS_BriarRose::Alloc(NScript::CQ_SummoningTheShipScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_SummoningTheShipScript::CSummonerAttacker::Alloc(NScript::CQ_SummoningTheShipScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_SummoningTheShipScript::CSummonerMinion::Alloc(NScript::CQ_SummoningTheShipScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_SummoningTheShipScript::CFireHeartHolder::Alloc(NScript::CQ_SummoningTheShipScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_SummoningTheShipScript::CFireHeart::Alloc(NScript::CQ_SummoningTheShipScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_SummoningTheShipScript::CM_ActivateLighthouse::Alloc(NScript::CQ_SummoningTheShipScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
template <> CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<NScript::CQ_SummoningTheShipScript >::CreateActiveEntityScript(const CScriptThing& thing, FableNScriptUInt64 id) { Unexpected(__LINE__); return CreateActiveEntityScript(thing, id); }
//bool CScriptBase::IsActiveThreadTerminating() { CHECK((void*)this == (void*)g_script); return g_frame >= g_stopAt; }
void CScriptBase::PostAddScriptedEntities() { CHECK((void*)this == (void*)g_script); Log("post"); }
// A binding: name (through slot 0 of its table), script, Alloc function, flags
void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* binding)
{
    CEntityScriptBinding<NScript::CQ_SummoningTheShipScript >* b = (CEntityScriptBinding<NScript::CQ_SummoningTheShipScript >*)binding; const char* alloc = "?";
    CHECK((void*)this == (void*)g_script && b->PParentScript == g_script && b->ClassAllocValid && &binding->GetEntityScriptName() == &b->EntityScriptName);
    if (b->ClassAllocFunc == &NScript::CQ_SummoningTheShipScript::CSTS_BriarRose::Alloc) alloc = "CSTS_BriarRose";
    if (b->ClassAllocFunc == &NScript::CQ_SummoningTheShipScript::CSummonerAttacker::Alloc) alloc = "CSummonerAttacker";
    if (b->ClassAllocFunc == &NScript::CQ_SummoningTheShipScript::CSummonerMinion::Alloc) alloc = "CSummonerMinion";
    if (b->ClassAllocFunc == &NScript::CQ_SummoningTheShipScript::CFireHeartHolder::Alloc) alloc = "CFireHeartHolder";
    if (b->ClassAllocFunc == &NScript::CQ_SummoningTheShipScript::CFireHeart::Alloc) alloc = "CFireHeart";
    if (b->ClassAllocFunc == &NScript::CQ_SummoningTheShipScript::CM_ActivateLighthouse::Alloc) alloc = "CM_ActivateLighthouse";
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
    "bind STS_BriarRose CSTS_BriarRose 0",
    "bind SummonerAttacker CSummonerAttacker 0",
    "bind SummonerMinion CSummonerMinion 0",
    "bind FireHeartHolder CFireHeartHolder 0",
    "bind FireHeart CFireHeart 0",
    "bind M_ActivateLighthouse CM_ActivateLighthouse 0",
    "post",
    "PostAddScriptedEntities",
    "spawn DoMission 0 ",
    "DoMission",
    0
};
static unsigned char g_memory[0x400];
void Script::Begin() { *(void**)&GSI = g_game;  }
static void Reset() { std::memset(g_memory, 0, sizeof(g_memory)); g_lines = g_strings = g_held = g_things = g_frame = 0; for (SAnswer* a = g_answers; a->Call; ++a) a->Asked = 0; g_script = (Script*)g_memory; g_script->Begin(); }
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never;
    g_slots[64] = (void*)PostAddScriptedEntities;
    int lines = 0; while (g_expected[lines]) ++lines;
    Reset(); g_script->Run(); int frames = g_frame;                      // to the end: exactly the expected calls
    CHECK(g_lines == lines && g_strings == g_held && g_things == 0);
    for (int n = 0; n < g_lines; ++n) if (n >= lines || std::strcmp(g_log[n], g_expected[n])) { ++g_failed; std::printf("LOG %s\n", g_log[n]); }
    for (int stop = 1; stop <= frames; ++stop) {                        // stopped in a frame: the calls up to it, nothing left behind
        Reset(); g_stopAt = stop; g_script->Run(); int seen = 0;
        for (int k = 0; k < g_lines && k < lines; ++k) { CHECK(!std::strcmp(g_log[k], g_expected[k])); if (!std::strcmp(g_log[k], "frame")) ++seen; }
        CHECK(g_frame == stop && seen == stop && g_strings == g_held && g_things == 0);
    }
    std::printf(g_failed ? "00df13a0_TEST FAIL\n" : "00df13a0_TEST PASS\n");
    return g_failed;
}
