// Fable.exe (TLC, VC7.1) @ 0x006866D0
// Leaf: ??_GCTCCreatureOpinionOfHero@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCCreatureOpinionOfHero_scalar_deleting_destructor@@YIPAXPAVCTCCreatureOpinionOfHero@@HI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
class CTCCreatureOpinionOfHero : public CTCBase {
public:
    CTCCreatureOpinionOfHero(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCCreatureOpinionOfHero();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnInitialActivate();
    virtual void OnKill();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsComponentSerialisable() const;
private:
};

 CTCCreatureOpinionOfHero* Make_006866d0(CThing & a0) { return new CTCCreatureOpinionOfHero(a0); }          // scaffolding: writes the table and with it this function
