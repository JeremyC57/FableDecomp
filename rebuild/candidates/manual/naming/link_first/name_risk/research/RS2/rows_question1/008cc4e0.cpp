// Fable.exe (TLC, VC7.1) @ 0x008CC4E0
// Leaf: ??_GCCreatureAction_SummonerSheatheWeapon@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CCreatureAction_SummonerSheatheWeapon_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SummonerSheatheWeapon@@HI@Z).
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CAISTATEGROUP_GOSSIP
#include "engine/CThing.h"
#include "engine/CCreatureAction_SheatheWeapons.h"
class CCreatureActionBase;
class CCreatureAction_SummonerSheatheWeapon : public CCreatureAction_SheatheWeapons {
public:
    CCreatureAction_SummonerSheatheWeapon(CThingCreatureBase & a0) : CCreatureAction_SheatheWeapons(a0) { }          // scaffolding for the table
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void PerformAction();
private:
};

 CCreatureAction_SummonerSheatheWeapon* Make_008cc4e0(CThingCreatureBase & a0) { return new CCreatureAction_SummonerSheatheWeapon(a0); }          // scaffolding: writes the table and with it this function
