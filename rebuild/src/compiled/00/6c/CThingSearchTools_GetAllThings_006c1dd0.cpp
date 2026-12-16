// CThingSearchTools::GetAllThings(const TFilter& filter_func, TContainer& things) const [TThing = CThing, TContainer = std::vector<CThing*>, TFilter = CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>] -- append every scan-visible thing passing both filters
// Leaf: ??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C1DD0, 158 bytes (+ int3 padding to 160) (`ret 8`).
// Identity: Ego_r.pdb (0x006F9EE0) / FableWin.pdb (tc_buyable_house.obj) ??$GetAllThings@VCThing@@V?$vector@PAVCThing@@...@V?$CFilter_Bind2@
//   VCThingFilter_HasTC@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEX...@Z, the public const member template of CThingSearchTools; the
//   landed caller 0x006C0B20 (CTCBuyableHouse::FindPosToCreateNewVillager) already binds it here (reloc_bindings). Was the made-up
//   CThingSearchToolsMethods::GetAllThings<CThing, CResultVector<CThing*>, ..> with a same-TU CResultVector::_M_insert_overflow stand-in,
//   whose spelling G03 (39e7a1b14f) removed from 0x00436AC0 (PLAN3 N4_FIX1, pre-3d orphan sweep).
// Callees: CThingSearchTools::PeekClassList 0x0049C770, CThingFilter_HasTC::operator() 0x006A80A0, CThingFilter_InMap::operator() 0x006A7930,
//   STLport vector<CThing*>::_M_insert_overflow 0x00436AC0.
// Model (G03's route, as 0x005ED860): the shared engine/CThingSearchTools.h body (FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY + _EGOD),
//   CThing's scan test through IsAlive (FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE), CThing::StatGetTypeFlags (FABLE_RETAIL_CTHING_STATTYPEFLAGS)
//   and the out-of-line HasTC filter operator (FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE): the opt-ins with which 0x006C0B20's pick-any copy
//   of this instance equals retail 0x006C1DD0. The instance is emitted by the explicit instantiation below.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_InMap.h"
#include "engine/CFilter_Bind2.h"

template void CThingSearchTools::GetAllThings<CThing, std::vector<CThing*>, CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> >(const CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>&, std::vector<CThing*>&) const;
