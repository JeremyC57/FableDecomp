// std::remove_copy(CIntelligentPointer<CThingCreatureBase>* first, CIntelligentPointer<CThingCreatureBase>* last, CIntelligentPointer<CThingCreatureBase>* result, const CIntelligentPointer<CThingCreatureBase>& val) -- copy every intelligent thing pointer that does not point at val's thing to result; returns the new end
// Retail: Fable.exe @ 0x0074CE40, 81 bytes (/O2), byte twin of the landed-model 0x00737AD0. Callees:
// CBaseIntelligentPointer::GetPItem 0x00A01B50, SetPItem 0x00A01B90. Caller: CTCCreatureGenerator's
// RemoveTriggerer (0x0074A1E0): `CreatureTriggerers.erase(remove(begin, end, CIntelligentPointer<
// CThingCreatureBase>(thing)), end)` -- the temporary carries vtable 0x0123E7D8, find @ 0x0074CEE0, then this
// remove_copy from the element after the hit; Ego_r.pdb CreatureTriggerers is
// vector<CIntelligentPointer<CThingCreatureBase> >.
// Shape: STLport `for (; first != last; ++first) if (!(*first == val)) { *result = *first; ++result; }
// return result;` over 8-byte CIntelligentPointer elements (vptr +0, item +4): operator== compares the two
// GetPItem() results (the element's first), operator= is `SetPItem(other.GetPItem())`. /Gr: first=ecx,
// last=edx, result and the value reference on the stack (`ret 8`).
// Label correction: the propagated `_Remove_if<pair<CIntelligentPointer<CThing>,long>*, CIsFirstElementEqualTo>`
// is the 12-byte remove_copy_if twin (0x0080DF90); this body has an 8-byte stride and a value reference.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0074ce40 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$remove_copy@PAV?$CIntelligentPointer@VCThingCreatureBase@@@@PAV1@V1@@std@@YIPAV?$CIntelligentPointer@VCThingCreatureBase@@@@PAV1@00ABV1@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST

#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/targeting_algorithms.h"
class CThingCreatureBase;
typedef CIntelligentPointer<CThingCreatureBase> Handle;
template Handle* __fastcall std::remove_copy(Handle*, Handle*, Handle*, const Handle&);
