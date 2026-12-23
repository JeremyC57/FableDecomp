// CAIStateGroup_TavernServer::CAIStateGroup_TavernServer() -- base ctor, own vtable, four CThingObject pointers and the pub pointer
// Leaf: ??0CAIStateGroup_TavernServer
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail 0x009016D9, 0x5B bytes. Manifest label "CAIStateGroup_MultiStateAttacker_Constructor" (_global) is wrong: the
// vtable stored at +0 is 0x0128CD14, RTTI `.?AVCAIStateGroup_TavernServer@@`.
// Callees: CAIStateGroupBase::CAIStateGroupBase @ 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10.
// Member vtables (RTTI): CIntelligentPointer<CThingObject> 0x0125A858 (+0x14/+0x1c/+0x24/+0x2c, held in edi),
// CIntelligentPointer<CThingBuilding> 0x01244344 (+0x34).
// Layout from engine/CAIStateGroup_TavernServer.h (PJug, PBar, PTable, PTankard, PPub, then indices / positions /
// right-handed sets left uninitialised). Local model with the real inheritance; the header flattens the bases.
// Pragma: optimize("s") -- the size TU loads a vtable constant used twice or more into a callee-saved register.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#pragma optimize("s", on)

class CThingObject;
class CThingBuilding;


#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_WorkBase.h"
class CThingAICreature; class CWorld;


struct CAIStateGroup_TavernServer : public CAIStateGroup_WorkBase<CAIStateGroupBase> {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual void Update();
    virtual bool IsRunnable();
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual bool InitCreaturePosition();
    virtual void OnReplace();
public:
    CIntelligentPointer<CThingObject>   PJug;                   // +0x14
    CIntelligentPointer<CThingObject>   PBar;                   // +0x1c
    CIntelligentPointer<CThingObject>   PTable;                 // +0x24
    CIntelligentPointer<CThingObject>   PTankard;               // +0x2c
    CIntelligentPointer<CThingBuilding> PPub;                   // +0x34
    long          JugIndex;                                     // +0x3c
    long          ServingActionPointIndex;                      // +0x40
    unsigned char _rest[0x58];                                  // +0x44 ServingPos .. AverageWalkSpeed (to 0x9c)
    CAIStateGroup_TavernServer();
};

CAIStateGroup_TavernServer::CAIStateGroup_TavernServer()
    : CAIStateGroup_WorkBase<CAIStateGroupBase>()
    , PJug()
    , PBar()
    , PTable()
    , PTankard()
    , PPub()
{
}