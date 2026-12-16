// _Rb_tree::_M_insert(_Rb_tree_node_base* x, _Rb_tree_node_base* y, const pair<const unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation>& v, _Rb_tree_node_base* w) -- STLport node insert for the brush's thing-movement map: create the node under y, keep leftmost/rightmost, rebalance, count it
// Leaf: ?_M_insert@?$_Rb_tree@_KU?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@U?$_Select1st@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@U?$_Nonconst_traits@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@2@0@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082F7B0, 163 bytes (+13 int3), thiscall `ret 14h` (hidden iterator, x, y, v, w).
// Identity: the 0x30-byte node (pair<const u64, CThingPosAndOrientation> at +0x10) is CScriptedMapBrush::ThingsToMove
//   (its tree mallocs a 0x30 header, 0x0082E600); the sibling set<u64> instantiation is 0x0082F150. The catalog label
//   "RBTree_Insert" is descriptive.
// Callees: _Rb_tree::_M_create_node(const value_type&) 0x00824FB0 (landed as CRetailTree_00824fb0::BuyNode: malloc 0x30
//   and the pair's memberwise copy), _Rb_global<bool>::_Rebalance(z, root&) 0x0042971D (__cdecl).
// Shape: STLport 4.x `_M_insert` verbatim, as 0x0082F150, with the node factory a call: VC7.1 inlines the u64 set's
//   two-dword copy but not this 32-byte pair copy (a same-TU noinline body here; only _M_insert is graded).
// Port (P4B_STL3, PLAN4 ruling C5-R1; R7: the shared header's emitted spelling is canonical): the row-local STLport model is replaced
//   by the unmodified stlport/fable_map.h (FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY); the row keeps its element types and instantiates the
//   one member explicitly. LEAFEQ PASS against HEAD (same bytes and relocations under the respell map).
//   Was ?_M_insert@?$_Rb_tree@_KU?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@U?$_Select1st@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@2@0@Z.
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#include "engine/C3DVector.h"
class C3DAngles {                                       // trivially copyable
public:
    float X, Y, Z;
};
class CScriptedMapBrush {
public:
    class CThingPosAndOrientation {                     // Ego_r.pdb, 24 bytes
    public:
        C3DVector Position;                             // +0x00
        C3DAngles FacingAngles;                         // +0x0c
    };
};
typedef std::_Rb_tree<unsigned __int64, std::pair<const unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation>, std::_Select1st<std::pair<const unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation> >, std::less<unsigned __int64 >, std::allocator<std::pair<const unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation> > > CPortTree;
template CPortTree::iterator CPortTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const std::pair<const unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation>&, std::_Rb_tree_node_base*);
