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
// Verifier probe (C06 verify): the thing is engine/CThing.h (PBaseDef +0x70 CDefPointer<const CThingBaseDef>, read through GetPBaseDef).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCBase.h"
class CSummonDef;

#pragma pack(push, 1)
class CTCAISummon : public CTCBase
{ public:
    CDefPointer<const CSummonDef> PSummonDef;              // +0x0c
    virtual void OnInitialActivate();
};
#pragma pack(pop)

void CTCAISummon::OnInitialActivate()
{
    CTCBase::OnInitialActivate();
    CDefPointer<const CThingBaseDef> thingDef(ParentThing->GetPBaseDef());
    thingDef->GetSubDef(&PSummonDef);
}
