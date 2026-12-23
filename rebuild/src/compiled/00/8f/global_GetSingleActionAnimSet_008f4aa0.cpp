// GetPActionAnimSet(CThingCreatureBase& creature, long action) -- the creature's animation set for `action` when the action's set list holds exactly one entry, else null
// Leaf: ?GetPActionAnimSet@?A0x577dc751@@YIPAVCAnimSet@@AAVCThingCreatureBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F4AA0, length 88 bytes (96 with padding).
// Callees: GetActionAnimSetList(vector<CAnimSet*>*, CThingCreatureBase*, long) @ 0x008F4990 (`__fastcall`: the list in ecx, the creature in edx, the action
// on the stack), free @ 0x00BFEA14 (the list's buffer). Shape: a `__fastcall` free function (creature in ecx, action in edx); the three-word vector local is
// zeroed from esi, `(last - first) & ~3 == 4` is `size() == 1`, the element is read before the buffer is freed, and the vector destructor is inlined once per
// return path (the single-element path has no null test on the buffer it has just read through). The chunk label (CEngineInternalPrimitiveRepeatedStaticMesh::
// GetBoundingBoxTransform) is propagated and wrong; the body is byte-identical to 0x00693250.
extern "C" void __cdecl free(void* block);         // 0x00BFEA14

class CAnimSet;
class CThingCreatureBase;

#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"

namespace { void __fastcall GetActionAnimSetList(std::vector<CAnimSet*>& list, CThingCreatureBase& creature, long action); }   // 0x008F4990 (file-local in Ego_r.pdb)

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
CAnimSet* (__fastcall* g_keep_008f4aa0)(CThingCreatureBase&, long) = &GetPActionAnimSet;   // keeps the file-local body emitted, as the landed 0x0080C190 does
