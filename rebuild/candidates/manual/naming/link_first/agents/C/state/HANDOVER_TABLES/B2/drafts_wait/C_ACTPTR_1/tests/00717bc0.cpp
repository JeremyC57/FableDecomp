// Behaviour test for 0x00717BC0: NTCScriptedControl::CActionOverheadTalkToThing::CActionOverheadTalkToThing(CThing& target, const char* text_name, ETextGroupSelectionMethod selection_method) -- a talk action over the head: the messages of the text
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CScriptConversation.h"
#include "engine/NTCScriptedControl_CActionOverheadTalkToThing.h"
#include "engine/CDateAndTime.h"
#ifndef FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#endif
#include "engine/C3DVector.h"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
// Calls one function of a class table with zeros for its arguments (the first one a place for a result).
static void CallSlot(void* object, int slot, int words)
{
    union { void* at; void (Any::*f0)(); void (Any::*f1)(void*); void (Any::*f2)(void*, int); void (Any::*f3)(void*, int, int); void (Any::*f4)(void*, int, int, int); void (Any::*f5)(void*, int, int, int, int); void (Any::*f6)(void*, int, int, int, int, int); void (Any::*f7)(void*, int, int, int, int, int, int); } u;
    u.at = (*(void***)object)[slot]; Any* any = (Any*)object; g_last = "";
    switch (words) {
    case 0: (any->*u.f0)(); break;
    case 1: (any->*u.f1)(g_blob); break;
    case 2: (any->*u.f2)(g_blob, 0); break;
    case 3: (any->*u.f3)(g_blob, 0, 0); break;
    case 4: (any->*u.f4)(g_blob, 0, 0, 0); break;
    case 5: (any->*u.f5)(g_blob, 0, 0, 0, 0); break;
    case 6: (any->*u.f6)(g_blob, 0, 0, 0, 0, 0); break;
    case 7: (any->*u.f7)(g_blob, 0, 0, 0, 0, 0, 0); break;
    }
}
struct Slot { int index; int words; const char* function; };
static void CheckTable(void* object, const Slot* slots)
{
    for (; slots->function; ++slots) { CallSlot(object, slots->index, slots->words); if (strcmp(g_last, slots->function)) { ++g_fails; printf("slot %d: %s, expected %s\n", slots->index, g_last, slots->function); } }
    g_log[0] = 0;
}
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
static void* g_thing[3] = { 0, (void*)0x77, 0 };                                  // the script thing that GetScriptThing returns, without a count block
static int g_count;                                                                // how many messages the text has
// Stand-ins.
NTCScriptedControl::CActionTalkBase::CActionTalkBase(CThing& target, bool listen, bool tags, bool sound) : PTargetThing(*(const CScriptThing*)g_thing) { CHECK(&target == (CThing*)g_blob); g_log[0] = 0; sprintf(g_log, "talk%d,%d,%d ", listen, tags, sound); }
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CCharString::CCharString(const CCharString&) { *(void**)this = 0; }
CCharString::CCharString() { }
CScriptThing::CScriptThing(const CScriptThing& other) { ((void**)this)[1] = ((void**)&other)[1]; ((void**)this)[2] = ((void**)&other)[2]; Log("thing+", this); }
CSubtitledMessage::CSubtitledMessage(const CSubtitledMessage&) { strcat(g_log, "copy "); }
CWideString::CWideString() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCharString::~CCharString() { }                                                      // the members of a message
CSubtitledMessage::~CSubtitledMessage() { strcat(g_log, "message- "); }
CWideString::~CWideString() { }
CCharString const & CCharString::operator=(CCharString const &) { Log("CCharString::operator=", this); return *(CCharString const*)g_blob; }
CWideString const & CWideString::operator=(CWideString const &) { Log("CWideString::operator=", this); return *(CWideString const*)g_blob; }
void CScriptThing::DecrementScriptCounter() { Log("CScriptThing::DecrementScriptCounter", this); }
void NTCScriptedControl::CActionOverheadTalkToThing::DisplayText() { Log("NTCScriptedControl::CActionOverheadTalkToThing::DisplayText", this); }
CCharString NTCScriptedControl::CActionOverheadTalkToThing::GetActionName() const { Log("NTCScriptedControl::CActionOverheadTalkToThing::GetActionName", this); return *(const CCharString*)g_blob; }
bool CScriptThing::GetActivationTriggerStatus() const { Log("CScriptThing::GetActivationTriggerStatus", this); return false; }
float CScriptThing::GetAngleXY() const { Log("CScriptThing::GetAngleXY", this); return 0.0f; }
CCharString CScriptThing::GetCurrentMapName() const { Log("CScriptThing::GetCurrentMapName", this); return *(const CCharString*)g_blob; }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { Log("CScriptThing::GetCurrentScriptPriority", this); return (EScriptAIPriority)0; }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { Log("CScriptThing::GetCurrentStateGroupType", this); return (EAIStateGroupType)0; }
CCharString CScriptThing::GetDataString() const { Log("CScriptThing::GetDataString", this); return *(const CCharString*)g_blob; }
CCharString CScriptThing::GetDefName() const { Log("CScriptThing::GetDefName", this); return *(const CCharString*)g_blob; }
C3DVector CScriptThing::GetFocalPos() const { Log("CScriptThing::GetFocalPos", this); return *(const C3DVector*)g_blob; }
CCharString CScriptThing::GetHomeMapName() const { Log("CScriptThing::GetHomeMapName", this); return *(const CCharString*)g_blob; }
C3DVector CScriptThing::GetHomePos() const { Log("CScriptThing::GetHomePos", this); return *(const C3DVector*)g_blob; }
void __fastcall CSubtitledMessage::GetMessagesFromTextName(CArray<CSubtitledMessage>& messages, const char* text, const char* group, ETextGroupSelectionMethod method)
{
    CHECK(strcmp(text, "TEXT_NAME") == 0 && group == 0 && ((char**)&messages)[0] == 0 && ((char**)&messages)[1] == 0 && ((char**)&messages)[2] == 0); sprintf(g_log + strlen(g_log), "find%d ", method);
    char* data = (char*)calloc(g_count + 1, 0x44); ((char**)&messages)[0] = data; ((char**)&messages)[1] = data + g_count * 0x44; ((char**)&messages)[2] = data + (g_count + 1) * 0x44;
}
CCharString const & CScriptThing::GetName() const { Log("CScriptThing::GetName", this); return *(CCharString const*)g_blob; }
CThing * CScriptThing::GetPThing() const { Log("CScriptThing::GetPThing", this); return 0; }
unsigned __int64 CScriptThing::GetPThingUniqueID() const { Log("CScriptThing::GetPThingUniqueID", this); return 0; }
C3DVector const & CScriptThing::GetPos() const { Log("CScriptThing::GetPos", this); return *(C3DVector const*)g_blob; }
long CScriptThing::GetScriptCounter() { Log("CScriptThing::GetScriptCounter", this); return 0; }
CScriptThing CThing::GetScriptThing() const { CHECK(this == (const CThing*)g_blob); return CScriptThing(*(const CScriptThing*)g_thing); }
void CScriptThing::IncrementScriptCounter() { Log("CScriptThing::IncrementScriptCounter", this); }
bool CScriptThing::IsAlive() const { Log("CScriptThing::IsAlive", this); return false; }
bool CScriptThing::IsAwareOfHero() const { Log("CScriptThing::IsAwareOfHero", this); return false; }
bool CScriptThing::IsBeingCarriedBy(CCharString const &) const { Log("CScriptThing::IsBeingCarriedBy", this); return false; }
bool CScriptThing::IsDead() const { Log("CScriptThing::IsDead", this); return false; }
bool CScriptThing::IsEqualTo(CScriptThing const &) const { Log("CScriptThing::IsEqualTo", this); return false; }
bool CScriptThing::IsNull() const { Log("CScriptThing::IsNull", this); return false; }
bool CScriptThing::IsOpenDoor() const { Log("CScriptThing::IsOpenDoor", this); return false; }
bool CScriptThing::IsSneaking() const { Log("CScriptThing::IsSneaking", this); return false; }
bool CScriptThing::IsSummonedCreature() const { Log("CScriptThing::IsSummonedCreature", this); return false; }
bool CScriptThing::IsUnconscious() const { Log("CScriptThing::IsUnconscious", this); return false; }
bool CScriptThing::IsUsable() const { Log("CScriptThing::IsUsable", this); return false; }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { Log("CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything", this); return false; }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { Log("CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything", this); return false; }
bool CScriptThing::MsgExpressionPerformedTo(CCharString &) const { Log("CScriptThing::MsgExpressionPerformedTo", this); return false; }
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long, std::allocator<unsigned long> > &) const { Log("CScriptThing::MsgGetThingsKilled", this); return false; }
bool CScriptThing::MsgHitEnemyWithBareHands() const { Log("CScriptThing::MsgHitEnemyWithBareHands", this); return false; }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { Log("CScriptThing::MsgHitEnemyWithMeleeWeapon", this); return false; }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { Log("CScriptThing::MsgHitEnemyWithRangedWeapon", this); return false; }
bool CScriptThing::MsgHitFriendWithBareHands() const { Log("CScriptThing::MsgHitFriendWithBareHands", this); return false; }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { Log("CScriptThing::MsgHitFriendWithMeleeWeapon", this); return false; }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { Log("CScriptThing::MsgHitFriendWithRangedWeapon", this); return false; }
long CScriptThing::MsgHowLongWasExpressionPerformed() const { Log("CScriptThing::MsgHowLongWasExpressionPerformed", this); return 0; }
bool CScriptThing::MsgIsHitBy(CCharString const &) const { Log("CScriptThing::MsgIsHitBy", this); return false; }
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(CCharString const &) const { Log("CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom", this); return false; }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(CCharString const &) const { Log("CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom", this); return false; }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(CCharString const &) const { Log("CScriptThing::MsgIsHitByAnySpecialAbilityFrom", this); return false; }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, CCharString const &) const { Log("CScriptThing::MsgIsHitBySpecialAbilityFrom", this); return false; }
bool CScriptThing::MsgIsHitByWithDecapitate(CCharString const &) const { Log("CScriptThing::MsgIsHitByWithDecapitate", this); return false; }
bool CScriptThing::MsgIsHitByWithFlourish(CCharString const &) const { Log("CScriptThing::MsgIsHitByWithFlourish", this); return false; }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(CCharString const &, float &) const { Log("CScriptThing::MsgIsHitByWithProjectileWeapon", this); return false; }
bool CScriptThing::MsgIsHitByWithWeapon(CCharString const &, CCharString const &) const { Log("CScriptThing::MsgIsHitByWithWeapon", this); return false; }
bool CScriptThing::MsgIsKicked() const { Log("CScriptThing::MsgIsKicked", this); return false; }
bool CScriptThing::MsgIsKilledBy(CCharString const &) const { Log("CScriptThing::MsgIsKilledBy", this); return false; }
bool CScriptThing::MsgIsKnockedOutBy(CCharString const &) const { Log("CScriptThing::MsgIsKnockedOutBy", this); return false; }
bool CScriptThing::MsgIsPresentedWithItem(CCharString &) const { Log("CScriptThing::MsgIsPresentedWithItem", this); return false; }
bool CScriptThing::MsgIsTalkedToBy(CCharString const &) const { Log("CScriptThing::MsgIsTalkedToBy", this); return false; }
bool CScriptThing::MsgIsTriggeredBy(CCharString const &) const { Log("CScriptThing::MsgIsTriggeredBy", this); return false; }
bool CScriptThing::MsgIsUsedBy(CCharString const &) const { Log("CScriptThing::MsgIsUsedBy", this); return false; }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString &) const { Log("CScriptThing::MsgOnCutSceneAnimEvent", this); return false; }
bool CScriptThing::MsgOnMoralityChanged(long &) const { Log("CScriptThing::MsgOnMoralityChanged", this); return false; }
bool CScriptThing::MsgOpenedChest() const { Log("CScriptThing::MsgOpenedChest", this); return false; }
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { Log("CScriptThing::MsgPerformedAnyAggressiveSpecialAbility", this); return false; }
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { Log("CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility", this); return false; }
bool CScriptThing::MsgPerformedAnySpecialAbility() const { Log("CScriptThing::MsgPerformedAnySpecialAbility", this); return false; }
bool CScriptThing::MsgPerformedFlourish() const { Log("CScriptThing::MsgPerformedFlourish", this); return false; }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { Log("CScriptThing::MsgPerformedSpecialAbility", this); return false; }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { Log("CScriptThing::MsgPerformedSuccessfulFlourish", this); return false; }
bool CScriptThing::MsgReceivedInventoryItem() const { Log("CScriptThing::MsgReceivedInventoryItem", this); return false; }
bool CScriptThing::MsgReceivedMoney(long &) const { Log("CScriptThing::MsgReceivedMoney", this); return false; }
bool CScriptThing::MsgTalkedToAnyone() const { Log("CScriptThing::MsgTalkedToAnyone", this); return false; }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { Log("CScriptThing::MsgWhoExpressedToMe", this); return *(const CScriptThing*)g_blob; }
CScriptThing CScriptThing::MsgWhoHitMe() const { Log("CScriptThing::MsgWhoHitMe", this); return *(const CScriptThing*)g_blob; }
CScriptThing CScriptThing::MsgWhoKilledMe() const { Log("CScriptThing::MsgWhoKilledMe", this); return *(const CScriptThing*)g_blob; }
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { Log("CScriptThing::MsgWhoKnockedMeOut", this); return *(const CScriptThing*)g_blob; }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { Log("CScriptThing::MsgWhoTalkedToMe", this); return *(const CScriptThing*)g_blob; }
void NTCScriptedControl::CActionTalkBase::OnActivate() { Log("NTCScriptedControl::CActionTalkBase::OnActivate", this); }
void CTCScriptedControl::CActionBase::OnAdd() { Log("CTCScriptedControl::CActionBase::OnAdd", this); }
void NTCScriptedControl::CActionTalkBase::OnAdd() { Log("NTCScriptedControl::CActionTalkBase::OnAdd", this); }
void CTCScriptedControl::CActionBase::OnCleanup() { Log("CTCScriptedControl::CActionBase::OnCleanup", this); }
void NTCScriptedControl::CActionTalkBase::OnCleanup() { Log("NTCScriptedControl::CActionTalkBase::OnCleanup", this); }
void CScriptThing::SetActivationTriggerStatus(bool) { Log("CScriptThing::SetActivationTriggerStatus", this); }
void CScriptThing::SetAsUsable(bool) { Log("CScriptThing::SetAsUsable", this); }
void CScriptThing::SetDataString(CCharString const &) { Log("CScriptThing::SetDataString", this); }
void CScriptThing::SetFriendsWithEverythingFlag(bool) { Log("CScriptThing::SetFriendsWithEverythingFlag", this); }
void CScriptThing::SetToKillOnLevelUnload(bool) { Log("CScriptThing::SetToKillOnLevelUnload", this); }
void NTCScriptedControl::CActionOverheadTalkToThing::Update() { Log("NTCScriptedControl::CActionOverheadTalkToThing::Update", this); }
void NTCScriptedControl::CActionTalkBase::Update() { Log("NTCScriptedControl::CActionTalkBase::Update", this); }
void CScriptThing::UpdateThingAttachment() { Log("CScriptThing::UpdateThingAttachment", this); }

static const Slot g_slots[] = {                       // class table 0x012659FC of Fable.exe
    { 1, 0, "NTCScriptedControl::CActionOverheadTalkToThing::Update" },
    { 2, 0, "NTCScriptedControl::CActionTalkBase::OnActivate" },
    { 3, 0, "NTCScriptedControl::CActionTalkBase::OnAdd" },
    { 4, 1, "NTCScriptedControl::CActionOverheadTalkToThing::GetActionName" },
    { 5, 0, "NTCScriptedControl::CActionTalkBase::OnCleanup" },
    { 6, 0, "NTCScriptedControl::CActionOverheadTalkToThing::DisplayText" },
    { 0, 0, 0 } };
static void Test()
{
    for (int k = 0; k < 6; ++k) {
        char* memory = Memory(0xAB); g_count = k / 2; new (memory) NTCScriptedControl::CActionOverheadTalkToThing(*(CThing*)g_blob, "TEXT_NAME", (ETextGroupSelectionMethod)3);
        char want[256]; strcpy(want, "talk0,0,0 find3 "); for (int i = 0; i < g_count * 2; ++i) strcat(want, i < g_count ? "copy " : "message- "); EXPECT(want);      // the list on the stack is destroyed again
        CHECK(sizeof(NTCScriptedControl::CActionOverheadTalkToThing) == 0x98 && At<unsigned char>(memory, 0x90) == 0 && At<unsigned char>(memory, 0x91) == 0 && At<unsigned char>(memory, 0x92) == 0xAB && At<int>(memory, 0x98) == (int)0xABABABAB);
        if (!k) CheckTable(memory, g_slots);
        At<void*>(memory, 0x44) = (k & 1) ? Info(1) : 0; At<int>(memory, 0x30) = At<int>(memory, 0x34) = At<int>(memory, 0x38) = 0; At<void*>(memory, 0x14) = 0;                       // the deleting destructor
        CHECK((((Any*)memory)->*SlotOf(*(void***)memory, 0))(k & 1) == memory); if (k & 1) EXPECT("Release delete CBaseClassNonCopyable::~CBaseClassNonCopyable0 delete "); else EXPECT("CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
    }
}

int main()
{
    Test();
    printf(g_fails ? "00717bc0_TEST FAIL\n" : "00717bc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
