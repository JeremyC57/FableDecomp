// _Rb_tree::_M_copy(_Rb_tree_node<pair<const unsigned __int64, CThingPosAndOrientation> >* x, _Rb_tree_node<...>* p) -- STLport structural copy of a map<unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation> subtree: clone x under p, recurse down every right child and walk the left spine iteratively
// Leaf: ?_M_copy@?$_Rb_tree@_KU?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@U?$_Select1st@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@PAU32@0@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008260C0, 192 bytes, thiscall `ret 8`; recursive (0x008260E9 / 0x00826165).
// Callees: _Rb_tree::_M_clone_node @ 0x00825A80 (the TOP clone stays out of line, `ret 4`), malloc @ 0x00BFEA0E (the
//   inlined clone in the loop: 0x30-byte nodes), itself.
// Caller: the ThingsToMove map copy constructor 0x008267C0 (0x0082681B; the landed CScriptedMapBrush copy ctor 0x00827040).
// Label: the catalog's "Linked_CloneNodeLarge" is descriptive; the body is STLport `_Rb_tree::_M_copy`.
// Layout: node = STLport _Rb_tree_node_base (16 bytes) + pair<const unsigned __int64, CThingPosAndOrientation> (0x20);
//   Ego_r.pdb CScriptedMapBrush::CThingPosAndOrientation = {C3DVector Position +0, C3DAngles FacingAngles +0xC}.
// Shape: STLport 4.x verbatim (the 0x008259C0 set twin); VC7.1 keeps the first `_M_clone_node(x)` as a call and inlines
//   the one in the loop by itself. The pair's memberwise copy moves the key and the Position (C3DVector's memberwise
//   user copy ctor: direct [ecx+N] stores) and copies the trivially copyable FacingAngles through its own address
//   (`lea ; add ecx,14h`).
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
template std::_Rb_tree_node<CThingToMove>* CThingsToMoveTree::_M_copy(std::_Rb_tree_node<CThingToMove>* x, std::_Rb_tree_node<CThingToMove>* p);
