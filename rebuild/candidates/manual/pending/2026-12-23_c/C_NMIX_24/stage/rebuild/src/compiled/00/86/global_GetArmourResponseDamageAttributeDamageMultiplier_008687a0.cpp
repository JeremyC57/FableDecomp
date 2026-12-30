// GetArmourResponseDamageAttributeDamageMultiplier(EDamageAttribute, const multimap<CDefPointer<const CArmourDef>, float>&, float, float&) -- scale the damage multiplier by the worn armour's damage attribute response: multiplier = sum over the armour of response * weight / total weight * multiplier (response 1 when an armour has none); always true
// Leaf: ?GetArmourResponseDamageAttributeDamageMultiplier@?A0x82cbdb50@@YI_NW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@std@@@std@@MAAM@Z
// Retail 0x008687A0, 0xBD bytes (+ int3 padding to 0xC0), __fastcall (damage attribute in ecx, the weights in edx; the total weight and
// the in/out multiplier reference on the stack, `ret 8`), returns `mov al,1`. FableWin/Ego_r name (a file-static of the
// combat-damage TU): ?GetArmourResponseDamageAttributeDamageMultiplier@?A0x23f4dc30@@YI_NW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@...@std@@MAAM@Z.
// Caller: 0x00869231, in the hit-damage evaluation next to GetArmourThresholdValueFromArmourWeights (0x008686E0).
// Layout (retail): CArmourDef DamageTypeResponse +0x48 (12-byte STLport maps: AugmentationResponse +0x3C, DamageTypeResponse +0x48,
// ArmourThresholds +0x54); the weights multimap node holds the def pointer (+0x10) and the weight float (+0x14).
// Constants 0.0f @ 0x0122DEDC, 1.0f @ 0x0122DED8.
// Shape: `weight` is loaded before the lookup; the division by the total weight becomes a multiplication by its reciprocal, taken once.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MULTIMAP_PASS22_ATMOS_ITERATION
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_CARMOURDEF_DTOR_DECL
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CArmourDef.h"
#include "engine/CCompareDefPointer.h"

typedef std::multimap<CDefPointer<const CArmourDef>, float, CCompareDefPointer<const CArmourDef, float> > TArmourWeights;
namespace {
bool __fastcall GetArmourResponseDamageAttributeDamageMultiplier(EDamageAttribute attribute, const TArmourWeights& weights, float totalWeight, float& multiplier)
{
    float result = 0.0f;
    for (TArmourWeights::const_iterator it = weights.begin(); it != weights.end(); ++it)
    {
        float scale = it->second / totalWeight * multiplier;
        float response = 1.0f;
        std::map<EDamageAttribute, float>::const_iterator found = it->first->DamageTypeResponse.find(attribute);
        if (found != it->first->DamageTypeResponse.end())
            response = found->second;
        result += response * scale;
    }
    multiplier = result;
    return true;
}
}
#ifdef _MSC_VER
#pragma optimize("s", on)   // the unused copies of 0x004292C0 and 0x005BA9BE at the end of the unit are size code, as their homes
#endif
