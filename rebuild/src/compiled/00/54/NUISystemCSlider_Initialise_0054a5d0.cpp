// NUISystem::CSlider::Initialise() -- CSprite::Initialise(), then hand the right and the left arrow to the slider's parent: add each as a child, make the parent its parent, and initialise it
// Leaf: ?Initialise@CSlider@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054A5D0, 274 bytes. Slot 43 of CSlider's first class table 0x01248D04.
// Callees: CSprite::Initialise 0x0041A8D0 (called qualified), CCountedPointer<CComponent>::CCountedPointer(CComponent*) 0x00429C15, operator delete 0x00BFE9BC;
//   the component's virtual functions Initialise (slot 43), SetParent (51), GetParent (52) and AddChild (59).
// PLeftArrow +0x1D8, PRightArrow +0x1DC (Ego_r.pdb minus the retail shift, as in the constructor 0x0054C050).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA           // the destructor 0x00429C53 is `{ ReleaseData(); }`, expanded here
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR   // Fable.exe calls the constructor 0x00429C15 from both blocks
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/NUISystem_CSlider.h"
namespace NUISystem {
void CSlider::Initialise()
{
    CSprite::Initialise();
    if (PRightArrow) {
        CCountedPointer<CComponent> child(PRightArrow);
        GetParent()->AddChild(child);
        PRightArrow->SetParent(GetParent());
        PRightArrow->Initialise();
    }
    if (PLeftArrow) {
        CCountedPointer<CComponent> child(PLeftArrow);
        GetParent()->AddChild(child);
        PLeftArrow->SetParent(GetParent());
        PLeftArrow->Initialise();
    }
}
}
// VC7.1 gives template members the state at the end of the file: the pointer's constructor, destructor and ReleaseData 0x004291DE are size-shaped in Fable.exe.
#pragma optimize("s", on)
