// CTCCreatureExpression::CTCCreatureExpression::CExpressionState::Update(float) -- approach primary weight or fade nonprimary expression.
// Native 00729110,229 bytes. No callees. Pool122DED4=3,122DED8=1,122DEDC=0 independently read.
// PDB CTCCreatureExpression::CExpressionState size20 and fields from struct_layouts_egor.tsv80410; no engine header exists.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00729110 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Update@CExpressionState@CTCCreatureExpression@@QAEXM@Z
// Flags: /O2 /Oy /W3
// FableWin 0253B2E0, nested class in the expression state list.
#define FABLE_RETAIL_CREATURE_EXPRESSION_PASS33
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CTCCreatureExpression.h"

// Inline-budget: the existing owner expands the clamp at all three sites.
static FABLE_FORCEINLINE void ClampWeight(float& weight, const float& lower, const float& upper)
{
    if (weight < lower) weight=lower;
    else if (weight > upper) weight=upper;
}

void CTCCreatureExpression::CExpressionState::Update(float time)
{
    OldWeight=Weight;
    if (Primary) {
        if (Weight < MaxWeight) {
            Weight+=time*3.0f;
            ClampWeight(Weight,0.0f,MaxWeight);
        } else if (Weight > MaxWeight) {
            Weight-=time*3.0f;
            ClampWeight(Weight,MaxWeight,1.0f);
        }
    } else {
        Weight-=time*3.0f;
    }
    ClampWeight(Weight,0.0f,1.0f);
}
