// CTCDrainLife::GetSoulEffect() const -- the effect "SOUL_EFFECT" of the definition, 0 without one
// Leaf: ?GetSoulEffect@CTCDrainLife@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C3070. Name: FableWin.pdb and Ego_r.pdb.
// Callees: CDefClassBase::GetSubDef<CSpecialEffectsDef> 0x00669580, CSpecialEffectsDef::GetEffectFromString 0x00669D30, the string constructor and destructor.
// Layout: PDef +0x0c.
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCDRAINLIFE_PASS22
#define FABLE_RETAIL_DRAIN_PULSE_PASS29
#define FABLE_RETAIL_CDRAINLIFEDEF_PASS22
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCDrainLife.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
long CTCDrainLife::GetSoulEffect() const
{
    CDefPointer<const CSpecialEffectsDef> pspecial_effects;
    long result = 0;
    long effect = 0;
    {
        CCharString effectname("SOUL_EFFECT");
        if (PDef->GetSubDef(&pspecial_effects)) {
            pspecial_effects->GetEffectFromString(effectname, effect);
            result = effect;
        }
    }
    return result;
}
