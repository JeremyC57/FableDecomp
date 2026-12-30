// Behaviour test for 0x00D87CB0 CQ_HeroSoulsNostroScript::Main: runs the row's own function to its end and stopped at every frame; the bindings, their names and the threads are read back through the class tables in the row's object.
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
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "engine/CCountedPointer.h"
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
#include "engine/CScriptBase.h"
void __fastcall AddLogbookStoryEntryString(const CCharString& text);
struct CNostroMasterData {
    unsigned char _pad[0x68];
    bool NostroDefeated;
};
namespace NScript {
class CQ_HeroSoulsNostroScript : public CScriptBase {
public:
    struct CSummonerToKill { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_HeroSoulsNostroScript& parent, CScriptDataBase* data, const CScriptThing& thing); };
    struct CGuardNearGraveyardPath { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_HeroSoulsNostroScript& parent, CScriptDataBase* data, const CScriptThing& thing); };
    struct CUndeadSoldier { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_HeroSoulsNostroScript& parent, CScriptDataBase* data, const CScriptThing& thing); };
    struct CNostro { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_HeroSoulsNostroScript& parent, CScriptDataBase* data, const CScriptThing& thing); };
    struct CSUMMONED_CREATURE { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_HeroSoulsNostroScript& parent, CScriptDataBase* data, const CScriptThing& thing); };
    CGameScriptInterface* Game;
    CNostroMasterData*    PMasterData;
    unsigned char         _pad_0x48[5];
    bool                  QuestStartScreenShown;
    void Main();
    void PlayCutscene(CCharString name);
    void DealWithCreatureGeneration();
    void WatchForNostroHit();
};
}
using NScript::CQ_HeroSoulsNostroScript;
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
static SAnswer g_answers[] = { { "IsRegionLoaded", "GraveyardCircle", "001", 0 }, { 0, 0, 0, 0 } };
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
struct Script : public NScript::CQ_HeroSoulsNostroScript { void Run() { NScript::CQ_HeroSoulsNostroScript::Main(); } void Frame(); void Begin(); bool Done(); };
static Script* g_script;
static void EachFrame() { g_script->Frame(); }
void Script::Frame() { if (g_frame == 5) { PMasterData->NostroDefeated = true; } }
bool Script::Done() { return QuestStartScreenShown; }   // the members Main writes
static void __fastcall PostAddScriptedEntities(void* self, int) { CHECK(self == g_game); Log("PostAddScriptedEntities"); }
static bool __fastcall IsRegionLoaded(void* self, int, const CCharString& a0) { CHECK(self == g_game); bool r = Answer("IsRegionLoaded", Text(a0)); Log("IsRegionLoaded %s = %d", Text(a0), r); return r; }
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); Log("frame"); ++g_frame; EachFrame(); }
static void __fastcall GiveHeroQuestCardDirectly(void* self, int, const CCharString& a0, const CCharString& a1, int a2) { CHECK(self == g_game); Log("GiveHeroQuestCardDirectly %s %s %d", Text(a0), Text(a1), a2 & 0xff); }
static void* __fastcall GetActiveQuestName(void* self, int, void* out) { CHECK(self == g_game); ++g_strings; *(const void**)out = Str("ActiveQuest"); return out; }
static void __fastcall KickOffQuestStartScreen(void* self, int, const CCharString& a0, int a1, int a2) { CHECK(self == g_game); Log("KickOffQuestStartScreen %s %d %d", Text(a0), a1 & 0xff, a2 & 0xff); }
static void __fastcall SetQuestCardObjective(void* self, int, const CCharString& a0, const CCharString& a1, const CCharString& a2, const CCharString& a3) { CHECK(self == g_game); Log("SetQuestCardObjective %s %s %s %s", Text(a0), Text(a1), Text(a2), Text(a3)); }
static void __fastcall FadeScreenIn(void* self, int) { CHECK(self == g_game); Log("FadeScreenIn"); }
static void __fastcall Pause(void* self, int, float a0) { CHECK(self == g_game); Log("Pause %g", a0); }
static void __fastcall SetQuestAsCompleted(void* self, int, const CCharString& a0, int a1, int a2, int a3) { CHECK(self == g_game); Log("SetQuestAsCompleted %s %d %d %d", Text(a0), a1 & 0xff, a2 & 0xff, a3 & 0xff); }
void NScript::CQ_HeroSoulsNostroScript::WatchForNostroHit() { Log("WatchForNostroHit"); CHECK((void*)this == (void*)g_script); }
void NScript::CQ_HeroSoulsNostroScript::DealWithCreatureGeneration() { Log("DealWithCreatureGeneration"); CHECK((void*)this == (void*)g_script); }
void NScript::CQ_HeroSoulsNostroScript::PlayCutscene(CCharString a0) { Log("PlayCutscene %s", Text(a0)); CHECK((void*)this == (void*)g_script); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_HeroSoulsNostroScript::CSummonerToKill::Alloc(NScript::CQ_HeroSoulsNostroScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_HeroSoulsNostroScript::CGuardNearGraveyardPath::Alloc(NScript::CQ_HeroSoulsNostroScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_HeroSoulsNostroScript::CUndeadSoldier::Alloc(NScript::CQ_HeroSoulsNostroScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_HeroSoulsNostroScript::CNostro::Alloc(NScript::CQ_HeroSoulsNostroScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_HeroSoulsNostroScript::CSUMMONED_CREATURE::Alloc(NScript::CQ_HeroSoulsNostroScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
void __fastcall AddLogbookStoryEntryString(const CCharString& a0) { Log("AddLogbookStoryEntryString %s", Text(a0)); }
template <> CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<NScript::CQ_HeroSoulsNostroScript >::CreateActiveEntityScript(const CScriptThing& thing, FableNScriptUInt64 id) { Unexpected(__LINE__); return CreateActiveEntityScript(thing, id); }
bool CScriptBase::IsActiveThreadTerminating() { CHECK((void*)this == (void*)g_script); return g_frame >= g_stopAt; }
void CScriptBase::PostAddScriptedEntities() { CHECK((void*)this == (void*)g_script); Log("post"); }
// A binding: name (through slot 0 of its table), script, Alloc function, flags
void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* binding)
{
    CEntityScriptBinding<NScript::CQ_HeroSoulsNostroScript >* b = (CEntityScriptBinding<NScript::CQ_HeroSoulsNostroScript >*)binding; const char* alloc = "?";
    CHECK((void*)this == (void*)g_script && b->PParentScript == g_script && b->ClassAllocValid && &binding->GetEntityScriptName() == &b->EntityScriptName);
    if (b->ClassAllocFunc == &NScript::CQ_HeroSoulsNostroScript::CSummonerToKill::Alloc) alloc = "CSummonerToKill";
    if (b->ClassAllocFunc == &NScript::CQ_HeroSoulsNostroScript::CGuardNearGraveyardPath::Alloc) alloc = "CGuardNearGraveyardPath";
    if (b->ClassAllocFunc == &NScript::CQ_HeroSoulsNostroScript::CUndeadSoldier::Alloc) alloc = "CUndeadSoldier";
    if (b->ClassAllocFunc == &NScript::CQ_HeroSoulsNostroScript::CNostro::Alloc) alloc = "CNostro";
    if (b->ClassAllocFunc == &NScript::CQ_HeroSoulsNostroScript::CSUMMONED_CREATURE::Alloc) alloc = "CSUMMONED_CREATURE";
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
    "bind SummonerToKill CSummonerToKill 0",
    "bind GuardNearGraveyardPath CGuardNearGraveyardPath 1",
    "bind UndeadSoldier CUndeadSoldier 0",
    "bind Nostro CNostro 0",
    "bind SUMMONED_CREATURE CSUMMONED_CREATURE 0",
    "post",
    "PostAddScriptedEntities",
    "IsRegionLoaded GraveyardCircle = 0",
    "frame",
    "IsRegionLoaded GraveyardCircle = 0",
    "frame",
    "IsRegionLoaded GraveyardCircle = 1",
    "PlayCutscene CS_HEROSOULS_SOUL3_NOSTRO_START",
    "GiveHeroQuestCardDirectly OBJECT_QUEST_CARD_HERO_SOULS_NOSTRO ActiveQuest 1",
    "KickOffQuestStartScreen ActiveQuest 1 0",
    "SetQuestCardObjective Q_HeroSouls TEXT_QUEST_HERO_SOULS_OBJECTIVE_13 GraveyardCircle Graveyard",
    "spawn DealWithCreatureGeneration 0 ",
    "DealWithCreatureGeneration",
    "spawn WatchForNostroHit 0 ",
    "WatchForNostroHit",
    "FadeScreenIn",
    "frame",
    "frame",
    "frame",
    "Pause 1",
    "PlayCutscene CS_HEROSOULS_SOUL3_NOSTRO_SUCCESS",
    "AddLogbookStoryEntryString TEXT_QST_LOG_STORY_PLATINUM_370",
    "SetQuestAsCompleted ActiveQuest 1 1 1",
    "FadeScreenIn",
    0
};
static unsigned char g_memory[0x400];
void Script::Begin() { *(void**)&Game = g_game; *(void**)&PMasterData = g_master; std::memset(g_master, 0, sizeof(g_master)); }
static void Reset() { std::memset(g_memory, 0, sizeof(g_memory)); g_lines = g_strings = g_held = g_things = g_frame = 0; for (SAnswer* a = g_answers; a->Call; ++a) a->Asked = 0; g_script = (Script*)g_memory; g_script->Begin(); }
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never;
    g_slots[64] = (void*)PostAddScriptedEntities; g_slots[12] = (void*)IsRegionLoaded; g_slots[7] = (void*)NewScriptFrame; g_slots[295] = (void*)GiveHeroQuestCardDirectly; g_slots[655] = (void*)GetActiveQuestName; g_slots[309] = (void*)KickOffQuestStartScreen; g_slots[296] = (void*)SetQuestCardObjective; g_slots[374] = (void*)FadeScreenIn; g_slots[376] = (void*)Pause; g_slots[288] = (void*)SetQuestAsCompleted;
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
    std::printf(g_failed ? "00d87cb0_TEST FAIL\n" : "00d87cb0_TEST PASS\n");
    return g_failed;
}
