// Behaviour test for 0x00D647F0 CFinalMaze::Main: runs the row's own function. Every call of the game interface in its order, what is written into the script and the entity, the predicate through the class table in the
// row's object, the two cast maps, and every way out: at each question whether the script ends the test says yes once; then nothing more may be called and everything made must be gone.
// The map's constructor, operator[] and _M_erase (homes 0x00CDBF70, 0x00CD3D2E, 0x00CD344A) are stand-ins: the row's object calls them and has none of its own.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/EHeroAbility.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingConscious.h"
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "engine/CBaseObject.h"
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CTimer.h"
#include "engine/fable_script_cutscene.h"
// The script and the entity as far as their names go; the row's object has the function
namespace NScript {
struct Access;
class CQ_GuildTrainingWoodsDepartureScript { public:  class CFinalMaze { private: friend struct NScript::Access; virtual void Main(); }; };
struct Access { static void Run(void* entity) { ((CQ_GuildTrainingWoodsDepartureScript::CFinalMaze*)entity)->CQ_GuildTrainingWoodsDepartureScript::CFinalMaze::Main(); } };
}
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
static char g_log[600][160]; static int g_lines = 0;
static void Log(const char* format, ...) { va_list v; va_start(v, format); if (g_lines == 600) Unexpected(__LINE__); _vsnprintf(g_log[g_lines++], 159, format, v); va_end(v); }
// Strings: a cell whose first word is the text, as in the string data of the game
static int g_strings = 0; struct SCell { const char* Text; long Rest[6]; };
static const void* Str(const char* text) { static SCell cells[64]; static char texts[64][64]; int n = 0; while (cells[n].Text && std::strcmp(cells[n].Text, text)) ++n; if (n == 63) Unexpected(__LINE__); if (!cells[n].Text) { std::strcpy(texts[n], text); cells[n].Text = texts[n]; } return &cells[n]; }
static const char* Text(const CCharString& s) { return (*(const SCell* const*)&s)->Text; }
CCharString::CCharString(const char* text, long) { ++g_strings; *(const void**)this = Str(text); }
CCharString::~CCharString() { --g_strings; }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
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

CScriptThing::~CScriptThing() { }
// Script objects: class table, the object behind (its own table and its name), and the count of owners
static long g_owners[3]; static void* g_thingSlots[90]; static void* g_implSlots[90]; struct SImpl { void** Table; const char* Name; };
static SImpl* Impl(const char* name) { static SImpl all[16]; static char names[16][40]; int n = 0; while (all[n].Name && std::strcmp(all[n].Name, name)) ++n; if (n == 15) Unexpected(__LINE__); if (!all[n].Name) { all[n].Table = g_implSlots; all[n].Name = std::strcpy(names[n], name); } return &all[n]; }
static void* Make(void** thing, const char* name) { thing[0] = g_thingSlots; thing[1] = Impl(name); thing[2] = g_owners; return thing; }
static const char* Name(const CScriptThing& thing) { const SImpl* i = ((const SImpl* const*)&thing)[1]; return i ? i->Name : "nobody"; }
static const char* At(const C3DVector& at) { return ((const SImpl*)&at)->Name; }                                      // GetPos gives the object itself
static const char* Who(void* self) { return ((SImpl*)self)->Name; }
CScriptThing::CScriptThing(const CScriptThing& other) : PImp(other.PImp) { *(const void**)this = *(const void* const*)&other; }
// Questions: what is in the list is answered yes
static const char* g_fact[8]; static int g_facts; static void Fact(const char* text) { g_fact[g_facts++] = text; }
static bool Is(const char* what, const char* who, const char* by) { char s[100]; std::strcpy(s, what); if (*who) { std::strcat(s, " "); std::strcat(s, who); } if (by) { std::strcat(s, " "); std::strcat(s, by); } bool r = false; for (int i = 0; i < g_facts; ++i) if (!std::strcmp(s, g_fact[i])) r = true; Log("%s = %d", s, r); return r; }
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots };
static unsigned long g_entity[0x20], g_parent[0x100], g_entityWas[0x20], g_parentWas[0x100]; static void* g_hero[3]; static long g_handle[3];
static int g_threads, g_asked, g_stopAt, g_stopFrame, g_frame, g_startAt, g_numbers, g_objects, g_scene, g_speaking, g_timers, g_time, g_rand, g_talk, g_talks, g_paused, g_slow, g_tries; static const char* g_hits; static float g_health[2]; static const char* g_exitName;
static char Hit() { return g_frame < (int)std::strlen(g_hits) ? g_hits[g_frame] : '.'; }
static void* Hero() { return Make(g_hero, "hero"); }
// The script and the entity: bytes that the function has written, against the last look
static void Look()
{
    for (int i = 0; i < 0x400; ++i) if (((unsigned char*)g_parent)[i] != ((unsigned char*)g_parentWas)[i]) Log("script +%x = %d", i, ((unsigned char*)g_parent)[i]);
    for (int j = 0; j < 0x80; ++j) if (((unsigned char*)g_entity)[j] != ((unsigned char*)g_entityWas)[j]) Log("entity +%x = %d", j, ((unsigned char*)g_entity)[j]);
    std::memcpy(g_parentWas, g_parent, sizeof(g_parent)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Set(int at, int value) { ((unsigned char*)g_parent)[at] = ((unsigned char*)g_parentWas)[at] = (unsigned char)value; }
static void EachFrame();
static void NextFrame() { Look(); Log("frame %d", ++g_frame); if (g_frame > 90) Unexpected(__LINE__); EachFrame(); }
static bool Ends(void* self) { CHECK(self == g_entity); Look(); ++g_asked; return g_asked == g_stopAt || (g_stopFrame && g_frame >= g_stopFrame); }
bool CEntityScriptBase::IsActiveThreadTerminating() const { return Ends((void*)this); }
// The predicate: asked, copied and destroyed through its class table
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
bool NScript::CIsThingConscious::operator()() const { return Is("Conscious", Name(Thing), 0); }
NScript::CPredicateBase* NScript::CIsThingConscious::Clone() const { return new CIsThingConscious(Thing); }
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& predicate)
{
    CHECK((void*)this == g_entity); long owners = g_owners[0]; Look(); Log("predicate"); predicate();
    NScript::CPredicateBase* copy = predicate.Clone(); CHECK(g_owners[0] > owners); delete copy; CHECK(g_owners[0] == owners);
}
static void* g_tableAtEnd;
// The handle of the scripted object: made and destroyed once, empty until StartScriptingEntity has filled it
CBaseObject::CBaseObject() { ++g_objects; }
CBaseObject::~CBaseObject() { --g_objects; g_tableAtEnd = *(void**)this; }
void CBaseObject::Validate() const STUB
void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing& a0) STUB
void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing& a0) STUB
void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector& a0, float a1, EScriptEntityMoveType a2, bool a3, bool a4) STUB
void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing& a0, float a1, EScriptEntityMoveType a2, bool a3, bool a4, bool a5, bool a6) STUB
void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing& a0, EScriptEntityMoveType a1, bool a2, bool a3) STUB
void CScriptGameResourceObjectScriptedThingBase::FollowThing(const CScriptThing& a0, float a1, bool a2) STUB
void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing& a0) STUB
bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing& a0) const STUBR(0)
void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { CHECK(((void**)this)[3] == g_handle); Log("ClearCommands"); }
void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() STUB
CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const { CHECK(((void**)this)[3] == g_handle); return *(const CScriptThing*)(g_entity + 2); }
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing& a0, unsigned long a1, ETextGroupSelectionMethod a2, bool a3, bool a4, bool a5) STUB
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing& a0, const char* a1, ETextGroupSelectionMethod a2, bool a3, bool a4, bool a5) { Log("Speak %s '%s' %d %d %d %d", Name(a0), a1, a2, a3, a4, a5); g_speaking = 2; }
void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(const CScriptThing& a0, const char* a1, const CCharString& a2, const CCharString& a3, const CCharString& a4, bool a5, bool a6) STUB
void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase& a0, const char* a1) STUB
void CScriptGameResourceObjectScriptedThingBase::PerformExpression(const CScriptThing& a0, const CCharString& a1) STUB
void CScriptGameResourceObjectScriptedThingBase::PlayAnimation(const CCharString& a0, bool a1, bool a2, bool a3, bool a4, bool a5, bool a6, bool a7) STUB
void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString& a0, bool a1, bool a2, bool a3, bool a4, bool a5, bool a6) STUB
void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(const CCharString& a0, long a1, bool a2, bool a3, bool a4, bool a5, bool a6, bool a7, bool a8) STUB
void CScriptGameResourceObjectScriptedThingBase::ClearAllActions() STUB
void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() STUB
void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing& a0, EScriptEntityMoveType a1, bool a2) STUB
void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() STUB
void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() STUB
bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const { return g_speaking-- > 0; }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const STUBR(0)
void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase& a0) STUB
void CScriptGameResourceObjectScriptedThingBase::Wait(float a0) STUB
void CScriptGameResourceObjectScriptedThingBase::Validate() const STUB
bool CScriptGameResourceObjectScriptedThingBase::IsValid() const { return ((void**)this)[3] != 0; }
void CScriptGameResourceObjectScriptedThingBase::Release() { Log("Release"); CHECK(((void**)this)[3] == g_handle); --*(long*)g_handle; ((void**)this)[2] = ((void**)this)[3] = 0; }
CScriptGameResourceObjectScriptedThingBase& CScriptGameResourceObjectScriptedThingBase::operator=(const CScriptGameResourceObjectScriptedThingBase& other) { CHECK(!((void**)this)[3] && ((void* const*)&other)[3] == g_handle); ((void**)this)[2] = ((void**)this)[3] = g_handle; ++*(long*)g_handle; return *this; }
CScriptGameResourceObjectMovieBase::CScriptGameResourceObjectMovieBase() { }
CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase() { }
// The cast map: a binary tree of nodes as the row's object expects them
typedef std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> Cast; typedef std::pair<const CCharString, CScriptGameResourceObjectScriptedThingBase> CastValue;
typedef std::_Rb_tree<CCharString, CastValue, std::_Select1st<CastValue>, std::less<CCharString>, std::allocator<CastValue> > CastTree;
struct SNode { long Colour; SNode* Parent; SNode* Left; SNode* Right; void* Key; void* Handle[4]; }; struct STree { SNode* Head; unsigned long Count; };
namespace std {
template<> Cast::map() : _M_t(std::less<CCharString>(), std::allocator<CastValue>()) { }
template<> CScriptGameResourceObjectScriptedThingBase& Cast::operator[](const CCharString& key)
{
    STree* t = (STree*)this; SNode* up = t->Head; SNode** at = &t->Head->Parent;
    while (*at) { int c = std::strcmp(Text(key), Text(*(CCharString*)&(*at)->Key)); up = *at; if (!c) return *(CScriptGameResourceObjectScriptedThingBase*)up->Handle; at = c < 0 ? &up->Left : &up->Right; }
    SNode* n = (SNode*)std::calloc(1, sizeof(SNode)); n->Parent = up; new (&n->Key) CCharString(Text(key)); new (n->Handle) CScriptGameResourceObjectScriptedThingBase; *at = n; ++t->Count; return *(CScriptGameResourceObjectScriptedThingBase*)n->Handle;
}
template<> inline void CastTree::_M_erase(_Rb_tree_node<CastValue>* node)
{
    for (SNode* n = (SNode*)node; n; ) { _M_erase((_Rb_tree_node<CastValue>*)n->Right); SNode* left = n->Left; ((CScriptGameResourceObjectScriptedThingBase*)n->Handle)->~CScriptGameResourceObjectScriptedThingBase(); ((CCharString*)&n->Key)->~CCharString(); std::free(n); n = left; }
}
}
static void OwnMap() { Cast cast; }                                                                             // the test's own use of _M_erase, so that this object has it
void FABLE_FASTCALL RunCutsceneMacro(const CCharString& name, Cast& cast, std::map<CCharString, bool>* flags, std::map<CCharString, CCharString>* texts, bool a, bool b)
{
    STree* t = (STree*)&cast; SNode* root = t->Head->Parent; CHECK(!flags && !texts && t->Count == 2 && root && !root->Left && root->Right);
    CHECK(root->Handle[3] == g_handle && root->Right->Handle[3] == g_handle && g_handle[0] == 9);                    // two handles and their two copies in the map
    Log("RunCutsceneMacro '%s' %s %s %d %d", Text(name), Text(*(CCharString*)&root->Key), Text(*(CCharString*)&root->Right->Key), a, b);
}
CGameScriptInterfaceBase* pDSTGame = (CGameScriptInterfaceBase*)g_game;
CTimer::CTimer() { TimerIndex = 7; ++g_timers; }
CTimer::~CTimer() { CHECK(TimerIndex == 7); --g_timers; }
extern "C" int __cdecl rand() { return g_rand++; }
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); NextFrame(); }
static bool __fastcall StartScriptingEntity(void* self, int, const CScriptThing& a0, void** a1, int a2) { CHECK(self == g_game); bool r = !g_slow || ++g_tries % 2 == 0; Log("StartScriptingEntity %s handle %d = %d", Name(a0), a2, r); if (r) { CHECK(!a1[3]); a1[2] = g_handle; a1[3] = g_handle; ++*(long*)g_handle; } return r; }
static void __fastcall FixMovieSequenceCamera(void* self, int, int a0) { CHECK(self == g_game); Log("FixMovieSequenceCamera %d", a0 & 0xff); }
static void __fastcall Pause(void* self, int, float a0) { CHECK(self == g_game); Log("Pause %g", a0); }
static void __fastcall EntitySetAsDrawable(void* self, int, const CScriptThing& a0, int a1) { CHECK(self == g_game); Log("EntitySetAsDrawable %s %d", Name(a0), a1 & 0xff); }
static void* __fastcall GetHero(void* self, int) { CHECK(self == g_game); return Hero(); }
static void __fastcall CameraUseCameraPoint(void* self, int, const CScriptThing& a0, const CScriptThing& a1, float a2, int a3, int a4) { CHECK(self == g_game); Log("CameraUseCameraPoint %s %s %g %d %d", Name(a0), Name(a1), a2, a3, a4); }
static void* __fastcall GetThingWithScriptName(void* self, int, void* out, const CCharString& a0) { CHECK(self == g_game); Log("GetThingWithScriptName '%s'", Text(a0)); ++g_owners[0]; return Make((void**)out, Text(a0)); }
static void __fastcall AddPersonToConversation(void* self, int, int a0, const CScriptThing& a1) { CHECK(self == g_game); Log("AddPersonToConversation %d %s", a0, Name(a1)); }
static void __fastcall AddLineToConversation(void* self, int, int a0, const CCharString& a1, int a2, const CScriptThing& a3, const CScriptThing& a4) { CHECK(self == g_game); Log("AddLineToConversation %d '%s' %d %s %s", a0, Text(a1), a2 & 0xff, Name(a3), Name(a4)); }
static void __fastcall ModifyThingHealth(void* self, int, const CScriptThing& a0, float a1, int a2) { CHECK(self == g_game); Log("ModifyThingHealth %s %g %d", Name(a0), a1, a2 & 0xff); }
static void __fastcall UpdateQuestInfoCounter(void* self, int, int a0, int a1, int a2) { CHECK(self == g_game); Log("UpdateQuestInfoCounter %d %d %d", a0, a1, a2); }
static void __fastcall EntitySetAsKillable(void* self, int, const CScriptThing& a0, int a1, int a2) { CHECK(self == g_game); Log("EntitySetAsKillable %s %d %d", Name(a0), a1 & 0xff, a2 & 0xff); }
static void __fastcall EntitySetInFaction(void* self, int, const CScriptThing& a0, const CCharString& a1) { CHECK(self == g_game); Log("EntitySetInFaction %s '%s'", Name(a0), Text(a1)); }
static void __fastcall EntitySetAllowBossPhaseChanges(void* self, int, const CScriptThing& a0, int a1) { CHECK(self == g_game); Log("EntitySetAllowBossPhaseChanges %s %d", Name(a0), a1 & 0xff); }
static long __fastcall AddQuestInfoCounter(void* self, int, const CCharString& a0, int a1, float a2) { CHECK(self == g_game); Log("AddQuestInfoCounter '%s' %d %g = %d", Text(a0), a1, a2, ++g_numbers); return g_numbers; }
static void __fastcall DisplayQuestInfo(void* self, int, int a0) { CHECK(self == g_game); Log("DisplayQuestInfo %d", a0 & 0xff); }
static void __fastcall EntitySetBossPhase(void* self, int, const CScriptThing& a0, int a1) { CHECK(self == g_game); Log("EntitySetBossPhase %s %d", Name(a0), a1); }
static void __fastcall EntitySetAsDamageable(void* self, int, const CScriptThing& a0, int a1) { CHECK(self == g_game); Log("EntitySetAsDamageable %s %d", Name(a0), a1 & 0xff); }
static void __fastcall CacheMusicSet(void* self, int, int a0) { CHECK(self == g_game); Log("CacheMusicSet %d", a0); }
static void __fastcall RemoveQuestInfoElement(void* self, int, int a0) { CHECK(self == g_game); Log("RemoveQuestInfoElement %d", a0); }
static void __fastcall RemoveThing(void* self, int, const CScriptThing& a0, int a1, int a2) { CHECK(self == g_game); Log("RemoveThing %s %d %d", Name(a0), a1 & 0xff, a2 & 0xff); }
static void __fastcall SetTimer(void* self, int, int timer, int time) { CHECK(self == g_game && timer == 7); Log("SetTimer %d", time); g_time = time; }
static int __fastcall GetTimer(void* self, int, int timer) { CHECK(self == g_game && timer == 7); return g_time; }
static void __fastcall StartMovieSequence(void* self, int, const CCharString& name, void** movie) { CHECK(self == g_game && movie[0] && !movie[2] && !movie[3]); Log("StartMovieSequence '%s'", Text(name)); }
static void __fastcall PauseAllNonScriptedEntities(void* self, int, int on) { CHECK(self == g_game); if (on & 0xff) { ++g_paused; Log("others wait"); } else --g_paused; }
static float __fastcall GetHealth(void* self, int, const CScriptThing& thing) { CHECK(self == g_game && !std::strcmp(Name(thing), "me")); return g_health[0]; }
static bool __fastcall IsConversationActive(void* self, int, int conversation) { CHECK(self == g_game); bool r = g_talk > 0; if (r) --g_talk; Log("IsConversationActive %d = %d", conversation, r); return r; }
static int __fastcall AddNewConversation(void* self, int, const CScriptThing& thing, int a, int b) { CHECK(self == g_game); g_talk = g_talks; Log("AddNewConversation %s %d %d = %d", Name(thing), a & 0xff, b & 0xff, ++g_numbers); return g_numbers; }
static bool __fastcall EntityWillTeleportToArea(void* self, int, const CScriptThing& thing, float x, float y, float z, float a, float b) { CHECK(self == g_game); Log("EntityWillTeleportToArea %s %g %g %g %g %g", Name(thing), x, y, z, a, b); return true; }
static bool __fastcall OfMsgIsHitByWithWeapon(void** self, int, const CCharString& name, const CCharString& weapon)
{
    CHECK(!std::strcmp(Who(self[1]), "me") && !std::strcmp(Text(name), "SCRIPT_NAME_HERO")); char h = Hit(); const char* w = Text(weapon);
    bool r = !std::strcmp(w, h == 'm' ? "OBJECT_IRON_LONGSWORD" : h == 'k' ? "OBJECT_IRON_KATANA" : h == 'b' ? "OBJECT_YEW_LONGBOW" : h == 'c' ? "OBJECT_YEW_CROSSBOW" : ""); if (r) Log("hit by %s", w); return r;
}
static bool __fastcall OfMsgIsHitBySpecialAbilityFrom(void** self, int, int ability, const CCharString& name) { CHECK(!std::strcmp(Who(self[1]), "me") && ability == HERO_ABILITY_LIGHTNING_SPELL && !std::strcmp(Text(name), "SCRIPT_NAME_HERO")); if (Hit() == 'l') Log("hit by lightning"); return Hit() == 'l'; }
static float g_pos[3] = { 1.0f, 2.0f, 3.0f }; static void* __fastcall OfGetPos(void** self, int) { CHECK(!std::strcmp(Who(self[1]), "me")); return g_pos; }
static void EachFrame() { if (g_time) --g_time; }
static const char* const g_expected0[] = {   // every round is won
    "predicate",
    "Conscious me = 0",
    "frame 1",
    "StartScriptingEntity me handle 4 = 1",
    "EntitySetAsKillable me 0 1",
    "EntitySetInFaction me 'FACTION_HERO'",
    "EntitySetAllowBossPhaseChanges me 0",
    "StartScriptingEntity hero handle 4 = 1",
    "entity +1c = 1",
    "entity +1d = 1",
    "StartMovieSequence ''",
    "others wait",
    "FixMovieSequenceCamera 1",
    "RunCutsceneMacro 'CS_GUILD_DEPARTURE_MAZE_START' HERO MAZE 0 1",
    "FixMovieSequenceCamera 0",
    "EntitySetInFaction me 'FACTION_MONSTERS'",
    "AddQuestInfoCounter 'HUD_QUEST_ICON_MAZE' 7 1 = 1",
    "DisplayQuestInfo 1",
    "Release",
    "EntitySetBossPhase me 0",
    "EntitySetAsDamageable hero 0",
    "UpdateQuestInfoCounter 1 0 -1",
    "SetTimer 0",
    "EntityWillTeleportToArea me 1 2 3 5 20",
    "CacheMusicSet 47",
    "frame 2",
    "hit by OBJECT_IRON_LONGSWORD",
    "UpdateQuestInfoCounter 1 1 -1",
    "IsConversationActive 0 = 0",
    "entity +20 = 1",
    "AddNewConversation me 0 0 = 2",
    "AddPersonToConversation 2 hero",
    "AddLineToConversation 2 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_ON_HIT' 0 me hero",
    "SetTimer 5",
    "frame 3",
    "hit by OBJECT_IRON_KATANA",
    "UpdateQuestInfoCounter 1 2 -1",
    "entity +20 = 2",
    "frame 4",
    "hit by OBJECT_IRON_LONGSWORD",
    "UpdateQuestInfoCounter 1 3 -1",
    "entity +20 = 3",
    "frame 5",
    "hit by OBJECT_IRON_LONGSWORD",
    "UpdateQuestInfoCounter 1 4 -1",
    "entity +20 = 4",
    "frame 6",
    "hit by OBJECT_IRON_LONGSWORD",
    "UpdateQuestInfoCounter 1 5 -1",
    "entity +20 = 5",
    "frame 7",
    "hit by OBJECT_IRON_LONGSWORD",
    "UpdateQuestInfoCounter 1 6 -1",
    "IsConversationActive 2 = 1",
    "entity +20 = 6",
    "frame 8",
    "frame 9",
    "hit by OBJECT_IRON_LONGSWORD",
    "entity +20 = 7",
    "ModifyThingHealth me 1000 0",
    "UpdateQuestInfoCounter 1 7 -1",
    "IsConversationActive 2 = 1",
    "entity +1d = 0",
    "RemoveQuestInfoElement 1",
    "DisplayQuestInfo 0",
    "StartScriptingEntity me handle 4 = 1",
    "entity +1d = 1",
    "entity +20 = 0",
    "StartMovieSequence ''",
    "others wait",
    "FixMovieSequenceCamera 1",
    "Pause 0.5",
    "EntitySetAsDrawable hero 0",
    "GetThingWithScriptName 'CAM_RC_MAZE'",
    "CameraUseCameraPoint CAM_RC_MAZE me -1 0 -1",
    "Speak hero 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_SKILL_FIRST' 0 0 1 0",
    "frame 10",
    "frame 11",
    "EntitySetAsDrawable hero 1",
    "FixMovieSequenceCamera 0",
    "Release",
    "EntitySetBossPhase me 1",
    "AddQuestInfoCounter 'HUD_QUEST_ICON_MAZE' 7 1 = 3",
    "DisplayQuestInfo 1",
    "UpdateQuestInfoCounter 3 0 -1",
    "EntityWillTeleportToArea me 1 2 3 5 20",
    "frame 12",
    "frame 13",
    "frame 14",
    "frame 15",
    "frame 16",
    "hit by OBJECT_YEW_LONGBOW",
    "UpdateQuestInfoCounter 3 1 -1",
    "IsConversationActive 2 = 0",
    "entity +20 = 1",
    "AddNewConversation me 0 0 = 4",
    "AddPersonToConversation 4 hero",
    "AddLineToConversation 4 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_SPARRING' 0 me hero",
    "SetTimer 5",
    "frame 17",
    "hit by OBJECT_YEW_CROSSBOW",
    "UpdateQuestInfoCounter 3 2 -1",
    "entity +20 = 2",
    "frame 18",
    "hit by OBJECT_YEW_LONGBOW",
    "UpdateQuestInfoCounter 3 3 -1",
    "entity +20 = 3",
    "frame 19",
    "hit by OBJECT_YEW_LONGBOW",
    "UpdateQuestInfoCounter 3 4 -1",
    "entity +20 = 4",
    "frame 20",
    "hit by OBJECT_YEW_LONGBOW",
    "UpdateQuestInfoCounter 3 5 -1",
    "entity +20 = 5",
    "frame 21",
    "hit by OBJECT_YEW_LONGBOW",
    "UpdateQuestInfoCounter 3 6 -1",
    "IsConversationActive 4 = 1",
    "entity +20 = 6",
    "frame 22",
    "hit by OBJECT_YEW_LONGBOW",
    "entity +20 = 7",
    "ModifyThingHealth me 1000 0",
    "UpdateQuestInfoCounter 3 7 -1",
    "IsConversationActive 4 = 1",
    "entity +1d = 0",
    "RemoveQuestInfoElement 3",
    "DisplayQuestInfo 0",
    "StartScriptingEntity me handle 4 = 1",
    "entity +1d = 1",
    "entity +20 = 0",
    "StartMovieSequence ''",
    "others wait",
    "FixMovieSequenceCamera 1",
    "Pause 0.5",
    "EntitySetAsDrawable hero 0",
    "GetThingWithScriptName 'CAM_RC_MAZE'",
    "CameraUseCameraPoint CAM_RC_MAZE me -1 0 -1",
    "Speak hero 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_LIGHTNING_FIRST' 0 0 1 0",
    "frame 23",
    "frame 24",
    "EntitySetAsDrawable hero 1",
    "FixMovieSequenceCamera 0",
    "Release",
    "EntitySetBossPhase me 2",
    "AddQuestInfoCounter 'HUD_QUEST_ICON_MAZE' 7 1 = 5",
    "DisplayQuestInfo 1",
    "UpdateQuestInfoCounter 5 0 -1",
    "EntityWillTeleportToArea me 1 2 3 5 20",
    "frame 25",
    "frame 26",
    "frame 27",
    "frame 28",
    "hit by lightning",
    "UpdateQuestInfoCounter 5 1 -1",
    "IsConversationActive 4 = 0",
    "entity +20 = 1",
    "AddNewConversation me 0 0 = 6",
    "AddPersonToConversation 6 hero",
    "AddLineToConversation 6 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_ON_HIT' 0 me hero",
    "SetTimer 5",
    "frame 29",
    "frame 30",
    "frame 31",
    "frame 32",
    "frame 33",
    "frame 34",
    "hit by lightning",
    "UpdateQuestInfoCounter 5 2 -1",
    "IsConversationActive 6 = 1",
    "entity +20 = 2",
    "frame 35",
    "hit by lightning",
    "UpdateQuestInfoCounter 5 3 -1",
    "IsConversationActive 6 = 1",
    "entity +20 = 3",
    "frame 36",
    "hit by lightning",
    "UpdateQuestInfoCounter 5 4 -1",
    "IsConversationActive 6 = 0",
    "entity +20 = 4",
    "AddNewConversation me 0 0 = 7",
    "AddPersonToConversation 7 hero",
    "AddLineToConversation 7 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_SPARRING' 0 me hero",
    "SetTimer 5",
    "frame 37",
    "hit by lightning",
    "UpdateQuestInfoCounter 5 5 -1",
    "entity +20 = 5",
    "frame 38",
    "hit by lightning",
    "UpdateQuestInfoCounter 5 6 -1",
    "entity +20 = 6",
    "frame 39",
    "hit by lightning",
    "entity +20 = 7",
    "ModifyThingHealth me 1000 0",
    "UpdateQuestInfoCounter 5 7 -1",
    "entity +1d = 0",
    "RemoveQuestInfoElement 5",
    "DisplayQuestInfo 0",
    "StartScriptingEntity me handle 4 = 1",
    "ClearCommands",
    "EntitySetInFaction me 'FACTION_HERO'",
    "StartScriptingEntity hero handle 4 = 1",
    "StartMovieSequence ''",
    "others wait",
    "FixMovieSequenceCamera 1",
    "RunCutsceneMacro 'CS_GUILD_DEPARTURE_MAZE_WIN' HERO MAZE 0 1",
    "FixMovieSequenceCamera 0",
    "ModifyThingHealth me 1000 0",
    "RemoveThing me 0 1",
    "EntitySetAsDamageable hero 1",
    "script +48 = 1",
    0
};
static const char* const g_expected1[] = {   // wrong weapons, slow starts, no health left
    "predicate",
    "Conscious me = 0",
    "frame 1",
    "StartScriptingEntity me handle 4 = 0",
    "frame 2",
    "StartScriptingEntity me handle 4 = 1",
    "EntitySetAsKillable me 0 1",
    "EntitySetInFaction me 'FACTION_HERO'",
    "EntitySetAllowBossPhaseChanges me 0",
    "StartScriptingEntity hero handle 4 = 0",
    "entity +1c = 1",
    "entity +1d = 1",
    "frame 3",
    "StartScriptingEntity hero handle 4 = 1",
    "StartMovieSequence ''",
    "others wait",
    "FixMovieSequenceCamera 1",
    "RunCutsceneMacro 'CS_GUILD_DEPARTURE_MAZE_START' HERO MAZE 0 1",
    "FixMovieSequenceCamera 0",
    "EntitySetInFaction me 'FACTION_MONSTERS'",
    "AddQuestInfoCounter 'HUD_QUEST_ICON_MAZE' 7 1 = 1",
    "DisplayQuestInfo 1",
    "Release",
    "EntitySetBossPhase me 0",
    "EntitySetAsDamageable hero 0",
    "UpdateQuestInfoCounter 1 0 -1",
    "SetTimer 0",
    "EntityWillTeleportToArea me 1 2 3 5 20",
    "CacheMusicSet 47",
    "frame 4",
    "hit by OBJECT_YEW_LONGBOW",
    "IsConversationActive 0 = 0",
    "AddNewConversation me 0 0 = 2",
    "AddPersonToConversation 2 hero",
    "AddLineToConversation 2 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_BAD_MELEE_BOW' 0 me hero",
    "ModifyThingHealth me 1000 0",
    "frame 5",
    "hit by OBJECT_YEW_CROSSBOW",
    "IsConversationActive 2 = 1",
    "frame 6",
    "hit by lightning",
    "IsConversationActive 2 = 0",
    "AddNewConversation me 0 0 = 3",
    "AddPersonToConversation 3 hero",
    "AddLineToConversation 3 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_BAD_MELEE_LIGHTNING' 0 me hero",
    "ModifyThingHealth me 1000 0",
    "frame 7",
    "hit by OBJECT_IRON_LONGSWORD",
    "UpdateQuestInfoCounter 1 1 -1",
    "IsConversationActive 3 = 1",
    "entity +20 = 1",
    "frame 8",
    "hit by OBJECT_IRON_LONGSWORD",
    "UpdateQuestInfoCounter 1 2 -1",
    "IsConversationActive 3 = 0",
    "entity +20 = 2",
    "AddNewConversation me 0 0 = 4",
    "AddPersonToConversation 4 hero",
    "AddLineToConversation 4 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_SPARRING' 0 me hero",
    "SetTimer 5",
    "frame 9",
    "hit by OBJECT_IRON_LONGSWORD",
    "UpdateQuestInfoCounter 1 3 -1",
    "entity +20 = 3",
    "frame 10",
    "hit by OBJECT_IRON_LONGSWORD",
    "UpdateQuestInfoCounter 1 4 -1",
    "entity +20 = 4",
    "frame 11",
    "hit by OBJECT_IRON_LONGSWORD",
    "UpdateQuestInfoCounter 1 5 -1",
    "entity +20 = 5",
    "frame 12",
    "hit by OBJECT_IRON_LONGSWORD",
    "UpdateQuestInfoCounter 1 6 -1",
    "entity +20 = 6",
    "frame 13",
    "hit by OBJECT_IRON_LONGSWORD",
    "entity +20 = 7",
    "ModifyThingHealth me 1000 0",
    "UpdateQuestInfoCounter 1 7 -1",
    "IsConversationActive 4 = 1",
    "entity +1d = 0",
    "RemoveQuestInfoElement 1",
    "DisplayQuestInfo 0",
    "StartScriptingEntity me handle 4 = 0",
    "entity +1d = 1",
    "entity +20 = 0",
    "frame 14",
    "StartScriptingEntity me handle 4 = 1",
    "StartMovieSequence ''",
    "others wait",
    "FixMovieSequenceCamera 1",
    "Pause 0.5",
    "EntitySetAsDrawable hero 0",
    "GetThingWithScriptName 'CAM_RC_MAZE'",
    "CameraUseCameraPoint CAM_RC_MAZE me -1 0 -1",
    "EntitySetAsDrawable hero 1",
    "FixMovieSequenceCamera 0",
    "Release",
    "EntitySetBossPhase me 1",
    "AddQuestInfoCounter 'HUD_QUEST_ICON_MAZE' 7 1 = 5",
    "DisplayQuestInfo 1",
    "UpdateQuestInfoCounter 5 0 -1",
    "EntityWillTeleportToArea me 1 2 3 5 20",
    "frame 15",
    "frame 16",
    "frame 17",
    "frame 18",
    "hit by OBJECT_IRON_LONGSWORD",
    "IsConversationActive 4 = 0",
    "AddNewConversation me 0 0 = 6",
    "AddPersonToConversation 6 hero",
    "AddLineToConversation 6 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_BAD_BOW_MELEE' 0 me hero",
    "ModifyThingHealth me 1000 0",
    "frame 19",
    "hit by lightning",
    "IsConversationActive 6 = 1",
    "ModifyThingHealth me 1000 0",
    "frame 20",
    "hit by lightning",
    "IsConversationActive 6 = 0",
    "AddNewConversation me 0 0 = 7",
    "AddPersonToConversation 7 hero",
    "AddLineToConversation 7 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_BAD_BOW_LIGHTNING' 0 me hero",
    "ModifyThingHealth me 1000 0",
    "frame 21",
    "hit by OBJECT_YEW_LONGBOW",
    "UpdateQuestInfoCounter 5 1 -1",
    "IsConversationActive 7 = 1",
    "entity +20 = 1",
    "frame 22",
    "hit by OBJECT_YEW_LONGBOW",
    "UpdateQuestInfoCounter 5 2 -1",
    "IsConversationActive 7 = 0",
    "entity +20 = 2",
    "AddNewConversation me 0 0 = 8",
    "AddPersonToConversation 8 hero",
    "AddLineToConversation 8 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_ON_HIT' 0 me hero",
    "SetTimer 5",
    "frame 23",
    "hit by OBJECT_YEW_LONGBOW",
    "UpdateQuestInfoCounter 5 3 -1",
    "entity +20 = 3",
    "frame 24",
    "hit by OBJECT_YEW_LONGBOW",
    "UpdateQuestInfoCounter 5 4 -1",
    "entity +20 = 4",
    "frame 25",
    "hit by OBJECT_YEW_LONGBOW",
    "UpdateQuestInfoCounter 5 5 -1",
    "entity +20 = 5",
    "frame 26",
    "hit by OBJECT_YEW_LONGBOW",
    "UpdateQuestInfoCounter 5 6 -1",
    "entity +20 = 6",
    "frame 27",
    "hit by OBJECT_YEW_LONGBOW",
    "entity +20 = 7",
    "ModifyThingHealth me 1000 0",
    "UpdateQuestInfoCounter 5 7 -1",
    "IsConversationActive 8 = 1",
    "entity +1d = 0",
    "RemoveQuestInfoElement 5",
    "DisplayQuestInfo 0",
    "StartScriptingEntity me handle 4 = 0",
    "entity +1d = 1",
    "entity +20 = 0",
    "frame 28",
    "StartScriptingEntity me handle 4 = 1",
    "StartMovieSequence ''",
    "others wait",
    "FixMovieSequenceCamera 1",
    "Pause 0.5",
    "EntitySetAsDrawable hero 0",
    "GetThingWithScriptName 'CAM_RC_MAZE'",
    "CameraUseCameraPoint CAM_RC_MAZE me -1 0 -1",
    "EntitySetAsDrawable hero 1",
    "FixMovieSequenceCamera 0",
    "Release",
    "EntitySetBossPhase me 2",
    "AddQuestInfoCounter 'HUD_QUEST_ICON_MAZE' 7 1 = 9",
    "DisplayQuestInfo 1",
    "UpdateQuestInfoCounter 9 0 -1",
    "EntityWillTeleportToArea me 1 2 3 5 20",
    "frame 29",
    "frame 30",
    "frame 31",
    "frame 32",
    "hit by OBJECT_YEW_CROSSBOW",
    "IsConversationActive 8 = 0",
    "AddNewConversation me 0 0 = 10",
    "AddPersonToConversation 10 hero",
    "AddLineToConversation 10 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_BAD_LIGHTNING_BOW' 0 me hero",
    "ModifyThingHealth me 1000 0",
    "frame 33",
    "hit by OBJECT_IRON_LONGSWORD",
    "IsConversationActive 10 = 1",
    "frame 34",
    "hit by lightning",
    "UpdateQuestInfoCounter 9 1 -1",
    "IsConversationActive 10 = 0",
    "entity +20 = 1",
    "AddNewConversation me 0 0 = 11",
    "AddPersonToConversation 11 hero",
    "AddLineToConversation 11 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_SPARRING' 0 me hero",
    "SetTimer 5",
    "frame 35",
    "hit by OBJECT_YEW_LONGBOW",
    "IsConversationActive 11 = 1",
    "frame 36",
    "frame 37",
    "frame 38",
    "frame 39",
    "frame 40",
    "frame 41",
    "hit by lightning",
    "UpdateQuestInfoCounter 9 2 -1",
    "IsConversationActive 11 = 0",
    "entity +20 = 2",
    "AddNewConversation me 0 0 = 12",
    "AddPersonToConversation 12 hero",
    "AddLineToConversation 12 'TEXT_QST_028_MAZE_WOODS_DEPARTURE_ON_HIT' 0 me hero",
    "SetTimer 5",
    "frame 42",
    "hit by lightning",
    "UpdateQuestInfoCounter 9 3 -1",
    "entity +20 = 3",
    "frame 43",
    "hit by lightning",
    "UpdateQuestInfoCounter 9 4 -1",
    "entity +20 = 4",
    "frame 44",
    "hit by lightning",
    "UpdateQuestInfoCounter 9 5 -1",
    "entity +20 = 5",
    "frame 45",
    "hit by lightning",
    "UpdateQuestInfoCounter 9 6 -1",
    "entity +20 = 6",
    "frame 46",
    "hit by lightning",
    "entity +20 = 7",
    "ModifyThingHealth me 1000 0",
    "UpdateQuestInfoCounter 9 7 -1",
    "IsConversationActive 12 = 1",
    "entity +1d = 0",
    "RemoveQuestInfoElement 9",
    "DisplayQuestInfo 0",
    "StartScriptingEntity me handle 4 = 0",
    "frame 47",
    "StartScriptingEntity me handle 4 = 1",
    "ClearCommands",
    "EntitySetInFaction me 'FACTION_HERO'",
    "StartScriptingEntity hero handle 4 = 0",
    "frame 48",
    "StartScriptingEntity hero handle 4 = 1",
    "StartMovieSequence ''",
    "others wait",
    "FixMovieSequenceCamera 1",
    "RunCutsceneMacro 'CS_GUILD_DEPARTURE_MAZE_WIN' HERO MAZE 0 1",
    "FixMovieSequenceCamera 0",
    "ModifyThingHealth me 1000 0",
    "RemoveThing me 0 1",
    "EntitySetAsDamageable hero 1",
    "script +48 = 1",
    0
};
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_parent, 0, sizeof(g_parent)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_startAt = g_numbers = g_facts = g_speaking = g_timers = g_time = g_rand = g_talk = g_talks = g_paused = g_slow = g_tries = 0; g_health[0] = 0; g_hits = ""; g_owners[0] = 5; g_handle[0] = 5; g_exitName = "exit"; g_scene = scene;
    g_entity[1] = (unsigned long)g_game; Make((void**)(g_entity + 2), "me"); g_entity[5] = (unsigned long)g_parent;
    switch (scene) {
    case 0: g_talks = 2; g_health[0] = 10.0f; g_hits = "..mkmmmm.m" "......bcbbbbb" ".....l.....llllll"; break;
    case 1: g_talks = 1; g_slow = g_rand = 1; g_hits = "....bclmmmmmmm....mllbbbbbbb....cmlb.....llllll"; break;
    }
    std::memcpy(g_parentWas, g_parent, sizeof(g_parent)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Gone() { CHECK(g_strings == 2 * g_threads && g_owners[0] == 5 + g_threads && g_handle[0] == 5 && g_objects == 0 && g_timers == 0 && g_paused == 0); }      // what is left belongs to the threads
static void Run(int scene, const char* const* expected)
{
    static char all[600][160]; int lines = 0; while (expected[lines]) ++lines;
    Reset(scene); NScript::Access::Run(g_entity); Look(); Gone(); int questions = g_asked;
    CHECK(g_lines == lines); bool same = g_lines == lines; for (int n = 0; n < g_lines && n < lines; ++n) if (std::strcmp(g_log[n], expected[n])) { ++g_failed; same = false; }
    if (!same) { for (int m = 0; m < g_lines; ++m) std::printf("LOG x|%s\n", g_log[m]); std::printf("LOG x|=\n"); }
    int whole = g_lines; std::memcpy(all, g_log, sizeof(all));
    OwnMap(); CHECK(g_objects == 0);
    for (int k = 1; k <= questions; ++k) {                                                                      // every way out
        Reset(scene); g_stopAt = k; NScript::Access::Run(g_entity); Look(); CHECK(g_asked == k && g_lines <= whole); Gone();
        for (int j = 0; j < g_lines; ++j) CHECK(!std::strcmp(all[j], g_log[j]));
    }
}
// The deleting destructor of the handle, slot 0 of its class table in the row's object; constructor and destructor are declared only here, so the object must have them
static unsigned long g_place[6]; static int g_deletedPlace, g_deletedInfo, g_deleteFunc; static CCPPointerInfo* g_info; static int g_data;
void __cdecl operator delete(void* block) { if (block == g_place + 1) { CHECK(g_objects == 0); ++g_deletedPlace; } else if (block && block == g_info) { CHECK(g_deleteFunc == 1); ++g_deletedInfo; } else std::free(block); }
static void __fastcall DeleteData(void* data) { CHECK(data == &g_data && g_objects == 1); ++g_deleteFunc; }
static void DeletingDestructor()
{
    typedef void* (__fastcall* TSlot0)(void* self, int, unsigned int flags); static unsigned long info[3]; g_objects = 0;
    for (int owners = 0; owners < 3; ++owners) for (unsigned int flags = 0; flags < 4; ++flags) {                // no counted block, the last owner, one of two
        std::memset(g_place, 0xcc, sizeof(g_place)); g_deletedPlace = g_deletedInfo = g_deleteFunc = 0;
        CScriptGameResourceObjectScriptedThingBase* handle = new (g_place + 1) CScriptGameResourceObjectScriptedThingBase; CHECK(g_objects == 1 && g_place[3] == 0 && g_place[4] == 0);
        g_info = owners ? new (info) CCPPointerInfo(owners, DeleteData, &g_data) : 0; g_place[3] = owners ? (unsigned long)&g_data : 0; g_place[4] = (unsigned long)g_info;
        void* table = *(void**)handle; g_tableAtEnd = 0; void* result = (*(TSlot0**)handle)[0](handle, 0, flags);
        CHECK(result == handle && g_objects == 0 && g_deletedPlace == (int)(flags & 1));
        CHECK(g_deleteFunc == (owners == 1) && g_deletedInfo == (owners == 1) && (owners != 2 || info[0] == 1));
        CHECK(g_tableAtEnd && g_tableAtEnd != table && *(void**)g_tableAtEnd != *(void**)table);                  // the base part has its own table by then
        CHECK(g_place[0] == 0xcccccccc && g_place[5] == 0xcccccccc);
    }
}
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; for (int j = 0; j < 90; ++j) g_thingSlots[j] = g_implSlots[j] = (void*)Never;
    g_slots[7] = (void*)NewScriptFrame; g_slots[8] = (void*)StartScriptingEntity; g_slots[371] = (void*)FixMovieSequenceCamera; g_slots[376] = (void*)Pause; g_slots[511] = (void*)EntitySetAsDrawable; g_slots[70] = (void*)GetHero; g_slots[413] = (void*)CameraUseCameraPoint; g_slots[72] = (void*)GetThingWithScriptName; g_slots[365] = (void*)AddPersonToConversation; g_slots[366] = (void*)AddLineToConversation; g_slots[265] = (void*)ModifyThingHealth; g_slots[335] = (void*)UpdateQuestInfoCounter; g_slots[517] = (void*)EntitySetAsKillable; g_slots[601] = (void*)EntitySetInFaction; g_slots[521] = (void*)EntitySetAllowBossPhaseChanges; g_slots[327] = (void*)AddQuestInfoCounter; g_slots[321] = (void*)DisplayQuestInfo; g_slots[523] = (void*)EntitySetBossPhase; g_slots[516] = (void*)EntitySetAsDamageable; g_slots[698] = (void*)CacheMusicSet; g_slots[338] = (void*)RemoveQuestInfoElement; g_slots[108] = (void*)RemoveThing; g_slots[89] = (void*)SetTimer; g_slots[90] = (void*)GetTimer; g_slots[370] = (void*)StartMovieSequence; g_slots[379] = (void*)PauseAllNonScriptedEntities; g_slots[264] = (void*)GetHealth; g_slots[368] = (void*)IsConversationActive; g_slots[364] = (void*)AddNewConversation; g_slots[541] = (void*)EntityWillTeleportToArea;
    g_thingSlots[6] = (void*)OfGetPos; g_thingSlots[24] = (void*)OfMsgIsHitByWithWeapon; g_thingSlots[41] = (void*)OfMsgIsHitBySpecialAbilityFrom;
    Run(0, g_expected0);
    Run(1, g_expected1);
    DeletingDestructor();
    std::printf(g_failed ? "00d647f0_TEST FAIL\n" : "00d647f0_TEST PASS\n");
    return g_failed != 0;
}
