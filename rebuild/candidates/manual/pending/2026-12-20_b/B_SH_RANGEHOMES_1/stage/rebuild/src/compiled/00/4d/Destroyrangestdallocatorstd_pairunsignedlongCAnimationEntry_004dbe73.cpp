// std::__destroy_aux<pair<CIntelligentPointer<CThing>, long>*>(first, last, const __false_type&) -- STLport 4.6 range destructor: destroy the pointer of each 12-byte element
// Leaf: ??$__destroy_aux@PAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@std@@YIXPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@0@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DBE73, `__fastcall`, `ret 4`; size TU
// Identity: called by 0x007890C7, the _M_clear of vector<pair<CIntelligentPointer<CThing>, long> >, which only that vector's _M_insert_overflow 0x007893AE calls.
// Callees: ~CBaseIntelligentPointer 0x00A01C10 on the first member of each element.
// Form: explicit instantiation of the shared stlport/fable_containers.h template, as the landed 0x004DBE58.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
typedef std::pair<CIntelligentPointer<CThing>, long> CThingAndLong;

template void __fastcall std::__destroy_aux<CThingAndLong*>(CThingAndLong*, CThingAndLong*, const std::__false_type&);
