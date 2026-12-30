// _Rb_tree::_M_clone_node(_Rb_tree_node<pair<const unsigned __int64, CThingPosAndOrientation> >* x) -- STLport node clone for the ThingsToMove map: allocate a node, copy-construct the value, copy the colour and clear both children
// Leaf: ?_M_clone_node@?$_Rb_tree@_KU?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@U?$_Select1st@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@PAU32@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00825A80, 93 bytes (+int3 pad), thiscall `ret 4` (`this` unused).
// Callee: malloc @ 0x00BFEA0E (0x30-byte node).
// Caller: _Rb_tree::_M_copy 0x008260C0 (its top clone, 0x008260D0).
// Label: the catalog's "Linked_CloneNode" is descriptive; the body is STLport `_Rb_tree::_M_clone_node` of
//   map<unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation>.
// Shape: `tmp = _M_create_node(x->_M_value_field); _S_color(tmp) = _S_color(x); _S_left(tmp) = 0; _S_right(tmp) = 0;
//   return tmp;` -- `_M_create_node` = `malloc(sizeof(node))` + the null-tested placement copy (`lea ecx,[eax+10h] ;
//   cmp ecx,edx`): the key and Position move directly, FacingAngles through its own address; one zero register (edx)
//   serves the null test and both child stores.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSTOMOVE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#define FABLE_RETAIL_STLP_TREE_CLONE_NODE_PLAIN
#include "stlport/fable_map.h"
#include "engine/CScriptedMapBrush.h"
typedef std::pair<const unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation> CThingToMove;
typedef std::_Rb_tree<unsigned __int64, CThingToMove, std::_Select1st<CThingToMove>, std::less<unsigned __int64>, std::allocator<CThingToMove> > CThingsToMoveTree;
template std::_Rb_tree_node<CThingToMove>* CThingsToMoveTree::_M_clone_node(std::_Rb_tree_node<CThingToMove>* x);
