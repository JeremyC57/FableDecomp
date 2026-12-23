// CAIStateGroup_GoToPub::CAIStateGroup_GoToPub() -- base CAIStateGroupBase(), this vtable, then the five intelligent-pointer members
// Leaf: ??0CAIStateGroup_GoToPub
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Pragma: optimize("s", on) -- the size TU caches the vtable shared by PBar/PTable in ebx (speed stores it twice).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00900173, length 99 bytes.
// Callees: CAIStateGroupBase::CAIStateGroupBase @ 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10 (x5). Vtables (rtti-vtables.tsv): CAIStateGroup_GoToPub 0x0128BEC4, CIntelligentPointer<..>
// 0x01244344 (PPub), 0x0125A858 (PBar and PTable share one instantiation: the vtable is cached in ebx),
// 0x0123E7E0 (PBarman), 0x01238C6C (PTankard).
//
// Shape: the derived vtable is stored after the base constructor and before the members; each member is
// the inline default constructor CIntelligentPointer<T>() : CBaseIntelligentPointer() {} (base call, then
// its own vtable store through the member's address register edi). PDB layout (sizeof 0xA8): the five
// pointers at +0x14..+0x34, then SeatIndex, Pos, RHSet and the bar state (C3DVector / CRightHandedSet have
// no constructor code). The engine has no CAIStateGroup_GoToPub header: local model from the PDB layout.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#pragma optimize("s", on)

class CThing;
class CThingObject;
class CThingBuilding;
class CThingAICreature;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"


#include "engine/C3DVector.h"
#include "engine/CAIStateGroupBase.h"
class CThingAICreature; class CWorld;
class CRightHandedSet { public: C3DVector Up; C3DVector Forward; };


struct CAIStateGroup_GoToPub : CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual bool IsRunnable();
    virtual void Update();
    virtual bool InitCreaturePosition();
    virtual void OnReplace();
public:
    CIntelligentPointer<CThingBuilding> PPub;       // +0x14
    CIntelligentPointer<CThingObject> PBar;         // +0x1c
    CIntelligentPointer<CThingObject> PTable;       // +0x24
    CIntelligentPointer<CThingAICreature> PBarman;  // +0x2c
    CIntelligentPointer<CThing> PTankard;           // +0x34
    long SeatIndex;                             // +0x3c
    C3DVector Pos;                              // +0x40
    CRightHandedSet RHSet;                      // +0x4c
    long ActionPointIndex;                      // +0x64
    long NextFramePub;                          // +0x68
    long FrameLeavePub;                         // +0x6c
    bool Sitting;                               // +0x70
    long BarActionPointIndex;                   // +0x74
    C3DVector BarPos;                           // +0x78
    CRightHandedSet BarRHSet;                   // +0x84
    long BarIndex;                              // +0x9c
    bool HandsOffMode;                          // +0xa0
    bool UnderScriptControl;                    // +0xa1
    long TimeBeforeAskingForBeer;               // +0xa4
    virtual ~CAIStateGroup_GoToPub();
    CAIStateGroup_GoToPub();
};

CAIStateGroup_GoToPub::CAIStateGroup_GoToPub()
    : CAIStateGroupBase()
{
}