// Fable.exe (TLC, VC7.1) @ 0x00918F30
// Leaf: ??_GCAIStateGroup_GazeOutside@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CAIStateGroup_GazeOutside_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_GazeOutside@@HI@Z).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_RTTI_DECLS
#include "engine/CAIStateGroup_Gaze.h"
class CThingAICreature; class CThingBuilding; class CWorld;
class CAIStateGroup_GazeOutside : public CAIStateGroup_Gaze {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual CThingBuilding *GetOwner();
    virtual bool IsRunnable();
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual void OnReplace();
    virtual bool AllowPriorityOverlap();
private:
};

 CAIStateGroup_GazeOutside* Make_00918f30() { return new CAIStateGroup_GazeOutside; }          // scaffolding: writes the table and with it this function
