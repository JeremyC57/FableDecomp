// Fable.exe (TLC, VC7.1) @ 0x004DC7AC
// Leaf: ??_GCTCExpression@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCExpression_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCExpression : public CTCBase {
public:
    CTCExpression(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCExpression();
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

 CTCExpression* Make_004dc7ac(CThing & a0) { return new CTCExpression(a0); }          // scaffolding: writes the table and with it this function
