// CTCHitLocations::GetPDefaultHitLocation() -- the non-const accessor: returns PDefaultHitLocation (+0x18).
// Leaf: ?GetPDefaultHitLocation@CTCHitLocations@@QAEPAVCHitLocation@NHitLocations@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00814BE0, 4 bytes, thiscall: `mov eax,[ecx+18h] ; ret`.
// Name evidence: Ego_r.pdb 0x0080D5E0 + FableWin.pdb 0x024E67C0 ?GetPDefaultHitLocation@CTCHitLocations@@QAEPAVCHitLocation@NHitLocations@@XZ,
//   just before the const overload (landed 0x00814BF0), as here. Retail calls it out of line only from CThingGameObject::OnHit 0x00839940.
//   Was the stand-in `DrawGetEnvironment` (a made-up global view).
// TU (rule 3 pilot home 2 of 20, coordinator ruling 2026-12-19): the accessor is the in-class inline body of engine/CTCHitLocations.h
//   (FABLE_RETAIL_HITLOCATIONS_ACTIVATE_PASS30), which retail expands in CHitLocation::SetEnabled 0x00816390 and
//   CTCHitLocations::OnInitialActivate 0x00816AC0; VC7.1 emits its out-of-line copy as a pick-any COMDAT in a TU that uses it. This row
//   emits that same pick-any copy, so the two landed includers' identical copies meet a pick-any home (no LNK2005).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_HITLOCATIONS_ACTIVATE_PASS30
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "rebuild_abi.h"
#include "engine/CThing.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHitLocationsDef.h"
#include "engine/CArmourDef.h"
#include "engine/CTCHitLocations.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the header's inline non-const accessor (the leaf only), so this object emits
// it as a pick-any COMDAT. The helper is internal to this TU (?A0x... namespace) and unreferenced.
typedef NHitLocations::CHitLocation* (CTCHitLocations::*GetPDefaultHitLocationMember)();
GetPDefaultHitLocationMember ReferenceGetPDefaultHitLocation()
{
    return &CTCHitLocations::GetPDefaultHitLocation;
}
}
