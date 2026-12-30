// CTCInventoryAbilities::SetExpressionToButton(long expression, long button) -- assign an expression to a quick-access button (moving it off any other button), or clear the button for a non-positive expression
// Leaf: ?SetExpressionToButton@CTCInventoryAbilities@@QAEXJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F66D9, 186 bytes, `ret 8` (__fastcall).
//   Ego_r.pdb: `?SetExpressionToButton@CTCInventoryAbilities@@QAEXJJ@Z`.
// Callees (ExpressionButtons, CVectorMap<long button, long expression>): LowerBound(const long&) @ 0x005F7FDF,
//   vector<pair<long,long> >::erase(iterator) @ 0x00593139 and push_back(const pair&) @ 0x005947B6 (ICF-shared bodies
//   catalogued as MedianCut::GetNewTreeNode / Vector_PushBack_Pair), CVectorMap<long,long>::Sort() @ 0x005FA496.
// Callers: 0x005F67D9, 0x005F68BC (CTCInventoryAbilities).
// Layout: retail ExpressionButtons at +0x1C8 (PDB +0x208; Abilities +0x160 / AbilityButtons +0x16C sit 0x20 / 0x24
//   below the PDB, and each later 16-byte PDB vector / map is 12 bytes in the shipped STLport class): engine/CTCInventoryAbilities.h, with
//   the CVectorMap of engine/CVectorMap.h over the STLport vector, as in SetAbilityToButton 0x005F6423.
// Shape: the twin of SetAbilityToButton 0x005F6423 (frame-pointer size TU, `optimize("s", on)`): the
//   clear arm is taken for `expression <= 0` (`test ebx,ebx ; jg`), FableWin.pdb's CVectorMap Find / Insert / Update /
//   Sort members inline as there, the value search is its ValFind.
// Label correction: catalogued as `CRandomAppearanceMorph_SetSkeletalMorphValue`; the body is
//   CTCInventoryAbilities::SetExpressionToButton (ExpressionButtons is the CVectorMap<long,long> at +0x1C8).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_PRIORITISED
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CVECTORMAP_VALFIND
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SORT_OUTOFLINE
#include "fable_string.h"
#include "engine/CTCInventoryAbilities.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

void CTCInventoryAbilities::SetExpressionToButton(long expression, long button)
{
    if (expression <= 0) {
        std::pair<long, long>* it = ExpressionButtons.Find(button);
        if (it != ExpressionButtons.end())
            ExpressionButtons.erase(it);
    }
    else {
        std::pair<long, long>* it = ExpressionButtons.ValFind(expression);
        if (it != ExpressionButtons.end())
            ExpressionButtons.erase(it);
        it = ExpressionButtons.Find(button);
        if (it == ExpressionButtons.end()) {
            ExpressionButtons.Insert(button, expression);
            ExpressionButtons.Update();
        }
        else
            it->second = expression;
    }
}
