// GetPActionAnimSet(CThingCreatureBase& creature, long action) -- the creature's animation set for `action` when the action's set list holds exactly one entry, else null
// Leaf: ?GetPActionAnimSet@?A0xc5a046db@@YIPAVCAnimSet@@AAVCThingCreatureBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00693250, length 88 bytes (96 with padding).
// Callees: GetActionAnimSetList(vector<CAnimSet*>*, CThingCreatureBase*, long) @ 0x00693140 (`__fastcall`: the list in ecx, the creature in edx, the action
// on the stack), free @ 0x00BFEA14 (the list's buffer). Shape: a `__fastcall` free function (creature in ecx, action in edx); the three-word vector local is
// zeroed from esi, `(last - first) & ~3 == 4` is `size() == 1`, the element is read before the buffer is freed, and the vector destructor is inlined once per
// return path (the single-element path has no null test on the buffer it has just read through). The chunk label (CEngineInternalPrimitiveRepeatedStaticMesh::
// GetBoundingBoxTransform) is propagated and wrong; the body is byte-identical to 0x008F4AA0.
extern "C" void __cdecl free(void* block);         // 0x00BFEA14

class CAnimSet;
class CThingCreatureBase;

#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"

namespace { void __fastcall GetActionAnimSetList(std::vector<CAnimSet*>& list, CThingCreatureBase& creature, long action); }   // 0x00693140 (file-local in Ego_r.pdb)

// Name (NF70, q10818): Ego_r.pdb anonymous-namespace ?GetPActionAnimSet@?A0x..@@YIPAVCAnimSet@@AAVCThingCreatureBase@@J@Z (file-local:
//   the namespace hash is per TU), the spelling the landed caller 0x00694430 declares; was GetSingleActionAnimSet(CThingCreatureBase*, long).
namespace {
CAnimSet* __fastcall GetPActionAnimSet(CThingCreatureBase& creature, long action)
{
    std::vector<CAnimSet*> list;
    GetActionAnimSetList(list, creature, action);
    if (list.size() == 1)
        return list[0];
    return 0;
}
}
