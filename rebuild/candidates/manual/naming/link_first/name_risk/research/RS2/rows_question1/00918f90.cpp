// Fable.exe (TLC, VC7.1) @ 0x00918F90
// Leaf: ??_GCAIStateGroup_GazeAtWork@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CAIStateGroup_GazeAtWork_scalar_deleting_destructor@@YIPAXPAUCAIStateGroup_GazeAtWork@@HI@Z).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_RTTI_DECLS
#include "engine/CAIStateGroup_Gaze.h"
class CThingBuilding;
class CAIStateGroup_GazeAtWork : public CAIStateGroup_Gaze {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual CThingBuilding *GetOwner();
    virtual bool IsRunnable();
    virtual bool InitCreaturePosition();
private:
};

 CAIStateGroup_GazeAtWork* Make_00918f90() { return new CAIStateGroup_GazeAtWork; }          // scaffolding: writes the table and with it this function
