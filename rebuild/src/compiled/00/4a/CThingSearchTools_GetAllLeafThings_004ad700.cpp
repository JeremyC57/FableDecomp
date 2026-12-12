// CThingSearchTools::GetAllLeafThings(const TFilter& filter, TContainer& result) [TThing = CThingBuilding, TContainer = std::vector<CThingBuilding*>, TFilter = CThingFilter_None] -- append every scan-visible building (type list 3) to the result vector
// Leaf: ??$GetAllLeafThings@VCThingBuilding@@V?$vector@PAVCThingBuilding@@V?$allocator@PAVCThingBuilding@@@std@@@std@@VCThingFilter_None@@@CThingSearchTools@@QBEXABVCThingFilter_None@@AAV?$vector@PAVCThingBuilding@@V?$allocator@PAVCThingBuilding@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AD700, 121 bytes (+ int3 padding) (`ret 8`).
// Callees: PeekTypeList(3) 0x0049C780, vector<const CThingBuilding*>::_M_insert_overflow 0x004AC530; CThingFilter_None inlines to true
// (the catalog label's CThingFilter_HasTC is propagated: the body calls no filter). Caller CWorld::PreparePrimitivesForEngine.
// Identity: byte-identical to the landed twin 0x006D4600 (CThingBuilding*, list 4) apart from the list id and the overflow callee;
// the same model ported (retry12). The parked hand335 model (filter on a pointer, `(TThing*)thing` pushed directly, an explicit
// specialisation stand-in) left the thing in edx: the by-value ThingCast<T> temporary and the template noinline stand-in give ecx.
// Identity (sweep3): TThing = CThingBuilding, TContainer = std::vector<CThingBuilding*> (the landed row said const CThingBuilding).
//   Ego_r/FableWin name GetAllLeafThings with CThingFilter_None only as <CThingBuilding, vector<CThingBuilding*>> (buildings),
//   <CThingVillage, vector<CThingVillage*>> and <CThingAICreature, list<...>>; type list 3 is CThingBuilding (both CThingBuilding
//   ctors construct CThing(3) before the RTTI vtable 0x0124509C), and the const-element GetAllLeafThings exists only with
//   CThingFilter_HasTC (0x004AD780, overflow 0x004AC610). The overflow 0x004AC530 is therefore vector<CThingBuilding*>'s.
// C32X k1 respell (2026-12-12): the PDB owner and callee spellings (Ego_r 004B3430 / FableWin 01B5E670): the public const template
//   member CThingSearchTools::GetAllLeafThings<CThingBuilding, std::vector<CThingBuilding*>, CThingFilter_None> (the landed
//   CThingSearchToolsMethods owner was invented), the protected const PeekTypeList 0x0049C780
//   (?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@J@Z) and STLport's
//   vector<CThingBuilding*>::_M_insert_overflow 0x004AC530, the spellings the Codex row 0x004A1CB0 (its caller) uses.
// Model: the shared header template body (FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY, as the landed 0x00910A90 instance), explicitly
//   instantiated; the thing scan test is the header's IsIncludedInThingScans (FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE).

#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY_CASTARG
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingSearchTools.h"

template void CThingSearchTools::GetAllLeafThings<CThingBuilding, std::vector<CThingBuilding*>, CThingFilter_None>(
    const CThingFilter_None& filter, std::vector<CThingBuilding*>& result) const;
