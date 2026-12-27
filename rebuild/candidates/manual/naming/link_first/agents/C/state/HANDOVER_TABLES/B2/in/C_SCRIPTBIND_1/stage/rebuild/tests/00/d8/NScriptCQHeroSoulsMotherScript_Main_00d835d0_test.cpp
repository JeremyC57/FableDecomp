// Behaviour test for 0x00D835D0 CQ_HeroSoulsMotherScript::Main: runs the row's own function to its end and stopped at every frame; the bindings, their names and the threads are read back through the class tables in the row's object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>
#include "engine/C3DVector.h"

#include "engine/C3DVector.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);
    CCharString(const CCharString& other);
    ~CCharString();
};
void* __cdecl operator new(unsigned int size);
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);
void __fastcall AddLogbookStoryEntryString(const CCharString& tag);
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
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
    bool CollectedSoulFromMother;
};
namespace NScript {
}
#include "engine/CScriptBase.h"
namespace NScript {
class CQ_HeroSoulsMotherScript : public CScriptBase {
public:
    struct CSummonerToKill { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_HeroSoulsMotherScript& parent, CScriptDataBase* data, const CScriptThing& thing); };
    struct CHS_Screamer { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_HeroSoulsMotherScript& parent, CScriptDataBase* data, const CScriptThing& thing); };
    CGameScriptInterface*   Game;
    CQ_SunnyvaleMasterData* PMasterData;
    bool                    PlayedMotherCS;
    unsigned char           _pad49[0x64 - 0x49];
    bool                    QuestStartScreened;
    bool                    GotSuperScreamer;
    void Main();
    void CreateScreamers();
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
static SAnswer g_answers[] = { { "IsRegionLoaded", "OakBay", "001", 0 }, { "IsRegionLoaded", "OakvaleMemorialGarden", "00001", 0 }, { "IsConversationActive", "", "0", 0 }, { "IsDistanceBetweenThingsUnder", "", "001", 0 }, { 0, 0, 0, 0 } };
static bool Answer(const char* call, const char* argument = "")
{
    for (SAnswer* a = g_answers; a->Call; ++a)
        if (!std::strcmp(a->Call, call) && !std::strcmp(a->Argument, argument)) { int n = (int)std::strlen(a->Values); int i = a->Asked++; return a->Values[i < n ? i : n - 1] == '1'; }
    Unexpected(__LINE__); return false;
}
static int g_asked = 0;
static long Number(const char* call) { ++g_asked; return 7; }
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
struct Script : public NScript::CQ_HeroSoulsMotherScript { void Run() { NScript::CQ_HeroSoulsMotherScript::Main(); } void Frame(); void Begin(); bool Done(); };
static Script* g_script;
static void EachFrame() { g_script->Frame(); }
void Script::Frame() { if (g_frame == 9) { PMasterData->CollectedSoulFromMother = true; } }
bool Script::Done() { return PlayedMotherCS && QuestStartScreened; }   // the members Main writes
static void __fastcall PostAddScriptedEntities(void* self, int) { CHECK(self == g_game); Log("PostAddScriptedEntities"); }
static bool __fastcall IsRegionLoaded(void* self, int, const CCharString& a0) { CHECK(self == g_game); bool r = Answer("IsRegionLoaded", Text(a0)); Log("IsRegionLoaded %s = %d", Text(a0), r); return r; }
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); Log("frame"); ++g_frame; EachFrame(); }
static long __fastcall AddNewConversation(void* self, int, const CScriptThing& a0, int a1, int a2) { CHECK(self == g_game); long r = Number("AddNewConversation"); Log("AddNewConversation %s %d %d = %d", Name(a0), a1 & 0xff, a2 & 0xff, r); return r; }
static void* __fastcall GetHero(void* self, int) { CHECK(self == g_game); return Make(g_hero, "hero"); }
static void __fastcall AddLineToConversation(void* self, int, int a0, const CCharString& a1, int a2, const CScriptThing& a3, const CScriptThing& a4) { CHECK(self == g_game); Log("AddLineToConversation %d %s %d %s %s", a0, Text(a1), a2 & 0xff, Name(a3), Name(a4)); }
static void* __fastcall GetThingWithScriptName(void* self, int, void* out, const CCharString& a0) { CHECK(self == g_game); Log("GetThingWithScriptName %s", Text(a0)); ++g_things; return Make((void**)out, Text(a0)); }
static bool __fastcall IsConversationActive(void* self, int, int a0) { CHECK(self == g_game); bool r = Answer("IsConversationActive", ""); Log("IsConversationActive %d = %d", a0, r); return r; }
static void __fastcall GiveHeroQuestCardDirectly(void* self, int, const CCharString& a0, const CCharString& a1, int a2) { CHECK(self == g_game); Log("GiveHeroQuestCardDirectly %s %s %d", Text(a0), Text(a1), a2 & 0xff); }
static void* __fastcall GetActiveQuestName(void* self, int, void* out) { CHECK(self == g_game); ++g_strings; *(const void**)out = Str("ActiveQuest"); return out; }
static void __fastcall KickOffQuestStartScreen(void* self, int, const CCharString& a0, int a1, int a2) { CHECK(self == g_game); Log("KickOffQuestStartScreen %s %d %d", Text(a0), a1 & 0xff, a2 & 0xff); }
static void __fastcall SetQuestCardObjective(void* self, int, const CCharString& a0, const CCharString& a1, const CCharString& a2, const CCharString& a3) { CHECK(self == g_game); Log("SetQuestCardObjective %s %s %s %s", Text(a0), Text(a1), Text(a2), Text(a3)); }
static void __fastcall FadeScreenIn(void* self, int) { CHECK(self == g_game); Log("FadeScreenIn"); }
static void __fastcall Pause(void* self, int, float a0) { CHECK(self == g_game); Log("Pause %g", a0); }
static void __fastcall SetQuestAsCompleted(void* self, int, const CCharString& a0, int a1, int a2, int a3) { CHECK(self == g_game); Log("SetQuestAsCompleted %s %d %d %d", Text(a0), a1 & 0xff, a2 & 0xff, a3 & 0xff); }
void NScript::CQ_HeroSoulsMotherScript::CreateScreamers() { Log("CreateScreamers"); CHECK((void*)this == (void*)g_script); }
void NScript::CQ_HeroSoulsMotherScript::PlayCutscene(CCharString a0) { Log("PlayCutscene %s", Text(a0)); CHECK((void*)this == (void*)g_script); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_HeroSoulsMotherScript::CSummonerToKill::Alloc(NScript::CQ_HeroSoulsMotherScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
CCountedPointer<CEntityScriptBase> __fastcall NScript::CQ_HeroSoulsMotherScript::CHS_Screamer::Alloc(NScript::CQ_HeroSoulsMotherScript& parent, CScriptDataBase* data, const CScriptThing& thing) { Unexpected(__LINE__); return Alloc(parent, data, thing); }
void __fastcall AddLogbookStoryEntryString(const CCharString& a0) { Log("AddLogbookStoryEntryString %s", Text(a0)); }
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance) { bool r = Answer("IsDistanceBetweenThingsUnder"); Log("under %s %s %g = %d", Name(a), Name(b), distance, r); return r; }
template <> CCountedPointer<CActiveEntityScriptBase> CEntityScriptBinding<NScript::CQ_HeroSoulsMotherScript >::CreateActiveEntityScript(const CScriptThing& thing, FableNScriptUInt64 id) { Unexpected(__LINE__); return CreateActiveEntityScript(thing, id); }
bool CScriptBase::IsActiveThreadTerminating() { CHECK((void*)this == (void*)g_script); return g_frame >= g_stopAt; }
void CScriptBase::PostAddScriptedEntities() { CHECK((void*)this == (void*)g_script); Log("post"); }
// A binding: name (through slot 0 of its table), script, Alloc function, flags
void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* binding)
{
    CEntityScriptBinding<NScript::CQ_HeroSoulsMotherScript >* b = (CEntityScriptBinding<NScript::CQ_HeroSoulsMotherScript >*)binding; const char* alloc = "?";
    CHECK((void*)this == (void*)g_script && b->PParentScript == g_script && b->ClassAllocValid && &binding->GetEntityScriptName() == &b->EntityScriptName);
    if (b->ClassAllocFunc == &NScript::CQ_HeroSoulsMotherScript::CSummonerToKill::Alloc) alloc = "CSummonerToKill";
    if (b->ClassAllocFunc == &NScript::CQ_HeroSoulsMotherScript::CHS_Screamer::Alloc) alloc = "CHS_Screamer";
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
    "bind HS_Screamer CHS_Screamer 0",
    "post",
    "PostAddScriptedEntities",
    "IsRegionLoaded OakBay = 0",
    "IsRegionLoaded OakvaleMemorialGarden = 0",
    "frame",
    "IsRegionLoaded OakBay = 0",
    "IsRegionLoaded OakvaleMemorialGarden = 0",
    "frame",
    "IsRegionLoaded OakBay = 1",
    "IsRegionLoaded OakBay = 1",
    "AddNewConversation hero 1 0 = 7",
    "AddLineToConversation 7 TEXT_QST_B04_JACK_MSG_PRE_MOTHER_10 0 hero hero",
    "GetThingWithScriptName MotherJackChatMarker",
    "under MotherJackChatMarker hero 50 = 0",
    "frame",
    "under MotherJackChatMarker hero 50 = 0",
    "frame",
    "under MotherJackChatMarker hero 50 = 1",
    "IsConversationActive 7 = 0",
    "AddNewConversation hero 1 0 = 7",
    "AddLineToConversation 7 TEXT_QST_B04_JACK_MSG_PRE_MOTHER_20 0 hero hero",
    "IsRegionLoaded OakvaleMemorialGarden = 0",
    "frame",
    "IsRegionLoaded OakvaleMemorialGarden = 0",
    "frame",
    "IsRegionLoaded OakvaleMemorialGarden = 1",
    "PlayCutscene CS_HEROSOULS_SOUL2_MOTHER_START",
    "GiveHeroQuestCardDirectly OBJECT_QUEST_CARD_HERO_SOULS_MOTHER ActiveQuest 1",
    "KickOffQuestStartScreen ActiveQuest 1 0",
    "SetQuestCardObjective Q_HeroSouls TEXT_QUEST_HERO_SOULS_OBJECTIVE_09 OakvaleMemorialGarden OakBay",
    "spawn CreateScreamers 0 ",
    "CreateScreamers",
    "FadeScreenIn",
    "frame",
    "frame",
    "frame",
    "Pause 1.8",
    "PlayCutscene CS_HEROSOULS_SOUL2_MOTHER_SUCCESS",
    "AddLogbookStoryEntryString TEXT_QST_LOG_STORY_PLATINUM_360",
    "SetQuestCardObjective Q_HeroSouls TEXT_QUEST_HERO_SOULS_OBJECTIVE_10 NorthernWastes3 NorthernWastes3",
    "SetQuestAsCompleted ActiveQuest 1 1 1",
    "FadeScreenIn",
    0
};
static unsigned char g_memory[0x400];
void Script::Begin() { *(void**)&Game = g_game; *(void**)&PMasterData = g_master; std::memset(g_master, 0, sizeof(g_master)); }
static void Reset() { std::memset(g_memory, 0, sizeof(g_memory)); g_lines = g_strings = g_held = g_things = g_frame = 0; for (SAnswer* a = g_answers; a->Call; ++a) a->Asked = 0; g_script = (Script*)g_memory; g_script->Begin(); g_asked = 0; }
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never;
    g_slots[64] = (void*)PostAddScriptedEntities; g_slots[12] = (void*)IsRegionLoaded; g_slots[7] = (void*)NewScriptFrame; g_slots[364] = (void*)AddNewConversation; g_slots[70] = (void*)GetHero; g_slots[366] = (void*)AddLineToConversation; g_slots[72] = (void*)GetThingWithScriptName; g_slots[368] = (void*)IsConversationActive; g_slots[295] = (void*)GiveHeroQuestCardDirectly; g_slots[655] = (void*)GetActiveQuestName; g_slots[309] = (void*)KickOffQuestStartScreen; g_slots[296] = (void*)SetQuestCardObjective; g_slots[374] = (void*)FadeScreenIn; g_slots[376] = (void*)Pause; g_slots[288] = (void*)SetQuestAsCompleted;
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
    std::printf(g_failed ? "00d835d0_TEST FAIL\n" : "00d835d0_TEST PASS\n");
    return g_failed;
}
