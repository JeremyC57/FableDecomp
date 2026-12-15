// CCreatureActionBase::GetActionSpeedParameter() const -- the action's speed parameter: the creature's CCreatureStatsDef speed when its def has that sub-def, else 0
// Leaf: ?GetActionSpeedParameter@CCreatureActionBase@@MBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00692C30, 76 bytes, thiscall, `ret`.
// Identity (proven): slot 63 of the CCreatureActionBase-derived vtables (e.g. CCreatureAction_StartSneaking 0x01258DFC
//   slot 63 = 0x00692C30, 404 vtable references: the base implementation); Ego_r.pdb
//   ?GetActionSpeedParameter@CCreatureActionBase@@MBEMXZ (protected virtual, const, float).
// Callees: CBaseIntelligentPointer::GetPItem() const 0x00A01B50 (PCreature +0x08),
//   CDefClassBase::GetSubDef<CCreatureStatsDef>(CDefPointer<const CCreatureStatsDef>*) const 0x00696130 (landed, Ego_r
//   template spelling) on the creature's thing def (+0x70); the def's virtual slot 1 (+4) when its count drops to zero.
// Layout: CCreatureStatsDef::Speed +0x3C (Ego_r.pdb).
// Shape: the thing def is a named local (so &stats is pushed after the GetPItem call); the float result is a zeroed local (frame word 0), the def pointer a zeroed local (frame word 1) whose
//   destructor releases it behind a null test (`dec [ecx+4] ; jne` with the def kept in ecx: needs the stand-in body).
// Copy fix (PLAN3 S2_FC1, family (c)): HEAD's same-TU stand-in body defined the PDB-named pick-any COMDAT
//   ??$GetSubDef@VCCreatureStatsDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureStatsDef@@@@@Z with fake bytes (25 B, over a made-up FindDef
//   callee), referenced by the graded call (the home 0x00696130 precedes this object in catalog order, so the
//   link keeps the home's copy; an open copy defect of the 2026-12-15 ruling). The def side moves onto the shared
//   engine/CCreatureStatsDef.h (retail variant; the inline StatGetTypeName under FABLE_RETAIL_CCREATURESTATSDEF_TYPENAME_INLINE, FableWin.pdb),
//   CThingBaseDef.h and CDefinitionManager.h, whose visible noinline FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY is the real body: the copy is
//   object-identical to the home's. The creature model keeps its landed shape, the +0x70 word a raw const CThingBaseDef* (a CDefPointer
//   member read through operator-> on the GetPItem() result costs an `add eax,70h`).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER                // engine/CCreatureStatsDef.h's retail variant (on CSubDefClassBase)
#define FABLE_RETAIL_CCREATURESTATSDEF_TYPENAME_INLINE
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureStatsDef.h"
#include "engine/CDefinitionManager.h"

class CBaseObject;
class CBaseIntelligentPointer {
public:
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void* PData;                                         // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
};
class CThingCreatureBase { public:
    unsigned char  _pad00[0x70];
    const CThingBaseDef* PDef;                           // +0x70 (CThing.h's PBaseDef word, read as the raw def pointer as landed)
};
class CCreatureActionBase {
public:
    virtual ~CCreatureActionBase();
    unsigned char                           _pad04[4];   // +0x04
    CIntelligentPointer<CThingCreatureBase> PCreature;   // +0x08
protected:
    virtual float GetActionSpeedParameter() const;
};

float CCreatureActionBase::GetActionSpeedParameter() const
{
    float speed = 0.0f;
    CDefPointer<const CCreatureStatsDef> stats;
    const CThingBaseDef* def = PCreature.GetPItem()->PDef;
    if (def->GetSubDef(&stats))
        speed = stats->Speed;
    return speed;
}