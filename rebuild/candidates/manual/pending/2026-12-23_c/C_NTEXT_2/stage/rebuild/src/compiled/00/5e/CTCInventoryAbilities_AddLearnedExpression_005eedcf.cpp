// CTCInventoryAbilities::AddLearnedExpression(long expressionIndex) -- appends the expression to the learned ones
// Leaf: ?AddLearnedExpression@CTCInventoryAbilities@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EEDCF; std::vector<long>::push_back 0x00485FF3 on the member at +0x1BC.
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE   // 0x00485FF3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_LEARNEDEXPRESSION
#include "fable_string.h"
#include "engine/CTCInventoryAbilities.h"
void CTCInventoryAbilities::AddLearnedExpression(long expressionIndex)
{
    ReceivedExpressionOrder.push_back(expressionIndex);
}
