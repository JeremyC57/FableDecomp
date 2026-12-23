// Fable.exe (TLC, VC7.1) @ 0x00785D60
// Leaf: ??_GCTCVolumeContainmentTracker@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCVolumeContainmentTracker_scalar_deleting_destructor@@YIPAXPAVCTCVolumeContainmentTracker@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CTCVolumeContainmentTracker : public CTCBase {
public:
    CTCVolumeContainmentTracker(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCVolumeContainmentTracker();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnCreate();
private:
};

 CTCVolumeContainmentTracker* Make_00785d60(CThing & a0) { return new CTCVolumeContainmentTracker(a0); }          // scaffolding: writes the table and with it this function
