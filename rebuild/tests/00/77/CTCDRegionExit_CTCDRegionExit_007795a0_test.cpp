// Behaviour test for 0x007795A0 CTCDRegionExit::~CTCDRegionExit(). It links the row's own object.
// From the code in Fable.exe: only with the flag at +0xd and the byte at +0xdf of the world does it end the letter box mode of the display at +0x28 of the main component; then the living hero's region display finishes. The pointer at +0x2a and the base go in every case.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_VT_CTCDRIVERBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCREGIONDISPLAY
#define FABLE_RETAIL_CTCREGIONDISPLAY_FINISHSHOWINGREGIONNAME
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_REGIONLOAD_ACCESSORS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_ENDLETTERBOXMODE
#define FABLE_RETAIL_VT_CTCDREGIONEXIT
class CTCBase;
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/CTCDRegionExit.h"
#include "engine/CTCRegionDisplay.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CWorld.h"
#include "engine/CDisplayEngine.h"
#include "engine/CMainGameComponent.h"
inline bool IsThingAlive(const CThing* thing) { return thing && !thing->IsDead(); }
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
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Ran('B'); }
void CTCBase::Copy(CTCBase const &) { Ran('B'); }
void CTCDRegionExit::CreateAdditionalTCs() { Ran('D'); }
void CTCDriverBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('P'); }
void CTCDRegionExit::FrameUpdate() { Ran('D'); }
CCharString CTCDRegionExit::GetClassTypeName() const { Ran('D'); return *(const CCharString*)g_blob; }
ETCInterfaceType CTCDRegionExit::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Ran('B'); }
bool CTCDRegionExit::HasFrameUpdate() const { Ran('D'); return false; }
void CTCBase::InitialActivate() { Ran('B'); }
bool CTCDRegionExit::IsComponentSerialisable() const { Ran('D'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
bool CTCDriverBase::IsDriver() const { Ran('P'); return false; }
bool CTCDRegionExit::IsDriverType(long) const { Ran('D'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
void CTCBase::OnCreate() { Ran('B'); }
void CTCBase::OnDie() { Ran('B'); }
void CTCDRegionExit::OnInitialActivate() { Ran('D'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCDRegionExit::OnSerialise(CPersistContext &, bool) { Ran('D'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
void CTCBase::RenderUpdate(float) { Ran('B'); }
bool CTCBase::Validate(CCharString &) const { Ran('B'); return false; }
CCharString::CCharString(const CCharString&) { }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Ran('B'); }
void CTCBase::FrameUpdate() { Ran('B'); }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Ran('B'); }
typedef std::pair<ETCInterfaceType, CTCBase*> Entry;
static Entry g_entries[2]; static bool g_member;
static void SetComponent(ETCInterfaceType type, void* component)         // the thing has this one component, or none
{
    unsigned long* bits = &At<unsigned long>(g_thing, 0x20); memset(bits, 0, 36); if (component) bits[type >> 5] = 1UL << (type & 31);
    g_entries[0].first = type; g_entries[0].second = (CTCBase*)component; At<void*>(g_thing, 0x44) = g_entries; At<void*>(g_thing, 0x48) = g_entries + 1; At<void*>(g_thing, 0x4c) = g_entries + 1;
}
CMainGameComponent* CMainGameComponent::PMainGameComponent = (CMainGameComponent*)g_blob;
static unsigned char g_display[0x10], g_worldBytes[0x100], g_region[0x40]; static bool g_noHero;
const CWorld& CTCBase::PeekWorld() const { return *(const CWorld*)g_worldBytes; }
CPlayerManager& CTCBase::GetPlayerManager() { strcat(g_log, "manager "); return *(CPlayerManager*)(g_blob + 0x100); }
CPlayer& CPlayerManager::GetMainPlayer() { CHECK((void*)this == (void*)(g_blob + 0x100)); return *(CPlayer*)(g_blob + 0x200); }
CThingPlayerCreature* CPlayer::GetPControlledCreature() const { CHECK((void*)this == (void*)(g_blob + 0x200)); return g_noHero ? 0 : (CThingPlayerCreature*)g_thing; }
void CDisplayEngine::EndLetterBoxMode() { CHECK((void*)this == (void*)g_display); strcat(g_log, "end "); }
void CTCRegionDisplay::FinishShowingRegionName() { CHECK((void*)this == (void*)g_region); strcat(g_log, "finish "); }
static unsigned char g_object[0x400];
static void Destroy() { g_log[0] = 0; g_quiet = false; ((CTCDRegionExit*)g_object)->CTCDRegionExit::~CTCDRegionExit(); }
int main()
{
    g_obj = (char*)g_object;
    At<void*>(g_blob, 0x28) = g_display; SetComponent(TCI_REGION_DISPLAY, g_region);
    for (int i = 0; i < 16; ++i) {
        memset(g_object, 0, sizeof g_object); g_object[0xd] = i & 1; g_worldBytes[0xdf] = (i & 2) != 0; g_noHero = (i & 4) != 0; g_thing[0x91] = (i & 8) != 0;
        Destroy();
        CHECK(strcmp(g_log, (i & 3) != 3 ? "ptr-2a base-0 " : i == 3 ? "end manager finish ptr-2a base-0 " : "end manager ptr-2a base-0 ") == 0);
    }
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("007795a0_TEST PASS\n");
    return 0;
}
