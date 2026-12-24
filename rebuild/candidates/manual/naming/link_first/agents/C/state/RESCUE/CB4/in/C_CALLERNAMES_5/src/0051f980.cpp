// CThingManager::SetSuspendAllAI(CThingManager& thing_manager, const vector<CGenericVar>& params) -- script command: suspend or resume the AI of every scan-visible AI creature (params[0] is the bool)
// Leaf: ?SetSuspendAllAI@CThingManager@@CIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Retail 0x0051F980, 120 bytes (then int3 padding), plain `ret` (__fastcall: thing manager in ecx (unused), params in
//   edx); 0x14-byte frame (the bool, the empty filter temporary, the found vector).
// Callees: 0x0052B270 CThingSearchTools::GetAllThings<CThingAICreature, vector<CThingAICreature*>, CThingFilter_None>,
//   0x00833A10 CThingAICreature::SuspendAI(bool suspend, void* suspender) (called with suspender 0), 0x00BFEA14 free.
// Identity: Ego_r.pdb/FableWin.pdb `?SetSuspendAllAI@CThingManager@@CIXAAV1@ABV?$vector@VCGenericVar@@...@Z` (private
//   static __fastcall, a script/console command taking the thing manager and the parsed argument list); the catalog
//   name is right, only the class was missing. No direct callers (reached through a command table).
// Model: the shared headers.
// Lever: the body of GetAllThings is visible (its instances 0x0052B270 and 0x0052B300 sit right after this TU). With it VC7.1 sees the result vector never escapes, so begin/end stay in ebp/edi across the
//   per-creature calls and the destructor frees the cached start; with GetAllThings only declared both are re-read
//   from the frame every iteration (124 v 120).
// Shape: params[0].GetBool() (+0x14) is read first and kept in its frame byte across the search; the empty
//   CThingFilter_None temporary is homed in the byte below it; the vector's zero stores are scheduled after the pushes.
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
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GETBOOL
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CGenericVar.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingFilter_None.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"

class CThingManager {
private:
    static void __fastcall SetSuspendAllAI(CThingManager& thing_manager, const std::vector<CGenericVar>& params);
    static void __fastcall SetAllBossesToBossPhase(CThingManager& thing_manager, const std::vector<CGenericVar>& params);
};
void __fastcall CThingManager::SetSuspendAllAI(CThingManager& thing_manager, const std::vector<CGenericVar>& params)
{
    bool suspend = params[0].GetBool();
    std::vector<CThingAICreature*> creatures;
    CMainGameComponent::Get()->GetWorld().GetThingSearchTools().GetAllThings<CThingAICreature>(CThingFilter_None(), creatures);
    for (std::vector<CThingAICreature*>::iterator it = creatures.begin(); it != creatures.end(); ++it)
        (*it)->SuspendAI(suspend, 0);
}