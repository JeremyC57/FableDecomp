// Fable.exe (TLC, VC7.1) @ 0x004DBF3A
// Leaf: ??_GCTCTargeted@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCTargeted_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCTargeted : public CTCBase {
public:
    CTCTargeted(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCTargeted();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual bool IsComponentSerialisable() const;
protected:
    virtual void OnSerialise(CPersistContext &, bool);
private:
};

 CTCTargeted* Make_004dbf3a(CThing & a0) { return new CTCTargeted(a0); }          // scaffolding: writes the table and with it this function
