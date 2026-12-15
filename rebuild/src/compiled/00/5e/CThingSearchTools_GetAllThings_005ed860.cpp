// CThingSearchTools::GetAllThings(const TFilter& filter_func, TContainer& things) const [TThing = CThing, TContainer = std::vector<CThing*>, TFilter = CThingFilter_HasScriptName] -- append every scan-visible thing with the filter's script name to the result vector
// Leaf: ??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_HasScriptName@@@CThingSearchTools@@QBEXABVCThingFilter_HasScriptName@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005ED860, 140 bytes (`ret 8`).
// Identity: Ego_r.pdb / FableWin.pdb ??$GetAllThings@VCThing@@V?$vector@PAVCThing@@...@VCThingFilter_HasScriptName@@@CThingSearchTools@@QBEX...@Z,
//   the public const member template of CThingSearchTools (was the made-up CThingSearchToolsMethods::GetAllThings<CThing, CResultVector<..>, ..>).
// Callees: CThingSearchTools::PeekClassList 0x0049C770, CThingFilter_HasScriptName::operator() 0x006A7E30, STLport
//   vector<CThing*>::_M_insert_overflow 0x00436AC0.
// Model (PLAN3 G03): the shared engine/CThingSearchTools.h body (FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY with the Ego_d record's
//   statement shape, _ALLTHINGSBODY_EGOD: flags = T::StatGetTypeFlags() first, the scan and type-flag tests on temp_thing, the filter on
//   tthing, the pushed copy in its own local), CThing's scan test through IsAlive (FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE: the
//   `not cl ; test cl,1` of retail) and CThing::StatGetTypeFlags (0: the type test folds late to retail's `xor dl,dl ; jne`). The
//   instance is emitted by the explicit instantiation below; 0x005EBFA0 and 0x008A8570, the landed callers that also emit it, use the
//   same opt-ins, so the three copies are one COMDAT.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"

template void CThingSearchTools::GetAllThings<CThing, std::vector<CThing*>, CThingFilter_HasScriptName>(const CThingFilter_HasScriptName&, std::vector<CThing*>&) const;
