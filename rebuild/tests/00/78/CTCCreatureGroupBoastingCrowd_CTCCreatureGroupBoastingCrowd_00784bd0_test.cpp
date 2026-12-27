// Behaviour test for 0x00784BD0 CTCCreatureGroupBoastingCrowd::~CTCCreatureGroupBoastingCrowd(). It links the row's own object.
// From the code in Fable.exe: with a living hero at +0x24 the crowd goes to state 0, one opinion source is cleared for each one counted at +0x3c, and the boasting component of the hero is told. The pointer and the base go in every case.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#include "stlport/fable_map.h"
#include "engine/CThingAICreature.h"
#include "engine/CGroupMemberData.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CROWD_STATE_PASS33
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_BERSERK_CLEANUP_PASS29
class CTCBase;
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCreatureGroupBoastingCrowd.h"
#include "engine/CTCBoastingCrowdControl.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/COpinionReactionManager.h"
#include "engine/CWorld.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_thing[0x100], g_blob[0x400];
static char* g_obj; static char g_log[2048]; static bool g_quiet;
static void Log(const char* what, const void* where)            // what ran, and for which offset of the object
{
    if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%slocal ", what);
}
// A stand-in of a base with bases of its own notes one line for all of them.
static void Instead(const char* what, const void* where) { g_log[0] = 0; Log(what, where); }
static char g_ran[128]; static void Ran(char who) { size_t n = strlen(g_ran); if (n < 126) g_ran[n] = who; }
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
struct Node { Node* next; Node* prev; };                        // a list's own node
struct TreeNode { bool black; TreeNode* parent; TreeNode* left; TreeNode* right; };
void operator delete(void* p) { if (p == g_obj) strcat(g_log, "delete "); free(p); }
// Stand-ins for the functions that the object calls or has in its class table. Each notes that it ran.
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) { ToBeRemoved = false; IsInGlobalUpdateTCs = false; CHECK((void*)&thing == (void*)g_thing); Log("base+", this); }
CTCBase::~CTCBase() { Log("base-", this); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log("ptr-", this); }
CTCCreatureGroup::~CTCCreatureGroup() { Log("group-", this); g_quiet = true; }
bool CTCCreatureGroup::ActivateMember(CThingAICreature const *) { Ran('P'); return false; }
bool CTCCreatureGroup::AddNewMember(CThingAICreature const *) { Ran('P'); return false; }
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Ran('B'); }
void CTCBase::Copy(CTCBase const &) { Ran('B'); }
bool CTCCreatureGroup::DeactivateMember(CThingAICreature const *) { Ran('P'); return false; }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('B'); }
void CTCCreatureGroupBoastingCrowd::FrameUpdate() { Ran('D'); }
CCharString CTCCreatureGroupBoastingCrowd::GetClassTypeName() const { Ran('D'); return *(const CCharString*)g_blob; }
ETCInterfaceType CTCCreatureGroupBoastingCrowd::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Ran('B'); }
bool CTCCreatureGroupBoastingCrowd::HasFrameUpdate() const { Ran('D'); return false; }
void CTCBase::InitialActivate() { Ran('B'); }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
void CTCBase::OnCreate() { Ran('B'); }
void CTCBase::OnDie() { Ran('B'); }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Ran('B'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
bool CTCCreatureGroup::RemoveMember(CThingAICreature const *) { Ran('P'); return false; }
void CTCBase::RenderUpdate(float) { Ran('B'); }
bool CTCBase::Validate(CCharString &) const { Ran('B'); return false; }
CCharString::CCharString(const CCharString&) { }
template<> std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CGroupMemberData>, std::_Select1st<std::pair<unsigned __int64 const, CGroupMemberData> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CGroupMemberData> > >::~_Rb_tree() { Log("tree-", this); }
void CTCBase::FrameUpdate() { Ran('B'); }
CCharString CTCCreatureGroup::GetClassTypeName() const { Ran('P'); return *(const CCharString*)g_blob; }
ETCInterfaceType CTCCreatureGroup::GetInterfaceType() const { Ran('P'); return (ETCInterfaceType)0; }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
typedef std::pair<ETCInterfaceType, CTCBase*> Entry;
static Entry g_entries[2]; static bool g_member;
static void SetComponent(ETCInterfaceType type, void* component)         // the thing has this one component, or none
{
    unsigned long* bits = &At<unsigned long>(g_thing, 0x20); memset(bits, 0, 36); if (component) bits[type >> 5] = 1UL << (type & 31);
    g_entries[0].first = type; g_entries[0].second = (CTCBase*)component; At<void*>(g_thing, 0x44) = g_entries; At<void*>(g_thing, 0x48) = g_entries + 1; At<void*>(g_thing, 0x4c) = g_entries + 1;
}
static unsigned char g_worldBytes[0x100], g_boast[0x40]; static CBaseObject* g_hero;
CBaseObject* CBaseIntelligentPointer::GetPItem() const { CHECK((char*)this == g_obj + 0x24); return g_hero; }
CWorld& CTCBase::GetWorld() const { return *(CWorld*)g_worldBytes; }
void COpinionReactionManager::ClearOpinionSource(CThing& thing, bool all) { CHECK((void*)this == (void*)(g_blob + 0x80) && (void*)&thing == (void*)g_thing && all); strcat(g_log, "clear "); }
void CTCBoastingCrowdControl::OnKillCrowd(CThing& thing) { CHECK((void*)this == (void*)g_boast && (void*)&thing == (void*)g_thing); strcat(g_log, "kill "); }
void CTCCreatureGroupBoastingCrowd::EnterCrowdState(CTCCreatureGroupBoastingCrowd::EBoastingCrowdState state) { CHECK((char*)this == g_obj); sprintf(g_log + strlen(g_log), "state%d ", (int)state); }
static unsigned char g_object[0x400];
static void Destroy() { g_log[0] = 0; g_quiet = false; ((CTCCreatureGroupBoastingCrowd*)g_object)->CTCCreatureGroupBoastingCrowd::~CTCCreatureGroupBoastingCrowd(); }
int main()
{
    g_obj = (char*)g_object;
    At<void*>(g_worldBytes, 0x74) = g_blob + 0x80;
    static const char* const expected[5] = { "ptr-24 group-0 ", "ptr-24 group-0 ", "state0 ptr-24 group-0 ", "state0 clear clear ptr-24 group-0 ", "state0 clear clear kill ptr-24 group-0 " };
    for (int i = 0; i < 5; ++i) {
        memset(g_object, 0, sizeof g_object); At<long>(g_object, 0x3c) = i == 2 ? 0 : 2; g_hero = i == 0 ? 0 : (CBaseObject*)g_thing; g_thing[0x91] = i == 1; SetComponent(TCI_BOASTING_CROWD_CONTROL, i == 4 ? g_boast : 0);
        Destroy();
        CHECK(strcmp(g_log, expected[i]) == 0 && At<long>(g_object, 0x3c) == (i < 2 ? 2 : 0));
    }
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("00784bd0_TEST PASS\n");
    return 0;
}
