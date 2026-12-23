// Leaf: ??$find@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@?$_Rb_tree@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@PAU123@U?$_Identity@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@U?$less@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@5@V?$allocator@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@5@@std@@QBE?AU?$_Rb_tree_iterator@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@U?$_Const_traits@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@@1@ABQAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_PROCESSES   // declares CStackEntry
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
typedef NScreenEffect::CScreenEffectPriorityStack::CStackEntry* CKey;
typedef std::_Rb_tree<CKey, CKey, std::_Identity<CKey>, std::less<CKey>, std::allocator<CKey> > CKeyTree;
template CKeyTree::const_iterator CKeyTree::find<CKey>(const CKey&) const;
