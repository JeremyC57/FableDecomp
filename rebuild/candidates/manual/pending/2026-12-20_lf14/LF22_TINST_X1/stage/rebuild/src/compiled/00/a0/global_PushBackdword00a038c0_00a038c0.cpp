// public: void __thiscall std::vector<class CHandleBasedMemoryPool::CHeader *, class std::allocator<class CHandleBasedMemoryPool::CHeader *>>::push_back(class CHandleBasedMemoryPool::CHeader *const &)
// Leaf: ?push_back@?$vector@PAVCHeader@CHandleBasedMemoryPool@@V?$allocator@PAVCHeader@CHandleBasedMemoryPool@@@std@@@std@@QAEXABQAVCHeader@CHandleBasedMemoryPool@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A038C0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_X1; best evidence, one source): the retail caller 0x00A02DF0 (CHandleBasedMemoryPool::PartialDefragment) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?PushBack_dword_00a038c0@CRetailVector_dword@@QAEXABJ@Z.
// Model: the caller 0x00A02DF0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at c905c9bc81).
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

template void std::vector<CHandleBasedMemoryPool::CHeader *, std::allocator<CHandleBasedMemoryPool::CHeader *> >::push_back(CHandleBasedMemoryPool::CHeader *const &);
