#ifndef FABLE_ENGINE_CTCDEGRADABLEBASE_H
#define FABLE_ENGINE_CTCDEGRADABLEBASE_H
// NEW (agentNF10, row 0x008EC870 CTCDegradableBase::OnCreate): the base of the degradable components. RTTI .?AVCTCDegradableBase@@ :
// CTCBase (ghidra_out/rtti_bases.tsv); vtable 0x0126A6A4 slot 4 OnCreate 0x008EC870. Members: Ego_r.pdb CTCDegradableBase
// (struct_layouts_egor.tsv, 0x1C, no STL member: the same offsets in retail; OnCreate stores LastWorldFrameHit `[esi+0Ch]`,
// PCurrentDegradableInfo `[esi+14h]`, PParentThingPhysical `[esi+18h]` and fills PDefinition at +0x10). Methods: the Ego_r.pdb
// spellings the rows define (?OnCreate@CTCDegradableBase@@MAEXXZ: protected virtual). Needs FABLE_RETAIL_CTCBASE and
// FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
class CDegradableDef;
class CDegradableInfo;
class CThingPhysical;
class C3DVector; class CThing; enum ETCInterfaceType;
class CTCDegradableBase : public CTCBase {
// Functions the rows call on this class, as FableWin.pdb declares them.
protected:
    CTCDegradableBase(CThing &);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnHitByMelee(const C3DVector &, const C3DVector &, CThing &);
    virtual void OnHitByShot(const C3DVector &, const C3DVector &, CThing &);
    virtual void OnHit(const C3DVector &, const C3DVector &);
protected:
    virtual void OnCreate();
    virtual void OnInitialActivate();

#ifdef FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
public:
static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_DEGRADABLE;}
#endif
#ifdef FABLE_RETAIL_GENERATOR_FRAME_PASS29
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_DEGRADABLE;}
    bool IsFullyDegraded() const;
#endif
protected:
private:
    long                              LastWorldFrameHit;                 // +0x0c
    CDefPointer<const CDegradableDef> PDefinition;                       // +0x10
    const CDegradableInfo*            PCurrentDegradableInfo;            // +0x14
    CThingPhysical*                   PParentThingPhysical;              // +0x18
};
FABLE_STATIC_ASSERT_AT(32, sizeof(CTCDegradableBase) == 0x1c);
#endif
