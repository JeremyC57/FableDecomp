// CCreatureAction_UnsheatheWeapons::CCreatureAction_UnsheatheWeapons() -- base CCombatActionBase(150), own vtable (0x0127B1B4), the mode at +0x114 set to 2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B8560, length 48 bytes.
// Callees: CCombatActionBase::CCombatActionBase(long) @ 0x00857E40.
// Shape: the default-constructor shell of the landed 11-body family (0x008C9D20) plus one long member stored after the vtable.

#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_PRIORITYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_PRIORITYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
class CSoundPair;
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CCreatureAction_UnsheatheWeapons : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x0127B1B4
    long m_unsheatheMode;                   // +0x114 (the long the (owner, long) constructor @ 0x008B85D0 stores)
    CCreatureAction_UnsheatheWeapons();
};

CCreatureAction_UnsheatheWeapons::CCreatureAction_UnsheatheWeapons()
    : CCombatActionBase(150)
    , m_unsheatheMode(2)
{
}