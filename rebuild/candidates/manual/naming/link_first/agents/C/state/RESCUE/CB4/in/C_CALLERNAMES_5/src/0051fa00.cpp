// CThingManager::SetAllBossesToBossPhase(CThingManager& thing_manager, const vector<CGenericVar>& params) -- script command: move every scan-visible boss creature to the boss phase given in params[0]
// Leaf: ?SetAllBossesToBossPhase@CThingManager@@CIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Retail 0x0051FA00, 193 bytes, plain `ret` (__fastcall: thing manager in ecx (unused), params in edx); 0x1c-byte frame.
// Callees: 0x0052B300 CThingSearchTools::GetAllThings<CThingAICreature, vector<CThingAICreature*>,
//   CFilter_Bind2<CThingFilter_None, CThingFilter_HasTC> >, 0x0040F020 CVectorMap::LowerBound (the inline GetTC),
//   0x007AEDA0 CTCBoss::SetNextBossPhase(long phase, bool) (called with false), 0x00BFEA14 free.
// Identity: Ego_r.pdb/FableWin.pdb `?SetAllBossesToBossPhase@CThingManager@@CIXAAV1@ABV?$vector@VCGenericVar@@...@Z` (private
//   static __fastcall, a script/console command taking the thing manager and the parsed argument list); the catalog
//   name is right, only the class was missing. No direct callers (reached through a command table).
// Model: the shared headers; CGenericVar is the Ego_r.pdb record (its ValSLONG has no accessor in engine/CGenericVar.h).
// Lever: the body of GetAllThings is visible (its instances 0x0052B270 and 0x0052B300 sit right after this TU). With it VC7.1 sees the result vector never escapes, so begin/end stay in ebp/edi across the
//   per-creature calls and the destructor frees the cached start; with GetAllThings only declared both are re-read
//   from the frame every iteration (124 v 120).
// Shape: params[0].ValSLONG (+0x0C) lives in ebx; the search filter is CFilter_Bind2(CThingFilter_None(),
//   CThingFilter_HasTC(TC_BOSS = 0xAD)), two references to an empty byte and the 0xAD word, built in the frame.
//   Each creature's boss component comes from CThing::GetTC(T**), whose result is not tested: HasTC tests bit 13 of the +0x34 word, GetTC copies the key into the frame word the filter used and runs the
//   lower-bound lookup; the never-written local is the esi loaded from that word before the loop (absent -> stale).
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingFilter_None.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CTCBoss.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"

// Ego_r.pdb CGenericVar (0x1c bytes; no STL members, so the PDB offsets hold in retail).
class CGenericVar {
public:
    int           _padding_;                            // +0x00
    long          Type;                                 // +0x04 EGenericVarType
    CCharString   ValString;                            // +0x08
    long          ValSLONG;                             // +0x0C
    unsigned long ValULONG;                             // +0x10
    bool          ValBool;                              // +0x14
    float         ValFloat;                             // +0x18
};

class CThingManager {
private:
    static void __fastcall SetSuspendAllAI(CThingManager& thing_manager, const std::vector<CGenericVar>& params);
    static void __fastcall SetAllBossesToBossPhase(CThingManager& thing_manager, const std::vector<CGenericVar>& params);
};
void __fastcall CThingManager::SetAllBossesToBossPhase(CThingManager& thing_manager, const std::vector<CGenericVar>& params)
{
    long phase = params[0].ValSLONG;
    std::vector<CThingAICreature*> creatures;
    CMainGameComponent::Get()->GetWorld().GetThingSearchTools().GetAllThings<CThingAICreature>(
        CFilter_Bind2<CThingFilter_None, CThingFilter_HasTC>(CThingFilter_None(), CThingFilter_HasTC(CTCBoss::StatGetInterfaceType())), creatures);
    for (std::vector<CThingAICreature*>::iterator it = creatures.begin(); it != creatures.end(); ++it) {
        CTCBoss* boss;
        (*it)->GetTC(&boss);
        boss->SetNextBossPhase(phase, false);
    }
}
