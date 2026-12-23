// Leaf: ?Clone@CCreatureAction_PickUpJug@@UBEPAVCCreatureActionBase@@XZ
// CCreatureAction_PickUpJug::Clone() -- new CCreatureAction_PickUpJug(*this): the implicit copy constructor inlined over the out-of-line CCreatureAction_PickUpThingAtTable copy constructor, then this class's vtable (0x012963A4)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009680D0, length 47 bytes.
// Callees: operator new @ 0x00BFEA1A (0xb4 bytes, null-checked), CCreatureAction_PickUpThingAtTable::CCreatureAction_PickUpThingAtTable(const CCreatureAction_PickUpThingAtTable&) @ 0x0084C9A0.
// Shape: PickUpJug adds no data to PickUpThingAtTable (sizeof 0xb4), so its copy constructor is the base copy plus the vtable replacement.


#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CThingAICreature.h"
#include "engine/CCreatureAction_Tankard.h"
class CCreatureActionBase;
class CCreatureAction_PickUpJug : public CCreatureAction_PickUpThingAtTable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x012963A4; adds no data
    
};
CCreatureActionBase * CCreatureAction_PickUpJug::Clone() const
{
    return new CCreatureAction_PickUpJug(*this);
}
