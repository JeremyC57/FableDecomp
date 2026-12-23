// Fable.exe (TLC, VC7.1) @ 0x004E75BD
// Leaf: ??_GCTCCreatureGroup@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCCreatureGroup_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CThingAICreature; enum ETCInterfaceType;
#pragma optimize("s", on)
class CTCCreatureGroup : public CTCBase {
public:
    CTCCreatureGroup(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
public:
    virtual ~CTCCreatureGroup();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool AddNewMember(const CThingAICreature *);
    virtual bool RemoveMember(const CThingAICreature *);
    virtual bool DeactivateMember(const CThingAICreature *);
    virtual bool ActivateMember(const CThingAICreature *);
private:
};

 CTCCreatureGroup* Make_004e75bd(CThing & a0) { return new CTCCreatureGroup(a0); }          // scaffolding: writes the table and with it this function
