// public: void __thiscall CThingSearchTools::GetAllThings<CThing, std::list<CThing const *, std::allocator<CThing const *>>, CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook>>(CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook> const &, std::list<CThing const *, std::allocator<CThing const *>>
// Leaf: ??$GetAllThings@VCThing@@V?$list@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@V?$CThingFilter_HasTCOfLeafType@VCTCActionUseScriptedHook@@@@@CThingSearchTools@@QBEXABV?$CThingFilter_HasTCOfLeafType@VCTCActionUseScriptedHook@@@@AAV?$list@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00618E60, 133 bytes (+ int3 padding to 144) (`ret 8`).
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_TYPEMASK
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTCOfLeafType.h"
class CTCActionUseScriptedHook;

template void CThingSearchTools::GetAllThings<CThing, std::list<const CThing*>, CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook> >(const CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook>&, std::list<const CThing*>&) const;
