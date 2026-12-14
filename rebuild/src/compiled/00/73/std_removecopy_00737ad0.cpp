// std::remove_copy(CIntelligentPointer<const CThing>* first, CIntelligentPointer<const CThing>* last, CIntelligentPointer<const CThing>* result, const CIntelligentPointer<const CThing>& val) -- copy every intelligent thing pointer that does not point at val's thing to result; returns the new end
// Retail: Fable.exe @ 0x00737AD0, 81 bytes (/O2). Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50,
// SetPItem 0x00A01B90. Callers: STLport `remove` inlined into CTCSolidToThing::FrameUpdate 0x00770E80 and
// NThingShot::CTCShotDefinitionBase::Update 0x007C21A0 (both landed: `erase(remove(v.begin(), v.end(),
// CIntelligentPointer<const CThing>(0)), v.end())` -- find @ 0x007379D0, then this remove_copy from the
// element after the hit), and 0x007341E3.
// Shape: STLport `for (; first != last; ++first) if (!(*first == val)) { *result = *first; ++result; }
// return result;` over 8-byte CIntelligentPointer elements (vptr +0, item +4): operator== compares the two
// GetPItem() results (the element's first), operator= is `SetPItem(other.GetPItem())`. /Gr: first=ecx,
// last=edx, result and the value reference on the stack (`ret 8`).
// Label correction: the propagated `_Remove_if<pair<CIntelligentPointer<CThing>,long>*, CIsFirstElementEqualTo>`
// is the 12-byte remove_copy_if twin (0x0080DF90); this body has an 8-byte stride and a value reference.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00737ad0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3 /Gr
// Leaf: ??$remove_copy@PAV?$CIntelligentPointer@$$CBVCThing@@@@PAV1@V1@@std@@YIPAV?$CIntelligentPointer@$$CBVCThing@@@@PAV1@00ABV1@@Z
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/targeting_algorithms.h"
class CThing;
typedef CIntelligentPointer<const CThing> ThingPointer;
namespace std {
template ThingPointer* FABLE_FASTCALL remove_copy(ThingPointer*, ThingPointer*, ThingPointer*, const ThingPointer&);
}
