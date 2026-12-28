// 00551bc0 NUISystem::CTable::ConstructVerticalLine.
// Leaf: ?ConstructVerticalLine@CTable@NUISystem@@MAEXV?$CCountedPointer@VCComponent@NUISystem@@@@0AAVC2DVector@@KK@Z
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Layout: engine/NUISystem_CTable.h (FABLE_RETAIL_CTABLE_CONSTRUCT): Children +0xb0, column lookup +0x168.
// Callees: CManager::CreateComponent 0x0041D21B, CCountedPointer<CComponent>::DeleteData 0x00428B10 (the count block deleter, FableWin.pdb),
//   map<unsigned long, NUISystem::CUIState>::operator[] 0x0042D5B1, STLport __find<unsigned long*, unsigned long> 0x005348E0 (random access),
//   vector<CCountedPointer<NUISystem::CComponent> >::_M_insert_overflow 0x005359D0 (its body is seen here: the value address does not escape).
// Name fix: the row was ?ConstructVerticalLine@Table@RetailUI@@... on a local RetailUI model; both PDBs have the protected virtual CTable member of the Leaf line.
// Inline-budget: FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE (shared header) -- map<unsigned long, CUIState>::operator[] 0x0042D5B1 calls the tree walk 0x0042AD6C;
// with the switch the copy of it has the bytes of its home.
// Inline-budget: FABLE_RETAIL_STLP_CUISTATE_MAP_GETSIZE_OUTOFLINE (shared header) -- Fable.exe calls 0x0042D5B1 at every state lookup here; without it VC7.1 expands
// the size body (as in the twin 0x005518E0).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_COMPONENT_COUNTED_POINTER_OWNERS_PASS32
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTABLE_CONSTRUCT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28
#define FABLE_RETAIL_STLP_CUISTATE_MAP_GETSIZE_OUTOFLINE
#include "engine/NUISystem_CTable.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CUIState.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_algorithm.h"
namespace NUISystem {
void CTable::ConstructVerticalLine(CCountedPointer<CComponent> sprite, CCountedPointer<CComponent> separation, C2DVector& position, unsigned long count, unsigned long separationOffset)
{
    C2DVector at = position;
    CCountedPointer<CComponent> line(CManager::GetInstance()->CreateComponent(sprite->GetDefIndex()));
    line->GetStates()[0].Zoom.Y = (float)count;
    line->Initialise();
    line->SetPosition(at);
    line->GetStates()[0].Position = at;
    Children.push_back(line);
    at.Y += sprite->GetSize().Y;
    for (unsigned long i = 0; i < count; ++i) {
        unsigned long key = i - separationOffset;
        if (separation.Data && std::find(PHorizontalSeparations->begin(), PHorizontalSeparations->end(), key) != PHorizontalSeparations->end()) {
            CComponent* component = CManager::GetInstance()->CreateComponent(separation->GetDefIndex());
#pragma inline_depth(0)
            CCountedPointer<CComponent> child(component);
#pragma inline_depth()
            child->Initialise();
            child->SetPosition(at);
            child->GetStates()[0].Position = at;
            Children.push_back(child);
            at.Y += separation->GetSize().Y;
        }
    }
}
}
