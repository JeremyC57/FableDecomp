// Fable.exe (TLC, VC7.1) @ 0x00902ED3
// Leaf: ??_GCAIStateGroup_SummonerLightningAttack@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CAIStateGroup_SummonerLightningAttack_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
class CThingAICreature; class CWorld; enum EAIStateGroupType;
#pragma optimize("s", on)
class CAIStateGroup_SummonerLightningAttack : public CAIStateGroupBase {
public:
    virtual ~CAIStateGroup_SummonerLightningAttack();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual bool IsRunnable();
    virtual void Update();
    virtual void Cleanup();
    virtual EAIStateGroupType GetStateGroupType() const;
private:
};

 CAIStateGroup_SummonerLightningAttack* Make_00902ed3() { return new CAIStateGroup_SummonerLightningAttack; }          // scaffolding: writes the table and with it this function
