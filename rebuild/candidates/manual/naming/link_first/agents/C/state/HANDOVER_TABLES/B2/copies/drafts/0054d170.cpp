// NUISystem::CFrontEndList::AddScrollingChildAndSetOffsets(CCountedPointer<CComponent>& child) -- give the new scrolling child
//   the list's next position in all six UI states and the next alpha (clamped to 0..1, as a byte) in their colours, step the
//   next alpha / position by the list offsets, then add it as a child and append it to the scrolling children.
// Leaf: ?AddScrollingChildAndSetOffsets@CFrontEndList@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z
// Flags: none
//
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054D170, 1259 bytes, `ret 4`.
// Identity: CFrontEndList's primary vtable 0x01249224 slot 152 (0x01249484; engine/NUISystem_CFrontEndList.h); Ego_r.pdb
//   0x005C7010 / FableWin.pdb name sets ?AddScrollingChildAndSetOffsets@CFrontEndList@NUISystem@@UAEXAAV?$CCountedPointer@...
// Callees: the child's GetStates (CComponent slot 82); map<unsigned long, CUIState>::operator[] 0x0042D5B1 (out of line);
//   __ftol2 0x00BFEA70; CComponent::AddChild 0x00533B50; vector<CComponent*>::_M_insert_overflow 0x00485DBC.
// Layout: engine/NUISystem_CList.h retail branch: ScrollingChildren +0x164, PositionOffset +0x188, AlphaOffset +0x198,
//   NextScrollingChildAlpha +0x1A0, NextScrollingChildPosition +0x1A4; CUIState Position +0x08, Colour +0x18.
// Inline-budget: FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE (shared header) -- map<unsigned long, CUIState>::operator[] 0x0042D5B1 calls the tree walk 0x0042AD6C;
// with the switch the copy of it has the bytes of its home.
// Inline-budget: FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE (shared header) -- the size body of vector<CComponent*>::_M_insert_overflow 0x00485DBC calls __copy_trivial.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28
#define FABLE_RETAIL_STLP_COMPONENT_FILL_N_VISIBLE_PASS26
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_STLP_COMPONENT_OVERFLOW_ALLOCATE_INLINE_PASS26
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/NUISystem_CFrontEndList.h"
#include "engine/NUISystem_CUIState.h"
namespace NUISystem {
void CFrontEndList::AddScrollingChildAndSetOffsets(CCountedPointer<CComponent>& child)
{
    child->GetStates()[0].Position = NextScrollingChildPosition;
    child->GetStates()[1].Position = NextScrollingChildPosition;
    child->GetStates()[2].Position = NextScrollingChildPosition;
    child->GetStates()[3].Position = NextScrollingChildPosition;
    child->GetStates()[4].Position = NextScrollingChildPosition;
    child->GetStates()[5].Position = NextScrollingChildPosition;
    if (NextScrollingChildAlpha < 0.0f) {
        child->GetStates()[0].Colour.A = 0;
        child->GetStates()[1].Colour.A = 0;
        child->GetStates()[2].Colour.A = 0;
        child->GetStates()[3].Colour.A = 0;
        child->GetStates()[4].Colour.A = 0;
        child->GetStates()[5].Colour.A = 0;
    } else if (NextScrollingChildAlpha > 1.0f) {
        child->GetStates()[0].Colour.A = 0xff;
        child->GetStates()[1].Colour.A = 0xff;
        child->GetStates()[2].Colour.A = 0xff;
        child->GetStates()[3].Colour.A = 0xff;
        child->GetStates()[4].Colour.A = 0xff;
        child->GetStates()[5].Colour.A = 0xff;
    } else {
        child->GetStates()[0].Colour.A = (unsigned char)(NextScrollingChildAlpha * 255.0f);
        child->GetStates()[1].Colour.A = (unsigned char)(NextScrollingChildAlpha * 255.0f);
        child->GetStates()[2].Colour.A = (unsigned char)(NextScrollingChildAlpha * 255.0f);
        child->GetStates()[3].Colour.A = (unsigned char)(NextScrollingChildAlpha * 255.0f);
        child->GetStates()[4].Colour.A = (unsigned char)(NextScrollingChildAlpha * 255.0f);
        child->GetStates()[5].Colour.A = (unsigned char)(NextScrollingChildAlpha * 255.0f);
    }
    NextScrollingChildAlpha -= AlphaOffset;
    NextScrollingChildPosition.X += PositionOffset.X;
    NextScrollingChildPosition.Y += PositionOffset.Y;
    CComponent::AddChild(child);
    ScrollingChildren.push_back(child.Get());
}
}
