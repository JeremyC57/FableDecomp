// Behaviour test for 0x00D2F7F0 CQ_EndGameBossBattleScript::Main: runs the row's own function to its end and stopped at every frame; the bindings, their names and the threads are read back through the class tables in the row's object.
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
class CGameScriptInterface;
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptBase.h"
namespace NScript {
class CQ_EndGameBossBattleScript : public CScriptBase {
public:
    struct CSwordVoid {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_EndGameBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    struct CEndGameSister {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_EndGameBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    struct CEndGameJackOfBladesBoss {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_EndGameBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    struct CTheRealGuildmaster {
        static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_EndGameBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing);
    };
    CGameScriptInterface* Game;
    void* PMasterData;
    void Main();
    void JackOfBladesBossBattle();
};
}
using NScript::CQ_EndGameBossBattleScript;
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
struct Script : public NScript::CQ_EndGameBossBattleScript { void Run() { NScript::CQ_EndGameBossBattleScript::Main(); } void Frame(); void Begin(); };
static Script* g_script;
static void EachFrame() { g_script->Frame(); }
void Script::Frame() { }
static void __fastcall PostAddScriptedEntities(void* self, int) { CHECK(self == g_game); Log("PostAddScriptedEntities"); }
static void __fastcall GiveHeroQuestCardDirectly(void* self, int, const CCharString& a0, const CCharString& a1, int a2) { CHECK(self == g_game); Log("GiveHeroQuestCardDirectly %s %s %d", Text(a0), Text(a1), a2 & 0xff); }
static void* __fastcall GetActiveQuestName(void* self, int, void* out) { CHECK(self == g_game); ++g_strings; *(const void**)out = Str("ActiveQuest"); return out; }
static void __fastcall ActivateQuest(void* self, int, const CCharString& a0) { CHECK(self == g_game); Log("ActivateQuest %s", Text(a0)); }
void NScript::CQ_EndGameBossBattleScript::JackOfBladesBossBattle() { Log("JackOfBladesBossBattle"); CHECK((void*)this == (void*)g_script); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_EndGameBossBattleScript::CSwordVoid::Alloc(NScript::CQ_EndGameBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_EndGameBossBattleScript::CEndGameSister::Alloc(NScript::CQ_EndGameBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_EndGameBossBattleScript::CEndGameJackOfBladesBoss::Alloc(NScript::CQ_EndGameBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_EndGameBossBattleScript::CTheRealGuildmaster::Alloc(NScript::CQ_EndGameBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
template <> CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<NScript::CQ_EndGameBossBattleScript >::CreateActiveEntityScript(const CScriptThing& thing, FableNScriptUInt64 id) { Unexpected(__LINE__); return CreateActiveEntityScript(thing, id); }
//bool CScriptBase::IsActiveThreadTerminating() { CHECK((void*)this == (void*)g_script); return g_frame >= g_stopAt; }
void CScriptBase::PostAddScriptedEntities() { CHECK((void*)this == (void*)g_script); Log("post"); }
// A binding: name (through slot 0 of its table), script, Alloc function, flags
void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* binding)
{
    CEntityScriptBinding<NScript::CQ_EndGameBossBattleScript >* b = (CEntityScriptBinding<NScript::CQ_EndGameBossBattleScript >*)binding; const char* alloc = "?";
    CHECK((void*)this == (void*)g_script && b->PParentScript == g_script && b->ClassAllocValid && &binding->GetEntityScriptName() == &b->EntityScriptName);
    if (b->ClassAllocFunc == &NScript::CQ_EndGameBossBattleScript::CSwordVoid::Alloc) alloc = "CSwordVoid";
    if (b->ClassAllocFunc == &NScript::CQ_EndGameBossBattleScript::CEndGameSister::Alloc) alloc = "CEndGameSister";
    if (b->ClassAllocFunc == &NScript::CQ_EndGameBossBattleScript::CEndGameJackOfBladesBoss::Alloc) alloc = "CEndGameJackOfBladesBoss";
    if (b->ClassAllocFunc == &NScript::CQ_EndGameBossBattleScript::CTheRealGuildmaster::Alloc) alloc = "CTheRealGuildmaster";
    ++g_held; Log("bind %s %s %d", Text(binding->GetEntityScriptName()), alloc, (int)b->Flags);
}
static const char* const g_expected[] = {
    "bind SwordVoid CSwordVoid 0",
    "bind EndGameSister CEndGameSister 0",
    "bind EndGameJackOfBladesBoss CEndGameJackOfBladesBoss 1",
    "bind TheRealGuildmaster CTheRealGuildmaster 1",
    "post",
    "PostAddScriptedEntities",
    "GiveHeroQuestCardDirectly OBJECT_QUEST_CARD_JACK_FIGHT ActiveQuest 0",
    "ActivateQuest Q_EndGameBossBattleScenery",
    "JackOfBladesBossBattle",
    0
};
static unsigned char g_memory[0x400];
void Script::Begin() { *(void**)&Game = g_game;  }
static void Reset() { std::memset(g_memory, 0, sizeof(g_memory)); g_lines = g_strings = g_held = g_things = g_frame = 0; for (SAnswer* a = g_answers; a->Call; ++a) a->Asked = 0; g_script = (Script*)g_memory; g_script->Begin(); }
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never;
    g_slots[64] = (void*)PostAddScriptedEntities; g_slots[295] = (void*)GiveHeroQuestCardDirectly; g_slots[655] = (void*)GetActiveQuestName; g_slots[276] = (void*)ActivateQuest;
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
    std::printf(g_failed ? "00d2f7f0_TEST FAIL\n" : "00d2f7f0_TEST PASS\n");
    return g_failed;
}
