// Leaf: ?Clone@CCreatureAction_BriarRoseConcentrateOutof@@UBEPAVCCreatureActionBase@@XZ
// CCreatureAction_BriarRoseConcentrateOutof::Clone() -- new CCreatureAction_BriarRoseConcentrateOutof(*this) with two levels of implicit copy constructor inlined
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C3D60, length 77 bytes.
// Callees: operator new @ 0x00BFEA1A (0x11c bytes, null-checked), CCombatActionBase::CCombatActionBase(const CCombatActionBase&)
// @ 0x0062F3B0
// Shape: the base CCreatureAction_CastWillDrainLifeSpell's implicit copy constructor is inlined (base copy out of line,
// its vtable 0x012645EC, the two dwords at +0x114/+0x118 copied one register each), then this class's vtable
// 0x01280BB4 replaces it (rtti-vtables.tsv names both). sizeof = 0x11c: the class adds no data. Vtable slot 11.


#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastWillDrainLifeSpell.h"
class CCreatureActionBase;
class CCreatureAction_BriarRoseConcentrateOutof : public CCreatureAction_CastWillDrainLifeSpell {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
 public:   // vtable 0x01280BB4; adds no data
    
};
CCreatureActionBase * CCreatureAction_BriarRoseConcentrateOutof::Clone() const
{
    return new CCreatureAction_BriarRoseConcentrateOutof(*this);
}
