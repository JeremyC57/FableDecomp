// std::_List_base<CTCCreatureExpression::CExpressionState, std::allocator<CTCCreatureExpression::CExpressionState> >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@VCExpressionState@CTCCreatureExpression@@V?$allocator@VCExpressionState@CTCCreatureExpression@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00729900, 62 bytes, thiscall. The 5-byte jump to it at 0x007299B0 is ~list.
// Element type: CTCCreatureExpression::ExpressionStates (Ego_r.pdb); called by the deleting destructor 0x00729A00.
// Model: explicit instantiation of the shared header (as the landed 0x006F09D0).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CREATURE_EXPRESSION_PASS33
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureExpression.h"
template std::_List_base<CTCCreatureExpression::CExpressionState, std::allocator<CTCCreatureExpression::CExpressionState> >::~_List_base();
