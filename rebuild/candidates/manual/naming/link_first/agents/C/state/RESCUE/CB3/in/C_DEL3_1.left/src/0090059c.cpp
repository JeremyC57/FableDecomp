// CAIStateGroup_NymphFloatAround::CAIStateGroup_NymphFloatAround() -- the CAIStateGroupBase constructor, the vtable, then the two intelligent-pointer members' default constructors
// Leaf: ??0CAIStateGroup_NymphFloatAround@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090059c, 52 bytes, thiscall, `ret`.
// Identity (proven): it stores vtable 0x0128C134 (RTTI .?AVCAIStateGroup_NymphFloatAround@@) after the CAIStateGroupBase constructor 0x008FD255; Ego_r.pdb ??0CAIStateGroup_NymphFloatAround@@QAE@XZ and members PEnemy (CIntelligentPointer<CThingCreatureBase>, +0x14) and LimboEffect (CIntelligentPointer<CThing>, +0x1C); reached by a tail jump from 0x00902694.
// Callees: CAIStateGroupBase::CAIStateGroupBase() 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10.
// Header debt: engine/CAIStateGroup_NymphFloatAround.h / CAIStateGroupBase.h are flat layouts without bases or methods; modelled locally.
#pragma optimize("s", on)   // this module is compiled for size: the deleting destructor ends in `pop ecx`
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS          // all virtual functions of the base
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
class CThing;
class CThingCreatureBase;
class CThingPlayerCreature;
class CThingBuilding;
class CAIStateGroup_NymphFloatAround : public CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsRunnable();
    virtual void Update();
    virtual void OnReplace();

public:
    CAIStateGroup_NymphFloatAround();
    CIntelligentPointer<CThingCreatureBase> PEnemy;   // +0x14
    CIntelligentPointer<CThing> LimboEffect;   // +0x1C
};
CAIStateGroup_NymphFloatAround::CAIStateGroup_NymphFloatAround()
{
}
#pragma optimize("", on)   // template members are compiled with the setting at the end of the file: the deleting destructor of CIntelligentPointer<CThing> is 0x004A9710
