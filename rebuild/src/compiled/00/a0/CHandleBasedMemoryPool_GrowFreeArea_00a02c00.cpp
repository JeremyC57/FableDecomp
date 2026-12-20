// 00a02c00 CHandleBasedMemoryPool::GrowFreeArea
// Leaf: ?GrowFreeArea@CHandleBasedMemoryPool@@AAE_NAAPAVCHeader@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A02C00, 285 bytes; Ego_r.pdb 0x00B6DB90 ?GrowFreeArea@CHandleBasedMemoryPool@@AAE_NAAPAVCHeader@1@@Z
// (private). Callees: CombineAreas 0x00A01E40, FindFreeArea, MoveArea, CombineAdjacentAreas 0x00A02470, the CanMoveResource virtual.
// Tries to grow `area` into its next contiguous neighbour (merge a free one; move a movable resource out of the way), then into the
// previous one; members are Ego_r's CHeader (engine/CHandleBasedMemoryPool.h, FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG).
// Row 0x00A02DF0 (PartialDefragment) defines the same text above its body (retail's same-TU order), now inline; this row emits retail's
// out-of-line copy through the scaffolding helper (rule-3 home change form (a), private member: explicit-instantiation address-of form).
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#include "engine/CHandleBasedMemoryPool.h"

inline bool CHandleBasedMemoryPool::GrowFreeArea(CHeader*& area)
{
    CHeader* next = area->NextContiguous;
    if (next) {
        CHeader* combined = next;
        if (next->RefAvailable) {
            CombineAreas(area, next);
            return true;
        }
        if (!next->Locked && CanMoveResource(next->Resource, next->Handle)) {
            area->Locked = 1;
            CHeader* freeArea = FindFreeArea(next->Size);
            area->Locked = 0;
            if (freeArea && freeArea != next && freeArea != area) {
                MoveArea(next, freeArea);
                CombineAdjacentAreas(combined);
                area = combined;
                return true;
            }
        }
    }
    next = area->PrevContiguous;
    if (next) {
        CHeader* combined = next;
        if (next->RefAvailable) {
            CombineAreas(next, area);
            area = next;
            return true;
        }
        if (!next->Locked && CanMoveResource(next->Resource, next->Handle)) {
            area->Locked = 1;
            CHeader* freeArea = FindFreeArea(next->Size);
            area->Locked = 0;
            if (freeArea && freeArea != next && freeArea != area) {
                MoveArea(next, freeArea);
                CombineAdjacentAreas(combined);
                area = combined;
                return true;
            }
        }
    }
    return false;
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline private member as this row's COMDAT; EXTRA_RULES 2026-11-20 form)
typedef bool (CHandleBasedMemoryPool::*GrowFreeAreaPtr)(CHandleBasedMemoryPool::CHeader*&);
template<GrowFreeAreaPtr F> struct CAddressOfGrowFreeArea { static GrowFreeAreaPtr Get() { return F; } };
template struct CAddressOfGrowFreeArea<&CHandleBasedMemoryPool::GrowFreeArea>;
}
