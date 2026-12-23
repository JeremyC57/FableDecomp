// Leaf: ?Clone@CCreatureAction_UnsheatheItemFromInventoryWithHasteAction@@EBEPAVCCreatureActionBase@@XZ
// CCreatureAction_UnsheatheItemFromInventoryWithHasteAction::Clone() -- new CCreatureAction_UnsheatheItemFromInventoryWithHasteAction(*this): the implicit copy constructor inlined over the out-of-line CCreatureAction_UnsheatheItemFromInventory copy, this class's vtable (0x0125CDDC), the haste action pointer at +0xb8 copied
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A0EF0, length 59 bytes.
// Callees: operator new @ 0x00BFEA1A (0xbc bytes, null-checked), CCreatureAction_UnsheatheItemFromInventory::CCreatureAction_UnsheatheItemFromInventory(const CCreatureAction_UnsheatheItemFromInventory&) @ 0x006A0E80.
// Shape: the landed Clone family (0x008C3D60) with one pointer member; sizeof = 0xbc (the base is 0xb8, as its own Clone @ 0x006A0E50 allocates).
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureAction_UnsheatheItemFromInventory.h"
class CCreatureActionBase;
class CCreatureActionBase;


class CCreatureAction_UnsheatheItemFromInventoryWithHasteAction : public CCreatureAction_UnsheatheItemFromInventory {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
private:
    virtual CCreatureActionBase *Clone() const;
public:
    virtual void PerformAction();
    virtual void FinishAction();
 public:   // vtable 0x0125CDDC; sizeof 0xbc
    CCreatureActionBase* m_pHasteAction;    // +0xb8
    
};
CCreatureActionBase * CCreatureAction_UnsheatheItemFromInventoryWithHasteAction::Clone() const
{
    return new CCreatureAction_UnsheatheItemFromInventoryWithHasteAction(*this);
}
