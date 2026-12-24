#define FABLE_RETAIL_STLP_TREE_NODES_ONLY_PASS32
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_map.h"
#pragma optimize("s", on)
void** __fastcall RBTree_Iterator_SetToMaxNode_005b19c0(void** iterator){*iterator=std::_Rb_global<bool>::_M_decrement((std::_Rb_tree_node_base*)*iterator);return iterator;}
