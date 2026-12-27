// Behaviour test for 0x00D80E40 CQ_HeroSoulsBriarScript::Main: runs the row's own function to its end and stopped at every frame; the bindings, their names and the threads are read back through the class tables in the row's object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>
#include "engine/C3DVector.h"

#include "engine/C3DVector.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
void* __cdecl operator new(unsigned int size);
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);
void __fastcall AddLogbookStoryEntryString(const CCharString& tag);
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
class CScriptDataBase;
class CEntityScriptBase;
#include "engine/CCountedPointer.h"
#include "engine/CEntityScriptBinding.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
struct CQ_SunnyvaleMasterData {
    unsigned char _pad0[0x65];
    bool KilledBriar;
    unsigned char _pad66[0x6c - 0x66];
    long DeliveredSoul;
};
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"
namespace NScript {
}
#include "engine/CScriptBase.h"
namespace NScript {
class CQ_HeroSoulsBriarScript : public CScriptBase {
public:
    struct CBriarRose { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_HeroSoulsBriarScript& parent, CScriptDataBase* data, const CScriptThing& thing); };
    struct CBRIAR_ROSE_IMPOSTER { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_HeroSoulsBriarScript& parent, CScriptDataBase* data, const CScriptThing& thing); };
    struct CHSB_MagicBarrier { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_HeroSoulsBriarScript& parent, CScriptDataBase* data, const CScriptThing& thing); };
    CGameScriptInterface*   Game;
    CQ_SunnyvaleMasterData* PMasterData;
    bool                    PlayedBriarCS;
    unsigned char           _pad49[0x70 - 0x49];
    bool                    KickOffQuestStartScreen;
    void Main();
    void PlayCutscene(CCharString name);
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
static SAnswer g_answers[] = { { "IsRegionLoaded", "NorthernWastes3", "110", 0 }, { 0, 0, 0, 0 } };
static bool Answer(const char* call, const char* argument = "")
{
    for (SAnswer* a = g_answers; a->Call; ++a)
        if (!std::strcmp(a->Call, call) && !std::strcmp(a->Argument, argument)) { int n = (int)std::strlen(a->Values); int i = a->Asked++; return a->Values[i < n ? i : n - 1] == '1'; }
    Unexpected(__LINE__); return false;
}
static int g_asked = 0;
static long Number(const char* call) { ++g_asked; if (!std::strcmp(call, "EntityGetBossPhase")) return g_frame < 8 ? 0 : g_frame < 10 ? 1 : 2; if (!std::strcmp(call, "GetHealth")) return 100; return 7; }
// Things: made objects carry their name in the second word
static void* g_thingSlots[90]; static void* g_hero[3];
static void* Make(void** thing, const char* name) { thing[0] = g_thingSlots; thing[1] = (void*)name; thing[2] = 0; return thing; }
static const char* Name(const CScriptThing& thing) { return ((const char* const*)&thing)[1]; }
CScriptThing::~CScriptThing() { --g_things; }
const CCharString& CScriptThing::GetName() const { Unexpected(__LINE__); return *(const CCharString*)0; }
CCharString CScriptThing::GetDefName() const { Unexpected(__LINE__); return GetDefName(); }
CCharString CScriptThing::GetDataString() const { Unexpected(__LINE__); return GetDataString(); }
void CScriptThing::SetDataString(const CCharString& a0) STUB
C3DVector CScriptThing::GetFocalPos() const { Unexpected(__LINE__); return GetFocalPos(); }
const C3DVector& CScriptThing::GetPos() const { Unexpected(__LINE__); return *(const C3DVector*)0; }
C3DVector CScriptThing::GetHomePos() const { Unexpected(__LINE__); return GetHomePos(); }
CCharString CScriptThing::GetCurrentMapName() const { Unexpected(__LINE__); return GetCurrentMapName(); }
CCharString CScriptThing::GetHomeMapName() const { Unexpected(__LINE__); return GetHomeMapName(); }
float CScriptThing::GetAngleXY() const STUBR(0)
CThing* CScriptThing::GetPThing() const STUBR(0)
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { Unexpected(__LINE__); return GetPThingUniqueID(); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { Unexpected(__LINE__); return GetCurrentStateGroupType(); }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { Unexpected(__LINE__); return GetCurrentScriptPriority(); }
bool CScriptThing::IsSneaking() const STUBR(0)
bool CScriptThing::IsAwareOfHero() const STUBR(0)
bool CScriptThing::MsgIsTriggeredBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsKilledBy(const CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoKilledMe() const { Unexpected(__LINE__); return MsgWhoKilledMe(); }
bool CScriptThing::MsgIsUsedBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString& a0, const CCharString& a1) const STUBR(0)
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString& a0, float& a1) const STUBR(0)
CScriptThing CScriptThing::MsgWhoHitMe() const { Unexpected(__LINE__); return MsgWhoHitMe(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { Unexpected(__LINE__); return MsgWhoTalkedToMe(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { Unexpected(__LINE__); return MsgWhoExpressedToMe(); }
long CScriptThing::MsgHowLongWasExpressionPerformed() const STUBR(0)
bool CScriptThing::MsgIsKnockedOutBy(const CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { Unexpected(__LINE__); return MsgWhoKnockedMeOut(); }
bool CScriptThing::MsgReceivedMoney(long& a0) const STUBR(0)
bool CScriptThing::MsgIsPresentedWithItem(CCharString& a0) const STUBR(0)
bool CScriptThing::MsgReceivedInventoryItem() const STUBR(0)
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility a0) const STUBR(0)
bool CScriptThing::MsgPerformedAnySpecialAbility() const STUBR(0)
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const STUBR(0)
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const STUBR(0)
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility a0, const CCharString& a1) const STUBR(0)
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgOpenedChest() const STUBR(0)
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const STUBR(0)
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const STUBR(0)
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const STUBR(0)
bool CScriptThing::MsgHitFriendWithRangedWeapon() const STUBR(0)
bool CScriptThing::MsgHitEnemyWithBareHands() const STUBR(0)
bool CScriptThing::MsgHitFriendWithBareHands() const STUBR(0)
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const STUBR(0)
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const STUBR(0)
bool CScriptThing::MsgTalkedToAnyone() const STUBR(0)
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >& a0) const STUBR(0)
bool CScriptThing::MsgPerformedFlourish() const STUBR(0)
bool CScriptThing::MsgPerformedSuccessfulFlourish() const STUBR(0)
bool CScriptThing::MsgOnMoralityChanged(long& a0) const STUBR(0)
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsKicked() const STUBR(0)
bool CScriptThing::IsUnconscious() const STUBR(0)
bool CScriptThing::IsUsable() const STUBR(0)
bool CScriptThing::IsBeingCarriedBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::IsOpenDoor() const STUBR(0)
bool CScriptThing::IsSummonedCreature() const STUBR(0)
void CScriptThing::SetAsUsable(bool a0) STUB
void CScriptThing::SetFriendsWithEverythingFlag(bool a0) STUB
bool CScriptThing::GetActivationTriggerStatus() const STUBR(0)
void CScriptThing::SetActivationTriggerStatus(bool a0) STUB
void CScriptThing::SetToKillOnLevelUnload(bool a0) STUB
void CScriptThing::UpdateThingAttachment() STUB
void CScriptThing::IncrementScriptCounter() STUB
void CScriptThing::DecrementScriptCounter() STUB
long CScriptThing::GetScriptCounter() STUBR(0)
bool CScriptThing::IsAlive() const STUBR(0)
bool CScriptThing::IsDead() const STUBR(0)
bool CScriptThing::IsNull() const STUBR(0)
bool CScriptThing::IsEqualTo(const CScriptThing& a0) const STUBR(0)

static unsigned char g_master[0x400];
CDefPointer<const CScriptDef> pGlobalScriptDef;
static unsigned char g_def[0x1000];
struct Script : public NScript::CQ_HeroSoulsBriarScript { void Run() { NScript::CQ_HeroSoulsBriarScript::Main(); } void Frame(); void Begin(); bool Done(); };
static Script* g_script;
static void EachFrame() { g_script->Frame(); }
void Script::Frame() { if (g_frame == 2) { PlayedBriarCS = true; } if (g_frame == 6) { KickOffQuestStartScreen = true; } if (g_frame == 12) { PMasterData->KilledBriar = true; } }
bool Script::Done() { return PMasterData->DeliveredSoul == 1; }   // the members Main writes
static void __fastcall PostAddScriptedEntities(void* self, int) { CHECK(self == g_game); Log("PostAddScriptedEntities"); }
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); Log("frame"); ++g_frame; EachFrame(); }
static void __fastcall SetQuestCardObjective(void* self, int, const CCharString& a0, const CCharString& a1, const CCharString& a2, const CCharString& a3) { CHECK(self == g_game); Log("SetQuestCardObjective %s %s %s %s", Text(a0), Text(a1), Text(a2), Text(a3)); }
static void __fastcall ActivateQuest(void* self, int, const CCharString& a0) { CHECK(self == g_game); Log("ActivateQuest %s", Text(a0)); }
static void __fastcall AutoSaveQuestStart(void* self, int) { CHECK(self == g_game); Log("AutoSaveQuestStart"); }
static void __fastcall FadeScreenIn(void* self, int) { CHECK(self == g_game); Log("FadeScreenIn"); }
static bool __fastcall IsRegionLoaded(void* self, int, const CCharString& a0) { CHECK(self == g_game); bool r = Answer("IsRegionLoaded", Text(a0)); Log("IsRegionLoaded %s = %d", Text(a0), r); return r; }
static void __fastcall Pause(void* self, int, float a0) { CHECK(self == g_game); Log("Pause %g", a0); }
static long __fastcall AddNewConversation(void* self, int, const CScriptThing& a0, int a1, int a2) { CHECK(self == g_game); long r = Number("AddNewConversation"); Log("AddNewConversation %s %d %d = %d", Name(a0), a1 & 0xff, a2 & 0xff, r); return r; }
static void* __fastcall GetHero(void* self, int) { CHECK(self == g_game); return Make(g_hero, "hero"); }
static void __fastcall AddLineToConversation(void* self, int, int a0, const CCharString& a1, int a2, const CScriptThing& a3, const CScriptThing& a4) { CHECK(self == g_game); Log("AddLineToConversation %d %s %d %s %s", a0, Text(a1), a2 & 0xff, Name(a3), Name(a4)); }
static void __fastcall SetTeleportingAsActive(void* self, int, int a0) { CHECK(self == g_game); Log("SetTeleportingAsActive %d", a0 & 0xff); }
static void* __fastcall GetThingWithScriptName(void* self, int, void* out, const CCharString& a0) { CHECK(self == g_game); Log("GetThingWithScriptName %s", Text(a0)); ++g_things; return Make((void**)out, Text(a0)); }
static long __fastcall EntityGetBossPhase(void* self, int, const CScriptThing& a0) { CHECK(self == g_game); long r = Number("EntityGetBossPhase"); Log("EntityGetBossPhase %s = %d", Name(a0), r); return r; }
static float __fastcall GetHealth(void* self, int, const CScriptThing& a0) { CHECK(self == g_game); float r = (float)Number("GetHealth"); Log("GetHealth %s = %g", Name(a0), r); return r; }
static void __fastcall DeactivateQuest(void* self, int, const CCharString& a0, int a1) { CHECK(self == g_game); Log("DeactivateQuest %s %d", Text(a0), a1); }
static void __fastcall GiveHeroMorality(void* self, int, float a0) { CHECK(self == g_game); Log("GiveHeroMorality %g", a0); }
static void __fastcall SetQuestAsCompleted(void* self, int, const CCharString& a0, int a1, int a2, int a3) { CHECK(self == g_game); Log("SetQuestAsCompleted %s %d %d %d", Text(a0), a1 & 0xff, a2 & 0xff, a3 & 0xff); }
static void* __fastcall GetActiveQuestName(void* self, int, void* out) { CHECK(self == g_game); ++g_strings; *(const void**)out = Str("ActiveQuest"); return out; }
void NScript::CQ_HeroSoulsBriarScript::PlayCutscene(CCharString a0) { Log("PlayCutscene %s", Text(a0)); CHECK((void*)this == (void*)g_script); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_HeroSoulsBriarScript::CBriarRose::Alloc(NScript::CQ_HeroSoulsBriarScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_HeroSoulsBriarScript::CBRIAR_ROSE_IMPOSTER::Alloc(NScript::CQ_HeroSoulsBriarScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_HeroSoulsBriarScript::CHSB_MagicBarrier::Alloc(NScript::CQ_HeroSoulsBriarScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
void __fastcall AddLogbookStoryEntryString(const CCharString& a0) { Log("AddLogbookStoryEntryString %s", Text(a0)); }
template <> CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<NScript::CQ_HeroSoulsBriarScript >::CreateActiveEntityScript(const CScriptThing& thing, FableNScriptUInt64 id) { Unexpected(__LINE__); return CreateActiveEntityScript(thing, id); }
bool CScriptBase::IsActiveThreadTerminating() { CHECK((void*)this == (void*)g_script); return g_frame >= g_stopAt; }
void CScriptBase::PostAddScriptedEntities() { CHECK((void*)this == (void*)g_script); Log("post"); }
// A binding: name (through slot 0 of its table), script, Alloc function, flags
void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* binding)
{
    CEntityScriptBinding<NScript::CQ_HeroSoulsBriarScript >* b = (CEntityScriptBinding<NScript::CQ_HeroSoulsBriarScript >*)binding; const char* alloc = "?";
    CHECK((void*)this == (void*)g_script && b->PParentScript == g_script && b->ClassAllocValid && &binding->GetEntityScriptName() == &b->EntityScriptName);
    if (b->ClassAllocFunc == &NScript::CQ_HeroSoulsBriarScript::CBriarRose::Alloc) alloc = "CBriarRose";
    if (b->ClassAllocFunc == &NScript::CQ_HeroSoulsBriarScript::CBRIAR_ROSE_IMPOSTER::Alloc) alloc = "CBRIAR_ROSE_IMPOSTER";
    if (b->ClassAllocFunc == &NScript::CQ_HeroSoulsBriarScript::CHSB_MagicBarrier::Alloc) alloc = "CHSB_MagicBarrier";
    ++g_held; Log("bind %s %s %d", Text(binding->GetEntityScriptName()), alloc, (int)b->Flags);
}
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
static const char* const g_expected[] = {
    "bind BriarRose CBriarRose 0",
    "bind BRIAR_ROSE_IMPOSTER CBRIAR_ROSE_IMPOSTER 0",
    "bind HSB_MagicBarrier CHSB_MagicBarrier 0",
    "post",
    "PostAddScriptedEntities",
    "frame",
    "frame",
    "SetQuestCardObjective Q_HeroSouls TEXT_QUEST_HERO_SOULS_OBJECTIVE_07 OakvaleMemorialGarden OakBay",
    "ActivateQuest Q_HeroSoulsMother",
    "AutoSaveQuestStart",
    "FadeScreenIn",
    "IsRegionLoaded NorthernWastes3 = 1",
    "frame",
    "IsRegionLoaded NorthernWastes3 = 1",
    "frame",
    "IsRegionLoaded NorthernWastes3 = 0",
    "Pause 1",
    "AddNewConversation hero 0 0 = 7",
    "AddLineToConversation 7 TEXT_QST_B04_JACK_MSG_SECOND_SOUL 0 hero hero",
    "SetQuestCardObjective Q_HeroSouls TEXT_QUEST_HERO_SOULS_OBJECTIVE_07 OakvaleMemorialGarden OakBay",
    "frame",
    "frame",
    "SetTeleportingAsActive 0",
    "GetThingWithScriptName BriarRose",
    "EntityGetBossPhase BriarRose = 0",
    "GetHealth BriarRose = 100",
    "frame",
    "EntityGetBossPhase BriarRose = 0",
    "GetHealth BriarRose = 100",
    "frame",
    "EntityGetBossPhase BriarRose = 1",
    "Pause 4",
    "AddNewConversation hero 0 0 = 7",
    "AddLineToConversation 7 TEXT_QST_B04_JACK_MSG_BRIAR_TAUNT_10 0 hero hero",
    "EntityGetBossPhase BriarRose = 1",
    "GetHealth BriarRose = 100",
    "frame",
    "EntityGetBossPhase BriarRose = 1",
    "GetHealth BriarRose = 100",
    "frame",
    "EntityGetBossPhase BriarRose = 2",
    "AddNewConversation hero 0 0 = 7",
    "AddLineToConversation 7 TEXT_QST_B04_JACK_MSG_BRIAR_TAUNT_20 0 hero hero",
    "frame",
    "frame",
    "SetTeleportingAsActive 1",
    "PlayCutscene CS_HEROSOULS_SOUL3_INTRO_JACK",
    "DeactivateQuest Q_HeroSoulsBriarMagicBarrier 0",
    "AddLogbookStoryEntryString TEXT_QST_LOG_STORY_PLATINUM_365",
    "GiveHeroMorality 25",
    "SetQuestCardObjective Q_HeroSouls TEXT_QUEST_HERO_SOULS_OBJECTIVE_11 HeroGuildComplexInside HeroGuildComplexInside",
    "SetQuestAsCompleted ActiveQuest 1 1 1",
    "FadeScreenIn",
    0
};
static unsigned char g_memory[0x400];
void Script::Begin() { *(void**)&Game = g_game; *(void**)&PMasterData = g_master; std::memset(g_master, 0, sizeof(g_master)); *(void**)&pGlobalScriptDef = g_def; ((CScriptDef*)g_def)->HS_GoodSoulTaken = 25; }
static void Reset() { std::memset(g_memory, 0, sizeof(g_memory)); g_lines = g_strings = g_held = g_things = g_frame = 0; for (SAnswer* a = g_answers; a->Call; ++a) a->Asked = 0; g_script = (Script*)g_memory; g_script->Begin(); g_asked = 0; }
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never;
    g_slots[64] = (void*)PostAddScriptedEntities; g_slots[7] = (void*)NewScriptFrame; g_slots[296] = (void*)SetQuestCardObjective; g_slots[276] = (void*)ActivateQuest; g_slots[704] = (void*)AutoSaveQuestStart; g_slots[374] = (void*)FadeScreenIn; g_slots[12] = (void*)IsRegionLoaded; g_slots[376] = (void*)Pause; g_slots[364] = (void*)AddNewConversation; g_slots[70] = (void*)GetHero; g_slots[366] = (void*)AddLineToConversation; g_slots[565] = (void*)SetTeleportingAsActive; g_slots[72] = (void*)GetThingWithScriptName; g_slots[522] = (void*)EntityGetBossPhase; g_slots[264] = (void*)GetHealth; g_slots[280] = (void*)DeactivateQuest; g_slots[156] = (void*)GiveHeroMorality; g_slots[288] = (void*)SetQuestAsCompleted; g_slots[655] = (void*)GetActiveQuestName;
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
    *(void**)&pGlobalScriptDef = 0;
    std::printf(g_failed ? "00d80e40_TEST FAIL\n" : "00d80e40_TEST PASS\n");
    return g_failed;
}
