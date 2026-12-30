// GetArmourThresholdValueFromArmourWeights(EDamageAttribute, const multimap<CDefPointer<const CArmourDef>, float>&, float) -- the weighted armour threshold for a damage attribute: sum over the worn armour of threshold(attribute) * weight / total weight (0 when an armour has no threshold for it)
// Leaf: ?GetArmourThresholdValueFromArmourWeights@?A0x71e43bfe@@YIMW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@std@@@std@@M@Z
// Retail 0x008686E0, 0xB9 bytes (+ int3 padding to 0xC0), __fastcall (attribute in ecx, the weights in edx, the total
// weight on the stack, `ret 4`), float in st0. FableWin/Ego_r name (a file-static of the combat-damage TU):
// ?GetArmourThresholdValueFromArmourWeights@?A0x23f4dc30@@YIMW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@...@std@@M@Z.
// Caller: 0x00869207 (the hit-damage evaluation that compares the result with a threshold field and sets a flag).
// Layout (retail): CArmourDef AugmentationResponse +0x3C, DamageTypeResponse +0x48, ArmourThresholds +0x54 (Ego_r
// +0x40/+0x50/+0x60: retail STLport maps are 12 bytes {header node pointer, node count, empty compare}); the weights
// multimap node holds the CDefPointer (the def pointer itself, +0x10) and the weight float (+0x14). Constants 0.0f @
// 0x0122DEDC, 1.0f @ 0x0122DED8.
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
float __fastcall GetArmourThresholdValueFromArmourWeights(EDamageAttribute attribute, const TArmourWeights& weights, float totalWeight)
{
    float threshold = 0.0f;
    for (TArmourWeights::const_iterator it = weights.begin(); it != weights.end(); ++it)
    {
        float weight = it->second;
        float value = 0.0f;
        std::map<EDamageAttribute, float>::const_iterator found = it->first->ArmourThresholds.find(attribute);
        if (found != it->first->ArmourThresholds.end())
            value = found->second;
        threshold += value * weight / totalWeight;
    }
    return threshold;
}
}
#ifdef _MSC_VER
#pragma optimize("s", on)   // the unused copies of 0x004292C0 and 0x005BA9BE at the end of the unit are size code, as their homes
#endif
