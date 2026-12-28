// NUISystem::CSpellContainerList::AddChildAndSetOffsets(CCountedPointer<CComponent>& child) -- put the new spell container at the next position (its state 0) with the next alpha (clamped to 0..255), then step the next position / alpha by the offsets in use, bouncing both offsets when the alpha would reach 1, and add the child
// Leaf: ?AddChildAndSetOffsets@CSpellContainerList@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z
// Identity: CSpellContainerList vtable 0x012475C4 slot 147 (0x01247810), between HideSpellSelectionChild (146, 0x00544190) and
//   InitialiseOffsets (148, 0x00544210), the order engine/NUISystem_CSpellContainerList.h already declares; Ego_r.pdb (0x005BED80) +
//   FableWin.pdb (0x0226B740) name it. The twin CSpellContainer::AddChildAndSetOffsets 0x00545DF0 is landed.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005453D0, 456 bytes (464 with padding), thiscall, `ret 4`.
// Callees: the child's slot 82 GetStates (+0x148), map<unsigned long, CUIState>::operator[] 0x0042D5B1 (out of line), _ftol2 0x00BFEA70,
//   own slot 59 AddChild (+0xec). Floats 0.0f 0x0122DEDC, 1.0f 0x0122DED8, 255.0f 0x01230014.
// Layout (retail = Ego_r.pdb - 0x34: the STLport vector before them is 12 bytes, 16 in the PDB): NextSpellContainerAlpha +0x18c, NextSpellContainerPosition +0x190, PositionOffsetToUse +0x198,
//   AlphaOffsetToUse +0x1a0.
// Levers: (1) the map is STLport's with operator[]'s body visible (FABLE_RETAIL_STLP_MAP without _INDEX_DECL_ONLY): VC7.1 then stores
//   each 0 key after its argument push, as retail (with only a declaration it stores the key first; the AddTextLine 0x00546320 note);
//   (2) the stepped alpha is clamped (`if (alpha >= 1.0f) alpha = 1.0f;`) and then tested `!(alpha >= 1.0f)`: retail's two
//   `fcom 1.0 / test ah,1 / je` tests are that clamp and that test, merged.
// Inline-budget: FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE (shared header) -- map<unsigned long, CUIState>::operator[] 0x0042D5B1 calls the tree walk 0x0042AD6C;
// with the switch the copy of it has the bytes of its home.
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CSPELLCONTAINERLIST_VIRTUALS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_OFFSETS
#include "engine/NUISystem_CSpellContainerList.h"
#include "engine/NUISystem_CUIState.h"
namespace NUISystem {
void CSpellContainerList::AddChildAndSetOffsets(CCountedPointer<CComponent>& child)
{
    child->GetStates()[0].Position = NextSpellContainerPosition;
    if (NextSpellContainerAlpha < 0.0f)
        child->GetStates()[0].Colour.A = 0;
    else if (NextSpellContainerAlpha > 1.0f)
        child->GetStates()[0].Colour.A = 0xff;
    else
        child->GetStates()[0].Colour.A = (unsigned char)(NextSpellContainerAlpha * 255.0f);
    NextSpellContainerPosition.Y += PositionOffsetToUse.Y;
    float alpha = NextSpellContainerAlpha + AlphaOffsetToUse;
    if (alpha >= 1.0f) alpha = 1.0f;
    if (!(alpha >= 1.0f)) {
        NextSpellContainerAlpha = alpha;
        NextSpellContainerPosition.X += PositionOffsetToUse.X;
    } else {
        AlphaOffsetToUse = -AlphaOffsetToUse;
        PositionOffsetToUse.X = -PositionOffsetToUse.X;
        if (NextSpellContainerAlpha < 1.0f) {
            NextSpellContainerPosition.X = 0.0f;
            NextSpellContainerAlpha = 1.0f;
        } else {
            NextSpellContainerPosition.X += PositionOffsetToUse.X;
            NextSpellContainerAlpha += AlphaOffsetToUse;
        }
    }
    AddChild(child);
}
}
