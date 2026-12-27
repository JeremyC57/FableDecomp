// Behaviour test for 0x00DA7830 CCorneredGuard::Main: runs the row's own function from the row's object. Every call in its order, what it writes into the script, each thread it starts (run through the class table in the row's object), a scene without memory, and every way out.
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
#include "engine/fable_script_def_global.h"
#include "engine/CSpawnedFunc1.h"
// The script and the entity as far as their names go; the row's object has the function
namespace NScript {
struct Access;
class CQ_MinionClifftopChaseScript : public CScriptBase { public: void GuardChatter(CScriptThing guard); class CCorneredGuard { private: friend struct NScript::Access; virtual void Main(); }; };
struct Access { static void Run(void* entity) { ((CQ_MinionClifftopChaseScript::CCorneredGuard*)entity)->CQ_MinionClifftopChaseScript::CCorneredGuard::Main(); } };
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
CCharString FABLE_FASTCALL operator+(const CCharString& left, const CCharString& right) { char s[90]; std::strcpy(s, Text(left)); std::strcat(s, Text(right)); return CCharString(s); }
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
bool CScriptThing::IsDead() const STUBR(0)
bool CScriptThing::IsNull() const STUBR(0)
bool CScriptThing::IsEqualTo(const CScriptThing& a0) const STUBR(0)

CScriptThing::~CScriptThing() { }
CScriptThing::CScriptThing(const CScriptThing& other) : PImp(other.PImp) { *(const void**)this = *(const void* const*)&other; }
CScriptThing::CScriptThing() { }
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
bool CEntityScriptBase::IsActiveThreadTerminating() const { return Ends(this, g_entity); }
// Places of the class table that only this row's own CScriptThing names
#pragma comment(linker, "/alternatename:?ta0000@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta0001@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta0010@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta0011@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta0100@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta0101@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta0110@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta0111@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta1000@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta1001@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta1010@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta1011@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta1100@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta1101@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta1110@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?ta1111@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?tb00@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?tb01@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?tb10@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?tb11@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td00000@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td00001@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td00010@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td00011@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td00100@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td00101@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td00110@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td00111@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td01000@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td01001@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td01010@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td01011@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td01100@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td01101@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td01110@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td01111@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td10000@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td10001@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td10010@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td10011@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td10100@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td10101@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td10110@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td10111@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td11000@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td11001@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td11010@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td11011@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td11100@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td11101@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td11110@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?td11111@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te0000@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te0001@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te0010@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te0011@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te0100@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te0101@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te0110@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te0111@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te1000@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te1001@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te1010@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te1011@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te1100@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te1101@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te1110@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?te1111@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?tf00@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?tf01@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?tf10@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?tf11@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?tg@CScriptThing@@UBEXXZ=_VirtualTrap")
#pragma comment(linker, "/alternatename:?v00@CPredicateBase@NScript@@UAEXXZ=_VirtualTrap")
extern "C" void __cdecl VirtualTrap() { Unexpected(__LINE__); }
CDefPointer<const CScriptDef> pGlobalScriptDef; static unsigned long g_def[0x800]; static int g_alive;
static bool __fastcall ThingIsAlive(void**, int) { return g_alive != 0; }
static float g_dist; bool __fastcall IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance) { bool r = g_dist > distance; Look(); Log("Over %s %s %g = %d", Name(a), Name(b), distance, r); return r; }
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& predicate) { CHECK((void*)this == g_entity && (void*)&predicate != 0 && g_owners[0] == 6); Look(); Log("predicate"); }
static bool __fastcall ThingMsgIsHitBy(void* self, int, const CCharString& who) { char s[60]; std::sprintf(s, "hit by '%s'", Text(who)); bool r = g_yes && !std::strcmp(g_yes, s); Log("%s = %d", s, r); return r; }
template void CSpawnedFunc1<NScript::CQ_MinionClifftopChaseScript, CScriptThing>::SuspendableProcess();                         // the thread's body, home 0x00DA77F0
void NScript::CQ_MinionClifftopChaseScript::GuardChatter(CScriptThing guard) { CHECK((void*)this == g_script); Log("GuardChatter %s", Name(guard)); }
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
// A thread: function, script and argument behind the shared part; it is run through slot 4 of its table
void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* thread, const CCharString& region)
{
    CHECK((void*)this == g_script); Look(); if (!thread) { CHECK(g_noMemory); Log("spawn nothing"); return; }
    ++g_threads; CHECK(((void**)thread)[0x38 / 4] == g_script); Log("spawn %s %d '%s'", Text(thread->Name), (int)thread->ID, Text(region));
    CHECK(!thread->StopRunning); thread->SuspendableProcess(); CHECK(thread->StopRunning);
}
// The game interface: a table of 920 functions, only the ones named here may be called
static void EachFrame();
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); Look(); Log("frame %d", ++g_frame); if (g_frame > 60) Unexpected(__LINE__); EachFrame(); }
static void* __fastcall GetNearestWithScriptName(void* self, int, void** out, const CScriptThing& a, const CCharString& b) { CHECK(self == g_game); Look(); Log("GetNearestWithScriptName %s %s", Name(a), Text(b)); return Give(out, "attacker"); }
static void* __fastcall GetHero(void* self, int) { CHECK(self == g_game); return Hero(); }
static void __fastcall GiveThingBestEnemyTarget(void* self, int, const CScriptThing& a, const CScriptThing& b) { CHECK(self == g_game); Look(); Log("GiveThingBestEnemyTarget %s %s", Name(a), Name(b));  }
static void __fastcall ModifyThingHealth(void* self, int, const CScriptThing& a, float b, int c) { CHECK(self == g_game); Look(); Log("ModifyThingHealth %s %g %d", Name(a), b, c & 255);  }
static void __fastcall DisplayQuestInfo(void* self, int, int a) { CHECK(self == g_game); Look(); Log("DisplayQuestInfo %d", a & 255);  }
static long __fastcall AddQuestInfoBarHealth(void* self, int, const CScriptThing& a, const unsigned long& b, const CCharString& c, float d) { CHECK(self == g_game); Look(); Log("AddQuestInfoBarHealth %s %08lx %s %g", Name(a), b, Text(c), d); return 71; }
static long __fastcall AddNewConversation(void* self, int, const CScriptThing& a, int b, int c) { CHECK(self == g_game); Look(); Log("AddNewConversation %s %d %d", Name(a), b & 255, c & 255); return 80 + ++g_conversations; }
static void __fastcall AddLineToConversation(void* self, int, long a, const CCharString& b, int c, const CScriptThing& d, const CScriptThing& e) { CHECK(self == g_game); Look(); Log("AddLineToConversation %d %s %d %s %s", a, Text(b), c & 255, Name(d), Name(e));  }
static void __fastcall GiveHeroMorality(void* self, int, float a) { CHECK(self == g_game); Look(); Log("GiveHeroMorality %g", a);  }
static void __fastcall EntityFollowThing(void* self, int, const CScriptThing& a, const CScriptThing& b, float c, int d) { CHECK(self == g_game); Look(); Log("EntityFollowThing %s %s %g %d", Name(a), Name(b), c, d & 255);  }
static void __fastcall SetEntityAsRegionFollowing(void* self, int, const CScriptThing& a, const CScriptThing& b, int c) { CHECK(self == g_game); Look(); Log("SetEntityAsRegionFollowing %s %s %d", Name(a), Name(b), c & 255);  }
static void __fastcall RemoveThing(void* self, int, const CScriptThing& a, int b, int c) { CHECK(self == g_game); Look(); Log("RemoveThing %s %d %d", Name(a), b & 255, c & 255);  }
static void EachFrame()
{
    switch (100 * g_scene + g_frame) {
    case 2: g_yes = "hit by ''"; break;
    case 3: g_yes = "hit by 'CorneredGuard'"; break;
    case 4: g_dist = 3.0f; break;
    case 6: g_alive = 0; break;
    case 8: Set(0x4a, 1); break;
    case 103: Set(0x49, 1); break;
    default: break;
    }
}
static const char* const g_expected0[] = {   // both are hit, the hero comes, the attacker dies
    "predicate",
    "frame 1",
    "GetNearestWithScriptName hero MinionAttackingGuard",
    "GiveThingBestEnemyTarget me attacker",
    "GiveThingBestEnemyTarget attacker me",
    "Over me hero 15 = 1",
    "frame 2",
    "hit by '' = 1",
    "ModifyThingHealth me 100 0",
    "hit by 'CorneredGuard' = 0",
    "Over me hero 15 = 1",
    "frame 3",
    "hit by '' = 0",
    "hit by 'CorneredGuard' = 1",
    "ModifyThingHealth attacker 100 0",
    "Over me hero 15 = 1",
    "frame 4",
    "hit by '' = 0",
    "hit by 'CorneredGuard' = 1",
    "ModifyThingHealth attacker 100 0",
    "Over me hero 15 = 0",
    "DisplayQuestInfo 1",
    "AddQuestInfoBarHealth me ff00ff00 HUD_QUEST_ICON_GUARD 1",
    "entity +20 = 71",
    "AddNewConversation me 0 0",
    "AddLineToConversation 81 TEXT_QST_045_GUARD_CALL_FOR_HELP 0 me nobody",
    "entity +1c = 1",
    "frame 5",
    "frame 6",
    "GiveHeroMorality 4.5",
    "AddNewConversation me 0 0",
    "AddLineToConversation 82 TEXT_QST_045_CORNERED_GUARD_THANKS 0 me nobody",
    "EntityFollowThing me hero 3 1",
    "SetEntityAsRegionFollowing hero me 1",
    "spawn ParentClass.GuardChatter 0 ''",
    "GuardChatter me",
    "frame 7",
    "frame 8",
    "RemoveThing me 0 1",
    0
};
static const char* const g_expected1[] = {   // the attacker is dead before
    "predicate",
    "frame 1",
    "GetNearestWithScriptName hero MinionAttackingGuard",
    "GiveThingBestEnemyTarget me attacker",
    "GiveThingBestEnemyTarget attacker me",
    "DisplayQuestInfo 1",
    "AddQuestInfoBarHealth me ff00ff00 HUD_QUEST_ICON_GUARD 1",
    "entity +1c = 1",
    "entity +20 = 71",
    "GiveHeroMorality 4.5",
    "AddNewConversation me 0 0",
    "AddLineToConversation 81 TEXT_QST_045_CORNERED_GUARD_THANKS 0 me nobody",
    "EntityFollowThing me hero 3 1",
    "SetEntityAsRegionFollowing hero me 1",
    "spawn ParentClass.GuardChatter 0 ''",
    "GuardChatter me",
    "frame 2",
    "frame 3",
    "RemoveThing me 0 1",
    0
};
static const char* const g_expected2[] = {   // asked already, no memory
    "predicate",
    "frame 1",
    "GetNearestWithScriptName hero MinionAttackingGuard",
    "spawn nothing",
    "RemoveThing me 0 1",
    0
};
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_script, 0, sizeof(g_script)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_lamp = g_talking = g_conversations = g_blocks = g_noMemory = 0; g_health = 0.0f; g_yes = 0; g_owners[0] = 5; g_scene = scene;
    g_script[16] = (unsigned long)g_game; g_entity[1] = (unsigned long)g_game; Make((void**)(g_entity + 2), "me"); g_entity[5] = (unsigned long)g_script; g_dist = 20.0f; g_alive = 1; 
    switch (scene) {
    case 0:  break;
    case 1: g_alive = 0; break;
    case 2: g_entity[7] = 1; g_noMemory = 1; Set(0x49, 1); break;
    }
    std::memcpy(g_scriptWas, g_script, sizeof(g_script)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Gone() { CHECK(g_blocks == g_threads && g_strings == 2 * g_threads && g_owners[0] == 5 + g_threads); }      // what is left belongs to the threads
static void Run(int scene, const char* const* expected)
{
    static char all[200][160]; int lines = 0; while (expected[lines]) ++lines;
    Reset(scene); NScript::Access::Run(g_entity); Look(); Gone(); int questions = g_asked;
    CHECK(g_lines == lines); bool same = g_lines == lines; for (int n = 0; n < g_lines && n < lines; ++n) if (std::strcmp(g_log[n], expected[n])) { ++g_failed; same = false; }
    if (!same) { for (int m = 0; m < g_lines; ++m) std::printf("LOG x|%s\n", g_log[m]); std::printf("LOG x|=\n"); }
    int whole = g_lines; std::memcpy(all, g_log, sizeof(all));
    for (int k = 1; k <= questions; ++k) {                                                                      // every way out
        Reset(scene); g_stopAt = k; NScript::Access::Run(g_entity); Look(); CHECK(g_asked == k && g_lines <= whole); Gone();
        for (int j = 0; j < g_lines; ++j) CHECK(!std::strcmp(all[j], g_log[j]));
    }
}
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; for (int j = 0; j < 90; ++j) g_thingSlots[j] = g_implSlots[j] = (void*)Never;
    g_slots[7] = (void*)NewScriptFrame; g_slots[77] = (void*)GetNearestWithScriptName; g_slots[70] = (void*)GetHero; g_slots[451] = (void*)GiveThingBestEnemyTarget; g_slots[265] = (void*)ModifyThingHealth; g_slots[321] = (void*)DisplayQuestInfo; g_slots[325] = (void*)AddQuestInfoBarHealth; g_slots[364] = (void*)AddNewConversation; g_slots[366] = (void*)AddLineToConversation; g_slots[156] = (void*)GiveHeroMorality; g_slots[229] = (void*)EntityFollowThing; g_slots[480] = (void*)SetEntityAsRegionFollowing; g_slots[108] = (void*)RemoveThing; *(void**)&pGlobalScriptDef = g_def; ((CScriptDef*)g_def)->MCC_GuardTalkingDistance = 8; ((CScriptDef*)g_def)->MCC_SavedGuardMoralityGain = 4.5f; g_thingSlots[75] = g_implSlots[75] = (void*)ThingIsAlive; g_thingSlots[21] = g_implSlots[21] = (void*)ThingMsgIsHitBy;
    Run(0, g_expected0);
    Run(1, g_expected1);
    Run(2, g_expected2);
    std::printf(g_failed ? "00da7830_TEST FAIL\n" : "00da7830_TEST PASS\n");
    return g_failed != 0;
}
