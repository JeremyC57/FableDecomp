// CTCAISummon::OnInitialActivate() -- run the base hook, then fetch the summon sub-def from the parent thing's def into PSummonDef
// Leaf: ?OnInitialActivate@CTCAISummon@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FDE70, length 54 bytes (+ int3 padding).
// Callees: CTCBase's hook @ 0x00686870 (called non-virtually; manifest "$E2"), CDefClassBase::GetSubDef<
// CSummonDef>(CDefPointer<T>*) const @ 0x007FE5B0 (manifest "GetSubDef<CAICreatureWillPowerIndicatorDef>" names
// a byte-identical instantiation), and the thing def's virtual slot 1 (`jmp [edx+4]`, the release's
// destroy as a sibling call) when the local copy drops the last count.
//
// Layout: the thing keeps its counted def pointer at +0x70 (retail); CTCAISummon::PSummonDef
// (CDefPointer<CSummonDef>) is +0x0c (Ego_r.pdb).
// Shape: the def pointer is COPIED into a local (`mov esi,[eax+70h] ; test ; inc [esi+4]`, the copy
// constructor's add-ref) that is never address-taken, so it lives in esi through the GetSubDef call
// and its destructor (`dec [esi+4] ; jne`, no null store on a dead local) -- the virtual destroy is
// the last action and becomes a tail jump.
// Header note: engine/CDefClassBase.h and CSummonDef.h hold flattened layouts without the counted-def
// virtuals, so the def classes are modelled locally with a _Retail suffix.
// Name fix (PLAN3 S2_SPLIT26): the callee 0x007FE5B0 is Ego_r.pdb / FableWin.pdb ??$GetSubDef@VCSummonDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCSummonDef@@@@@Z
//   (was the row-local ?GetSubDef@CDefClassBase_Retail@@QBE_NPAV?$CDefPointer@UCSummonDef_Retail@@@@@Z). Letters only: the def side takes the shared headers
//   (CDefClassBase's GetSubDef member template, declared with no body here, so this object emits no copy; CDefPointer, whose copy
//   constructor and destructor give the local's add-ref and release; CThingBaseDef behind the thing's +0x70 def pointer), replacing the
//   _Retail def models; the member is the Ego_r CDefPointer<const CSummonDef>.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
class CSummonDef;

class CThing
{ public:
    unsigned char          _pad_0x00[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;      // +0x70 (Ego_r CThing::PBaseDef)
};

#pragma pack(push, 1)
#pragma pack(pop)
// agentNF19: the base is the shared retail CTCBase model (engine/CTCBase.h, FABLE_RETAIL_CTCBASE: vptr +0x00, ParentThing +0x04,
// ToBeRemoved +0x08, IsInGlobalUpdateTCs +0x09, size 0x0C), so the base call binds ?OnInitialActivate@CTCBase@@UAEXXZ (0x00686870, vtable slot 6).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
#pragma pack(push, 1)

class CTCAISummon : public CTCBase
{ public:
    CDefPointer<const CSummonDef> PSummonDef;             // +0x0c
    virtual void OnInitialActivate();
};
#pragma pack(pop)

void CTCAISummon::OnInitialActivate()
{
    CTCBase::OnInitialActivate();
    CDefPointer<const CThingBaseDef> thingDef(ParentThing->PBaseDef);
    thingDef->GetSubDef(&PSummonDef);
}