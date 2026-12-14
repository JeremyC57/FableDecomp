// std::__find(CIntelligentPointer<const CThing>* first, CIntelligentPointer<const CThing>* last, const CIntelligentPointer<const CThing>& val, const random_access_iterator_tag&) -- linear search of an intelligent-pointer range for the entry pointing at val's object
// Retail: Fable.exe (TLC, VC7.1) @ 0x0074CEE0, 247 bytes, __fastcall (first ecx, last edx), `ret 8` (val, tag).
// Label correction: catalog "std_find<CBaseIntelligentPointer>" -> STLport 4.6's random-access __find (the body
//   std::find forwards to), over CTCStealth's 8-byte intelligent pointers (callers 0x0074A21F .. 0x0074D34E in the
//   CTCStealth TU; T = const CThing is the stealth model's choice, the body only needs CBaseIntelligentPointer).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (twice per compare).
// Shape: STLport `__find`: trip_count = (last - first) >> 2 (`sar 5` on bytes), four unrolled `if (*first == val)
//   return first; ++first;` per trip, then `switch (last - first)` with cases 3, 2, 1 falling through and the default
//   returning last; the CIntelligentPointer `==` compares this->GetPItem() (first) with other.GetPItem(); last is
//   kept in a frame slot because ebp carries the first item.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0074cee0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__find@PAV?$CIntelligentPointer@VCThingCreatureBase@@@@V1@@std@@YIPAV?$CIntelligentPointer@VCThingCreatureBase@@@@PAV1@0ABV1@ABUrandom_access_iterator_tag@0@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST

#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "stlport/targeting_algorithms.h"
class CThingCreatureBase;
typedef CIntelligentPointer<CThingCreatureBase> Handle;
template Handle* __fastcall std::__find(Handle*, Handle*, const Handle&, const std::random_access_iterator_tag&);
