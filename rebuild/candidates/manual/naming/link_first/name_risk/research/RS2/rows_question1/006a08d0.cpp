// Fable.exe (TLC, VC7.1) @ 0x006A08D0
// Leaf: ??_GCCreatureAction_UnsheatheItemFromInventoryWithHasteAction@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CCreatureAction_UnsheatheItemFromInventoryWithHasteAction_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_UnsheatheItemFromInventoryWithHasteAction@@HI@Z).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureAction_UnsheatheItemFromInventory.h"
class CCreatureActionBase;
class CCreatureAction_UnsheatheItemFromInventoryWithHasteAction : public CCreatureAction_UnsheatheItemFromInventory {
public:
    CCreatureAction_UnsheatheItemFromInventoryWithHasteAction(CThingCreatureBase & a0, const CCharString & a1, CThing & a2, long a3, long a4, CCreatureActionBase * a5) : CCreatureAction_UnsheatheItemFromInventory(a0, a1, a2, a3, a4, a5) { }          // scaffolding for the table
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
private:
    virtual CCreatureActionBase *Clone() const;
public:
    virtual void PerformAction();
    virtual void FinishAction();
private:
};

 CCreatureAction_UnsheatheItemFromInventoryWithHasteAction* Make_006a08d0(CThingCreatureBase & a0, const CCharString & a1, CThing & a2, long a3, long a4, CCreatureActionBase * a5) { return new CCreatureAction_UnsheatheItemFromInventoryWithHasteAction(a0, a1, a2, a3, a4, a5); }          // scaffolding: writes the table and with it this function
