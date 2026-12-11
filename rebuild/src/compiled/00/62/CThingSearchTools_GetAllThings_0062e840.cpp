// Leaf: ??$GetAllThings@VCThingMarker@@V?$vector@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@VCThingFilter_HasScriptName@@@CThingSearchTools@@QBEXABVCThingFilter_HasScriptName@@AAV?$vector@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@@Z
// CThingSearchTools::GetAllThings<CThingMarker, std::vector<CThingMarker*>, CThingFilter_HasScriptName>(filter, things) const -- append every
// scan-visible CThingMarker that passes the script-name filter to the vector.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062E840, 153 bytes (+ int3 padding to 160), thiscall, `ret 8`.
// Identity: FableWin.pdb ??$GetAllThings@VCThingMarker@@V?$vector@PAVCThingMarker@@...@VCThingFilter_HasScriptName@@@CThingSearchTools@@QBEX...@Z
//   (donor 0x023E0FD0; one PDB set). The Codex pass 32 row 0x0062CBB0 (CWorld::EATempWorldEventForWhateverYouWant) calls this address with
//   that spelling; the sibling instance 0x0074D940 (HasDefGlobalIndex) is the Ego_r + FableWin spelling of the same template.
// Callees: CThingSearchTools::PeekClassList() const 0x0049C770, CThingFilter_HasScriptName::operator() 0x006A7E30,
//   vector<CThingMarker*>::_M_insert_overflow 0x0062E190 (the spelling the table already binds for 0x0074D940).
// Re-author (C32X run g1, 2026-12-11): was the local model CThingSearchToolsMethods::GetAllThings<CThingMarker, CResultVector<CThingMarker*>,
//   CThingFilter_HasScriptName> (stand-in class, stand-in vector). Now the shared engine/CThingSearchTools.h retail class and its
//   GetAllThings body (FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD: Ego_d's locals and FableWin's /Od statement order, as the landed
//   same-TU instance 0x0052B270 in row 0x00834530), the STLport vector of stlport/fable_containers.h, engine/CThingMarker.h
//   (StatGetTypeFlags 0x8007) and engine/CThingFilter_HasScriptName.h. The alive test reads IsAlive() (CTHING_SCANINCLUSION_ISALIVE), the
//   `not cl ; test cl,1` shape the old model spelt by hand.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGMARKER_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#include "fable_string.h"
#include "engine/CThingMarker.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"

template void CThingSearchTools::GetAllThings<CThingMarker, std::vector<CThingMarker*>, CThingFilter_HasScriptName>(const CThingFilter_HasScriptName&, std::vector<CThingMarker*>&) const;
