// CCreatureAction_Die::FinishAction  (retail 0x008ed830, __fastcall, void)
// Leaf: ?FinishAction@CCreatureAction_Die@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).

#include "engine/CThing.h"

struct RetObj
{
};

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct SubObj
{
};

#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#include "engine/CCreatureActionBase.h"

class CCreatureAction_Die : public CCreatureActionBase
{ public:

    virtual void FinishAction();
};

void CCreatureAction_Die::FinishAction()
{
    CCreatureActionBase::FinishAction();
    ((CThing*)(((RetObj*)((CBaseIntelligentPointer*)&PCreature)->GetPItem())))->Kill(true);
}
