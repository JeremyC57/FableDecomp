// Fable.exe (TLC, VC7.1) @ 0x00902F2D
// Leaf: ??_GCAIStateGroup_SummonerCharge@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CAIStateGroup_SummonerCharge_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
class CThingAICreature; class CWorld; enum EAIStateGroupType;
#pragma optimize("s", on)
class CAIStateGroup_SummonerCharge : public CAIStateGroupBase {
public:
    virtual ~CAIStateGroup_SummonerCharge();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsRunnable();
    virtual void Update();
    virtual void Cleanup();
    virtual EAIStateGroupType GetStateGroupType() const;
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
private:
};

 CAIStateGroup_SummonerCharge* Make_00902f2d() { return new CAIStateGroup_SummonerCharge; }          // scaffolding: writes the table and with it this function
