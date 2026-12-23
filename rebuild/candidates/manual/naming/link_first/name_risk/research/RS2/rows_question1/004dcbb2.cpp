// Fable.exe (TLC, VC7.1) @ 0x004DCBB2
// Leaf: ??_GCTCDecapitation@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCDecapitation_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CTCBase; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCDecapitation : public CTCBase {
public:
    CTCDecapitation(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCDecapitation();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void Copy(const CTCBase &);
private:
};

 CTCDecapitation* Make_004dcbb2(CThing & a0) { return new CTCDecapitation(a0); }          // scaffolding: writes the table and with it this function
