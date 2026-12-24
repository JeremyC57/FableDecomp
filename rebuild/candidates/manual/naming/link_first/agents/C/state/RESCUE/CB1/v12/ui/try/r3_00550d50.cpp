// NUISystem::CTable::~CTable() -- table component destructor: release the sprite map (STLport map<ETableSprites, CCountedPointer<CComponent> >), then the changing-state component base
// Leaf: ??1CTable@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00550D50, 100 bytes, `jmp` to the base destructor.
// Identity (proven): the sole caller is the scalar deleting destructor 0x005540D0, slot 0 of vtable 0x0124A224 (RTTI
//   NUISystem::CTable); the body stores CTable's three vtables (0x0124A224 / 0x0124A1FC / 0x0124A1F4 at +0 / +4 / +0x18:
//   CUIInterface, CObserver, CActionParam, RTTI bases) and chains to ~CChangingStateComponent 0x0052CCF0 (its direct base,
//   RTTI). Ego_r.pdb ??1CTable@NUISystem@@UAE@XZ (0x005CB2B0), FableWin.pdb the same (0x0228E530). The catalog label
//   CPatchTesselationEdgeStrip::~CPatchTesselationEdgeStrip is a propagation.
// Callees: std::_Rb_tree<...>::_M_erase 0x00553690 (landed under its STLport spelling), free 0x00BFEA14,
//   NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0.
// Shape: the user-declared empty destructor (a compiler-generated one would drop the vtable stores); Sprites' implicit
//   ~map runs STLport ~_Rb_tree (clear(): _M_erase(root), leftmost = header, root = 0, rightmost = header, count = 0)
//   then ~_Rb_tree_base (allocator<_Node>::deallocate of the header node: `if (p) free(p)`).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTABLE_OVERRIDES
#include "engine/NUISystem_CTable.h"
// Scaffolding: the shared texts of ~CCountedPointer and ReleaseData, specialized only to give their copies in this object the size shape they have in Fable.exe
// (0x00429C53, 0x004291DE). The state at the end of a file holds for all template members alike, and the others here are in the speed state.
#pragma optimize("s", on)
template <> inline void CCountedPointer<NUISystem::CComponent>::ReleaseData()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
template <> inline CCountedPointer<NUISystem::CComponent>::~CCountedPointer()
{
    ReleaseData();
}
#pragma optimize("", on)
namespace NUISystem {
CTable::~CTable()
{
}
}
