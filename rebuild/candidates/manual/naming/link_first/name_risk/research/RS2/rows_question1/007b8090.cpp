// Fable.exe (TLC, VC7.1) @ 0x007B8090
// Leaf: ??_GCTCOverheadDisplay@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCOverheadDisplay_scalar_deleting_destructor@@YIPAXPAVCTCOverheadDisplay@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CEnginePrimitivePrepareInfo; enum ETCInterfaceType;
class CTCOverheadDisplay : public CTCBase {
public:
    CTCOverheadDisplay(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCOverheadDisplay();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
private:
};

 CTCOverheadDisplay* Make_007b8090(CThing & a0) { return new CTCOverheadDisplay(a0); }          // scaffolding: writes the table and with it this function
