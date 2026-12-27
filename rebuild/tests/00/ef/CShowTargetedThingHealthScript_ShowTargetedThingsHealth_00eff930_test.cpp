// Behaviour test for 0x00EFF930 CShowTargetedThingHealthScript::ShowTargetedThingsHealth: runs the row's own function from the row's object. Every call in its order, what it writes, and that every owner and string is given back. Every way out.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CSpawnedFuncBase.h"
// The script and the entity as far as their names go; the row's object has the function
namespace NScript {
class CShowTargetedThingHealthScript : public CScriptBase { public: void ShowTargetedThingsHealth(); };
}
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
static char g_log[200][160]; static int g_lines = 0;
static void Log(const char* format, ...) { va_list v; va_start(v, format); if (g_lines == 200) Unexpected(__LINE__); _vsnprintf(g_log[g_lines++], 159, format, v); va_end(v); }
// Memory: every block is counted, and a scene can go without
static int g_blocks, g_noMemory;
void* __cdecl operator new(unsigned int size) { if (g_noMemory) return 0; ++g_blocks; return std::malloc(size); }
void __cdecl operator delete(void* block) { if (block) { --g_blocks; std::free(block); } }
// Strings: a cell whose first word is the text, as in the string data of the game
static int g_strings = 0; struct SCell { const char* Text; long Rest[6]; };
static const void* Str(const char* text) { static SCell cells[64]; static char texts[64][90]; int n = 0; while (cells[n].Text && std::strcmp(cells[n].Text, text)) ++n; if (n == 63) Unexpected(__LINE__); if (!cells[n].Text) { std::strcpy(texts[n], text); cells[n].Text = texts[n]; } return &cells[n]; }
static const char* Text(const CCharString& s) { return (*(const SCell* const*)&s)->Text; }
CCharString::CCharString(const char* text, long) { ++g_strings; *(const void**)this = Str(text); }
CCharString::~CCharString() { --g_strings; }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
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
bool CScriptThing::IsNull() const STUBR(0)
bool CScriptThing::IsEqualTo(const CScriptThing& a0) const STUBR(0)

CScriptThing::CScriptThing(const CScriptThing& other) : PImp(other.PImp) { *(const void**)this = *(const void* const*)&other; }
// Script objects: class table, the object behind (its own table and its name), and the count of owners
static long g_owners[3]; static void* g_thingSlots[90]; static void* g_implSlots[90]; struct SImpl { void** Table; const char* Name; };
static SImpl* Impl(const char* name) { static SImpl all[16]; static char names[16][40]; int n = 0; while (all[n].Name && std::strcmp(all[n].Name, name)) ++n; if (n == 15) Unexpected(__LINE__); if (!all[n].Name) { all[n].Table = g_implSlots; std::strcpy(names[n], name); all[n].Name = names[n]; } return &all[n]; }
static void* Make(void** thing, const char* name) { thing[0] = g_thingSlots; thing[1] = Impl(name); thing[2] = g_owners; return thing; }
static void* Give(void** thing, const char* name) { ++g_owners[0]; return Make(thing, name); }                          // by value: one owner more
static const char* Name(const CScriptThing& thing) { const SImpl* i = ((const SImpl* const*)&thing)[1]; return i ? i->Name : "nobody"; }
static void* g_hero[3]; static void* Hero() { return Make(g_hero, "hero"); }
static void* g_slots[920]; static void* g_game[1] = { g_slots }; static unsigned long g_entity[0x20], g_script[0x100], g_entityWas[0x20], g_scriptWas[0x100];
static int g_threads, g_asked, g_stopAt, g_stopFrame, g_frame, g_scene, g_lamp, g_talking, g_conversations; static float g_health; static const char* g_yes;
static bool Is(const CCharString& a) { return g_yes && !std::strcmp(g_yes, Text(a)); }
static void __fastcall Never() { Unexpected(__LINE__); }
// The script and the entity: bytes that the function has written, against the last look
static bool g_watch = true;
static void Look()
{
    if (!g_watch) return;
    for (int i = 0; i < 0x400; ++i) if (((unsigned char*)g_script)[i] != ((unsigned char*)g_scriptWas)[i]) Log("script +%x = %d", i, ((unsigned char*)g_script)[i]);
    for (int j = 0; j < 0x80; ++j) if (((unsigned char*)g_entity)[j] != ((unsigned char*)g_entityWas)[j]) Log("entity +%x = %d", j, ((unsigned char*)g_entity)[j]);
    std::memcpy(g_scriptWas, g_script, sizeof(g_script)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Set(int at, int value) { ((unsigned char*)g_script)[at] = ((unsigned char*)g_scriptWas)[at] = (unsigned char)value; }
static bool Ends(const void* self, const void* owner) { CHECK(self == owner); Look(); ++g_asked; return g_asked == g_stopAt || (g_stopFrame && g_frame >= g_stopFrame); }
bool CScriptBase::IsActiveThreadTerminating() { return Ends(this, g_script); }
static const char* g_dead; static long g_two[2][3];                                           // each thing has its own count of owners
static void* __fastcall GetHeroTargetedThing(void* self, int, void** out)
{
    static const char* const seen[3][8] = { { 0, "wolf", "wolf", "bandit", 0, 0, "wolf", 0 }, { "wolf", "wolf", "bandit", "bandit", "wolf", 0, 0, 0 }, { "wolf", "wolf", "wolf", "wolf", 0, "wolf", 0, 0 } };
    CHECK(self == g_game); const char* name = seen[g_scene][g_frame & 7]; Log("target %s", name ? name : "nobody");
    if (name) { long* count = g_two[*name == 'b']; ++count[0]; Make(out, name); out[2] = count; return out; } out[0] = g_thingSlots; out[1] = out[2] = 0; return out;
}
static bool __fastcall ImplIsAlive(const SImpl* self, int) { bool alive = !g_dead || std::strcmp(self->Name, g_dead); Log("IsAlive %s = %d", self->Name, alive); return alive; }
static bool __fastcall ImplIsEqualTo(const SImpl* self, int, const SImpl* other) { Log("IsEqualTo %s %s", self->Name, other->Name); return self == other; }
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
CSpawnedFuncBase::CSpawnedFuncBase(const CCharString& name, unsigned long id) : CSuspendableProcessMicrothread(true, 0x40, 0.1f), ID(id), Name(Text(name)), AssociatedRegionName("") { }
template <> CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer() { }
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall RemoveQuestInfoElement(void* self, int, long a) { CHECK(self == g_game); Look(); Log("RemoveQuestInfoElement %d", (int)a);  }
static void __fastcall DisplayQuestInfo(void* self, int, int a) { CHECK(self == g_game); Look(); Log("DisplayQuestInfo %d", a & 255);  }
static long __fastcall AddQuestInfoBarHealth(void* self, int, const CScriptThing& a, const unsigned long& b, const CCharString& c, float d) { CHECK(self == g_game); Look(); Log("AddQuestInfoBarHealth %s %08lx %s %g", Name(a), b, Text(c), d); return 71; }
static void EachFrame();
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); Look(); Log("frame %d", ++g_frame); if (g_frame > 60) Unexpected(__LINE__); EachFrame(); }
static void EachFrame()
{
    switch (100 * g_scene + g_frame) {
    case 103: g_dead = "wolf"; break;
    case 202: g_dead = "wolf"; break;
    case 205: g_dead = 0; break;
    default: break;
    }
}
static const char* const g_expected0[] = {   // a wolf, a bandit, nobody, a wolf
    "target nobody",
    "frame 1",
    "target wolf",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "DisplayQuestInfo 1",
    "AddQuestInfoBarHealth wolf ffffffff  1",
    "frame 2",
    "target wolf",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "IsEqualTo wolf wolf",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "frame 3",
    "target bandit",
    "IsAlive bandit = 1",
    "IsAlive wolf = 1",
    "IsEqualTo bandit wolf",
    "RemoveQuestInfoElement 71",
    "DisplayQuestInfo 1",
    "AddQuestInfoBarHealth bandit ffffffff  1",
    "frame 4",
    "target nobody",
    "IsAlive bandit = 1",
    "RemoveQuestInfoElement 71",
    "frame 5",
    "target nobody",
    "frame 6",
    "target wolf",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "RemoveQuestInfoElement 71",
    "DisplayQuestInfo 1",
    "AddQuestInfoBarHealth wolf ffffffff  1",
    "frame 7",
    0
};
static const char* const g_expected1[] = {   // the wolf is dead when it comes back
    "target wolf",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "DisplayQuestInfo 1",
    "AddQuestInfoBarHealth wolf ffffffff  1",
    "frame 1",
    "target wolf",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "IsEqualTo wolf wolf",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "frame 2",
    "target bandit",
    "IsAlive bandit = 1",
    "IsAlive wolf = 1",
    "IsEqualTo bandit wolf",
    "RemoveQuestInfoElement 71",
    "DisplayQuestInfo 1",
    "AddQuestInfoBarHealth bandit ffffffff  1",
    "frame 3",
    "target bandit",
    "IsAlive bandit = 1",
    "IsAlive bandit = 1",
    "IsEqualTo bandit bandit",
    "IsAlive bandit = 1",
    "IsAlive bandit = 1",
    "IsAlive bandit = 1",
    "IsAlive bandit = 1",
    "frame 4",
    "target wolf",
    "IsAlive wolf = 0",
    "IsAlive wolf = 0",
    "IsAlive bandit = 1",
    "IsAlive wolf = 0",
    "RemoveQuestInfoElement 71",
    "frame 5",
    "target nobody",
    "IsAlive wolf = 0",
    "frame 6",
    "target nobody",
    "frame 7",
    0
};
static const char* const g_expected2[] = {   // the wolf dies while it is the target
    "target wolf",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "DisplayQuestInfo 1",
    "AddQuestInfoBarHealth wolf ffffffff  1",
    "frame 1",
    "target wolf",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "IsEqualTo wolf wolf",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "frame 2",
    "target wolf",
    "IsAlive wolf = 0",
    "IsAlive wolf = 0",
    "IsAlive wolf = 0",
    "frame 3",
    "target wolf",
    "IsAlive wolf = 0",
    "IsAlive wolf = 0",
    "IsAlive wolf = 0",
    "frame 4",
    "target nobody",
    "IsAlive wolf = 0",
    "frame 5",
    "target wolf",
    "IsAlive wolf = 1",
    "IsAlive wolf = 1",
    "RemoveQuestInfoElement 71",
    "DisplayQuestInfo 1",
    "AddQuestInfoBarHealth wolf ffffffff  1",
    "frame 6",
    "target nobody",
    "IsAlive wolf = 1",
    "RemoveQuestInfoElement 71",
    "frame 7",
    0
};
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_script, 0, sizeof(g_script)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_lamp = g_talking = g_conversations = g_blocks = g_noMemory = 0; g_health = 0.0f; g_yes = 0; g_owners[0] = 5; g_scene = scene;
    g_script[16] = (unsigned long)g_game; g_dead = 0; g_stopFrame = 7; g_two[0][0] = g_two[1][0] = 5; 
    switch (scene) {
    case 0:  break;
    case 1:  break;
    case 2:  break;
    }
    std::memcpy(g_scriptWas, g_script, sizeof(g_script)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Gone() { CHECK(g_blocks == g_threads && g_strings == 2 * g_threads && g_owners[0] == 5 && g_two[0][0] == 5 && g_two[1][0] == 5); }      // what is left belongs to the threads
static void Run(int scene, const char* const* expected)
{
    static char all[200][160]; int lines = 0; while (expected[lines]) ++lines;
    Reset(scene); ((NScript::CShowTargetedThingHealthScript*)g_script)->ShowTargetedThingsHealth(); Look(); Gone(); int questions = g_asked;
    CHECK(g_lines == lines); bool same = g_lines == lines; for (int n = 0; n < g_lines && n < lines; ++n) if (std::strcmp(g_log[n], expected[n])) { ++g_failed; same = false; }
    if (!same) { for (int m = 0; m < g_lines; ++m) std::printf("LOG x|%s\n", g_log[m]); std::printf("LOG x|=\n"); }
    int whole = g_lines; std::memcpy(all, g_log, sizeof(all));
    for (int k = 1; k <= questions; ++k) {                                                                      // every way out
        Reset(scene); g_stopAt = k; ((NScript::CShowTargetedThingHealthScript*)g_script)->ShowTargetedThingsHealth(); Look(); CHECK(g_asked == k && g_lines <= whole); Gone();
        for (int j = 0; j < g_lines; ++j) CHECK(!std::strcmp(all[j], g_log[j]));
    }
}
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; for (int j = 0; j < 90; ++j) g_thingSlots[j] = g_implSlots[j] = (void*)Never;
    g_slots[71] = (void*)GetHeroTargetedThing; g_slots[338] = (void*)RemoveQuestInfoElement; g_slots[321] = (void*)DisplayQuestInfo; g_slots[325] = (void*)AddQuestInfoBarHealth; g_slots[7] = (void*)NewScriptFrame; g_implSlots[75] = (void*)ImplIsAlive; g_implSlots[78] = (void*)ImplIsEqualTo;
    Run(0, g_expected0);
    Run(1, g_expected1);
    Run(2, g_expected2);
    std::printf(g_failed ? "00eff930_TEST FAIL\n" : "00eff930_TEST PASS\n");
    return g_failed != 0;
}
