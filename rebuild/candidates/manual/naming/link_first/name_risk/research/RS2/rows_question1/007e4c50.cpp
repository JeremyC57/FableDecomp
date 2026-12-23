// Fable.exe (TLC, VC7.1) @ 0x007E4C50
// Leaf: ??_GCTCCreditsUI@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCCreditsUI_scalar_deleting_destructor@@YIPAXPAVCTCCreditsUI@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CEnginePrimitivePrepareInfo; enum ETCInterfaceType;
class CTCCreditsUI : public CTCBase {
public:
    CTCCreditsUI(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCCreditsUI();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
private:
};

 CTCCreditsUI* Make_007e4c50(CThing & a0) { return new CTCCreditsUI(a0); }          // scaffolding: writes the table and with it this function
