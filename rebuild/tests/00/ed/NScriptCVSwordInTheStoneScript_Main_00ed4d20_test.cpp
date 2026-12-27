// Behaviour test for 0x00ED4D20 CV_SwordInTheStoneScript::Main: runs the row's own function to its end and stopped at every frame; the bindings, their names and the threads are read back through the class tables in the row's object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>

#include "fable_compiler.h"
class CCharStringData { public: const char* m_pText; unsigned long m_length; };
class CCharString { public:
    CCharStringData* PStringData;
    CCharString();
    CCharString(const char* text, long length = -1);
    CCharString(const CCharString& other);
    ~CCharString();
    const char* GetPString() const { return PStringData == 0 ? "" : PStringData->m_pText; }
};
extern "C" char* __cdecl strstr(const char* text, const char* pattern);
FABLE_FORCEINLINE bool NameContains(const CCharString& name, const char* text)
{
    CCharString pattern(text, -1);
    return strstr(name.GetPString(), pattern.GetPString()) ? true : false;
}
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
class CGameScriptInterface;
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptBase.h"
namespace NScript {
class CV_SwordInTheStoneScript : public CScriptBase {
public:
    struct CSwordOfStrength {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_SwordInTheStoneScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    struct CSwordCrowd {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CV_SwordInTheStoneScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    CGameScriptInterface* Game;
    unsigned char* PMasterData;
    long SwordRemovalAttemptCount;
    bool SwordCutscene;
    bool CrowdAttemptingToPullSword;
    bool CrowdSwordPullActive;
    bool HeroHasBeenToldSwordLegend;
    bool HeroCongratulated;
    bool CrowdDisperse;
    bool HeroHasTakenSword;
    bool SwordInTheStoneIntroComplete;
    void Main();
    void WatchForSwordPickup();
};
}
using NScript::CV_SwordInTheStoneScript;
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
// The log: one line for every call the script makes
static char g_log[400][160]; static int g_lines = 0;
static void Log(const char* format, ...) { va_list v; va_start(v, format); if (g_lines == 400) Unexpected(__LINE__); _vsnprintf(g_log[g_lines++], 159, format, v); va_end(v); }
static int g_strings = 0, g_held = 0, g_things = 0, g_frame = 0, g_stopAt = 1000;
static const void* Str(const char* text) { static CCharStringData pool[64]; static int next = 0; CCharStringData* s = pool; while (s->m_pText && std::strcmp(s->m_pText, text)) ++s; if (s == pool + 63) Unexpected(__LINE__); s->m_pText = text; return s; }
CCharString::CCharString(const char* text, long) { ++g_strings; *(const void**)this = Str(text); }
CCharString::CCharString(const CCharString& other) { ++g_strings; *(const void**)this = *(const void* const*)&other; }
CCharString::~CCharString() { --g_strings; }
static const char* Text(const CCharString& s) { return s.GetPString(); }
CCharString::CCharString() { ++g_strings; *(const void**)this = Str(""); }
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots };
// Answers of the questions: a row of 0 and 1 for each, the last one stays
struct SAnswer { const char* Call; const char* Argument; const char* Values; int Asked; };
static SAnswer g_answers[] = { { "MsgOnRegionLoaded", "", "001", 0 }, { "IsRegionLoaded", "Witchwood3", "110", 0 }, { 0, 0, 0, 0 } };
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
static unsigned char g_master[0x400];
struct Script : public NScript::CV_SwordInTheStoneScript { void Run() { NScript::CV_SwordInTheStoneScript::Main(); } void Frame(); void Begin(); bool Done(); };
static Script* g_script;
static void EachFrame() { g_script->Frame(); }
void Script::Frame() { if (g_frame == 9) { HeroHasTakenSword = true; } }
bool Script::Done() { return SwordInTheStoneIntroComplete && g_master[0xc7] == 1; }   // the members Main writes
static void __fastcall PostAddScriptedEntities(void* self, int) { CHECK(self == g_game); Log("PostAddScriptedEntities"); }
static bool __fastcall MsgOnRegionLoaded(void* self, int, CCharString& a0) { CHECK(self == g_game); bool r = Answer("MsgOnRegionLoaded"); if (r) *(const void**)&a0 = Str(g_frame < 4 ? "OakBay" : "Witchwood3"); Log("MsgOnRegionLoaded = %d", r); return r; }
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); Log("frame"); ++g_frame; EachFrame(); }
static void __fastcall HeroReceiveMessageFromGuildMaster(void* self, int, const CCharString& a0, const CCharString& a1, int a2, int a3) { CHECK(self == g_game); Log("HeroReceiveMessageFromGuildMaster %s %s %d %d", Text(a0), Text(a1), a2 & 0xff, a3 & 0xff); }
static void __fastcall SetQuestAsCompleted(void* self, int, const CCharString& a0, int a1, int a2, int a3) { CHECK(self == g_game); Log("SetQuestAsCompleted %s %d %d %d", Text(a0), a1 & 0xff, a2 & 0xff, a3 & 0xff); }
static void* __fastcall GetActiveQuestName(void* self, int, void* out) { CHECK(self == g_game); ++g_strings; *(const void**)out = Str("ActiveQuest"); return out; }
static bool __fastcall IsRegionLoaded(void* self, int, const CCharString& a0) { CHECK(self == g_game); bool r = Answer("IsRegionLoaded", Text(a0)); Log("IsRegionLoaded %s = %d", Text(a0), r); return r; }
static void __fastcall DeactivateQuestLater(void* self, int, const CCharString& a0, int a1) { CHECK(self == g_game); Log("DeactivateQuestLater %s %d", Text(a0), a1); }
void NScript::CV_SwordInTheStoneScript::WatchForSwordPickup() { Log("WatchForSwordPickup"); CHECK((void*)this == (void*)g_script); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CV_SwordInTheStoneScript::CSwordOfStrength::Alloc(NScript::CV_SwordInTheStoneScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CV_SwordInTheStoneScript::CSwordCrowd::Alloc(NScript::CV_SwordInTheStoneScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
template <> CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<NScript::CV_SwordInTheStoneScript >::CreateActiveEntityScript(const CScriptThing& thing, FableNScriptUInt64 id) { Unexpected(__LINE__); return CreateActiveEntityScript(thing, id); }
bool CScriptBase::IsActiveThreadTerminating() { CHECK((void*)this == (void*)g_script); return g_frame >= g_stopAt; }
void CScriptBase::PostAddScriptedEntities() { CHECK((void*)this == (void*)g_script); Log("post"); }
// A binding: name (through slot 0 of its table), script, Alloc function, flags
void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* binding)
{
    CEntityScriptBinding<NScript::CV_SwordInTheStoneScript >* b = (CEntityScriptBinding<NScript::CV_SwordInTheStoneScript >*)binding; const char* alloc = "?";
    CHECK((void*)this == (void*)g_script && b->PParentScript == g_script && b->ClassAllocValid && &binding->GetEntityScriptName() == &b->EntityScriptName);
    if (b->ClassAllocFunc == &NScript::CV_SwordInTheStoneScript::CSwordOfStrength::Alloc) alloc = "CSwordOfStrength";
    if (b->ClassAllocFunc == &NScript::CV_SwordInTheStoneScript::CSwordCrowd::Alloc) alloc = "CSwordCrowd";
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
    "bind SwordOfStrength CSwordOfStrength 0",
    "bind SwordCrowd CSwordCrowd 0",
    "post",
    "PostAddScriptedEntities",
    "MsgOnRegionLoaded = 0",
    "frame",
    "MsgOnRegionLoaded = 0",
    "frame",
    "MsgOnRegionLoaded = 1",
    "frame",
    "MsgOnRegionLoaded = 1",
    "frame",
    "MsgOnRegionLoaded = 1",
    "HeroReceiveMessageFromGuildMaster TEXT_QST_062_GM_INTRO  1 1",
    "spawn WatchForSwordPickup 0 ",
    "WatchForSwordPickup",
    "frame",
    "frame",
    "frame",
    "frame",
    "frame",
    "SetQuestAsCompleted ActiveQuest 0 0 0",
    "IsRegionLoaded Witchwood3 = 1",
    "frame",
    "IsRegionLoaded Witchwood3 = 1",
    "frame",
    "IsRegionLoaded Witchwood3 = 0",
    "DeactivateQuestLater ActiveQuest 0",
    0
};
static unsigned char g_memory[0x400];
void Script::Begin() { *(void**)&Game = g_game; *(void**)&PMasterData = g_master; std::memset(g_master, 0, sizeof(g_master)); }
static void Reset() { std::memset(g_memory, 0, sizeof(g_memory)); g_lines = g_strings = g_held = g_things = g_frame = 0; for (SAnswer* a = g_answers; a->Call; ++a) a->Asked = 0; g_script = (Script*)g_memory; g_script->Begin(); }
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never;
    g_slots[64] = (void*)PostAddScriptedEntities; g_slots[22] = (void*)MsgOnRegionLoaded; g_slots[7] = (void*)NewScriptFrame; g_slots[274] = (void*)HeroReceiveMessageFromGuildMaster; g_slots[288] = (void*)SetQuestAsCompleted; g_slots[655] = (void*)GetActiveQuestName; g_slots[12] = (void*)IsRegionLoaded; g_slots[281] = (void*)DeactivateQuestLater;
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
    std::printf(g_failed ? "00ed4d20_TEST FAIL\n" : "00ed4d20_TEST PASS\n");
    return g_failed;
}
