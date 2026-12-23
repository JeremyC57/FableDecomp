#ifndef FABLE_ENGINE_CTCGATHERPOINTBASE_H
#define FABLE_ENGINE_CTCGATHERPOINTBASE_H
// CTCGatherPointBase (new, chunk Q1): RTTI .?AVCTCGatherPointBase@@ : CTCBase (ghidra_out/rtti_bases.tsv), vtable 0x012421E4.
// Ego_r.pdb layout (struct_layouts_egor.tsv, 32 bytes): Users (vector<CIntelligentPointer<const CThing> >) +0x0C, MaxOccupation
// +0x1C; the retail STLport vector is 12 bytes, so MaxOccupation sits at +0x18 (ctor 0x004E0AAB stores 1000 there), sizeof 0x1C.
// Name set (Ego_r.pdb / FableWin.pdb): ??0CTCGatherPointBase@@QAE@AAVCThing@@@Z, ?GetInterfaceType@..UBE?AW4ETCInterfaceType@@XZ,
// ?OnInitialActivate@..UAEXXZ, ?HasFrameUpdate@..UBE_NXZ, ?FrameUpdate@..UAEXXZ, ?OnSerialise@..UAEXAAVCPersistContext@@_N@Z,
// ?IsComponentSerialisable@..UBE_NXZ, ?AddAsUser@..QAE_NABVCThing@@@Z, ?RemoveAsUser@..QAEXABVCThing@@@Z and the protected
// virtuals ?IsPointInside@..MBE_NABVC3DVector@@@Z (derived overrides only: pure here, slot 28), ?Init@..MAEXXZ (slot 29,
// 0x004E0AE4) and ?OnSerialiseLeaf@..MAEXAAVCPersistContext@@@Z (slot 30, 0x004E0AE5). The editor virtuals
// (Get/SetFromPropertiesStruct, Set/GetLeafData...) are absent from retail, as in CTCBase.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing; class C3DVector; class CPersistContext;
class C3DVector; class CPersistContext; enum ETCInterfaceType;
class CTCGatherPointBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsPointInside(const C3DVector &) const = 0;
protected:
    virtual void Init();
    virtual void OnSerialiseLeaf(CPersistContext &);

public:
    CTCGatherPointBase(CThing&);                                         // 0x004E0AAB
    bool AddAsUser(const CThing&);
    void RemoveAsUser(const CThing&);
protected:
    std::vector<CIntelligentPointer<const CThing> > Users;               // +0x0c
    long MaxOccupation;                                                  // +0x18
};
FABLE_STATIC_ASSERT(sizeof(CTCGatherPointBase) == 0x1c);
#endif
