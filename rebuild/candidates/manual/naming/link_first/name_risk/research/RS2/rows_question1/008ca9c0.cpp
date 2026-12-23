// Fable.exe (TLC, VC7.1) @ 0x008CA9C0
// Leaf: ??_GCCreatureAction_NymphTeleportIntoLimbo@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CCreatureAction_NymphTeleportIntoLimbo_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_NymphTeleportIntoLimbo@@HI@Z).
#define FABLE_RETAIL_CCREATUREACTION_NYMPHTELEPORTLIMBOBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureAction_NymphTeleportLimboBase.h"
class CCreatureActionBase;
class CCreatureAction_NymphTeleportIntoLimbo : public CCreatureAction_NymphTeleportLimboBase {
public:
    CCreatureAction_NymphTeleportIntoLimbo(CThingCreatureBase & a0, CThingCreatureBase & a1) : CCreatureAction_NymphTeleportLimboBase(a0, a1) { }          // scaffolding for the table
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void PerformAction();
private:
};

 CCreatureAction_NymphTeleportIntoLimbo* Make_008ca9c0(CThingCreatureBase & a0, CThingCreatureBase & a1) { return new CCreatureAction_NymphTeleportIntoLimbo(a0, a1); }          // scaffolding: writes the table and with it this function
