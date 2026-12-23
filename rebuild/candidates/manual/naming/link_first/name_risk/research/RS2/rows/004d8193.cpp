// CTCCameraPointBuilding::CTCCameraPointBuilding(CThing& parent) -- CTCCameraPointDefinitionBase(parent), three cleared flags, own vtable
// Leaf: ??0CTCCameraPointBuilding@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: both constructors take CThing& as the PDBs spell them (the base was bound as CTCCameraPointDefinitionBase_Calls(CThing*)).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D8193, length 35 bytes.
// Callees: CTCCameraPointDefinitionBase::CTCCameraPointDefinitionBase(CThing*) @ 0x0075C180 (stores vtable
// 0x01269B04 = CTCCameraPointDefinitionBase; the manifest's "CTCOpinionSource" label on it is propagated).
// Vtable 0x0123ECBC = CTCCameraPointBuilding (rtti-vtables.tsv): the chunk label "CTCEditor" is propagated.
// PDB CTCCameraPointBuilding (0x44 bytes): InMyBuilding +0x40, ExitPoint +0x41, StartPoint +0x42 (the base
// occupies +0x00..+0x3f).
// Shape: /Os pass-through base argument; `xor al,al` and the three byte stores are plain init-list
// initialisers, scheduled BEFORE the derived vtable store.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCCameraPointGeneralCase.h"
class CCharString; class CPersistContext; enum ECameraPointType;
#pragma optimize("s", on)
class CThing;


struct CTCCameraPointBuilding : CTCCameraPointDefinitionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ECameraPointType GetCameraPointType() const;
    virtual bool IsLeafCriteriaMet();
    virtual void OnSerialseLeaf(CPersistContext &);
    virtual bool Validate(CCharString &) const;

    bool InMyBuilding;                                      // +0x40
    bool ExitPoint;                                         // +0x41
    bool StartPoint;                                        // +0x42
    CTCCameraPointBuilding(CThing& parent);
};

CTCCameraPointBuilding::CTCCameraPointBuilding(CThing& parent)
    : CTCCameraPointDefinitionBase(parent)
    , InMyBuilding(false)
    , ExitPoint(false)
    , StartPoint(false)
{
}