// std::_Rb_tree<EOpinionAttitudeType, std::pair<const EOpinionAttitudeType, bool>, ...>::~_Rb_tree() -- clear the tree, then free its header node
// Leaf: ??1?$_Rb_tree@W4EOpinionAttitudeType@@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@@3@U?$less@W4EOpinionAttitudeType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00451A03. Callees: the tree's clear() 0x004511A6, free (import thunk) 0x00BFEA14.
// Name: the tree of COpinionPersonalityDef::AttitudeEnabled, std::map<EOpinionAttitudeType, bool> (Ego_r.pdb member record): ~COpinionPersonalityDef 0x00456FD8 calls this function at
//   0x00456FF1 for its member at +0x44, and it is
//   the only typed caller. The clear() that it calls is landed under the name of the same tree.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "stlport/fable_map.h"
#include "engine/EOpinionAttitudeType.h"
#pragma optimize("s", on)
typedef std::pair<const EOpinionAttitudeType, bool> TValue;
template std::_Rb_tree<EOpinionAttitudeType, TValue, std::_Select1st<TValue>, std::less<EOpinionAttitudeType>, std::allocator<TValue> >::~_Rb_tree();
