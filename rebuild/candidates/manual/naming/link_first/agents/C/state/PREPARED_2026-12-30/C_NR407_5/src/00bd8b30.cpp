// std::map<unsigned long, CArray<C3DVector> >: _M_copy(node* x, node* p) -- copies the subtree x under the node p and returns the copy
// Leaf: ?_M_copy@?$_Rb_tree@KU?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@PAU32@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BD8B30, 193 bytes, thiscall `ret 8` (x, p; returns the cloned top).
// Identity: recursive (0x00BD8B82, 0x00BD8BD6) and called by the tree operator= 0x00BD8D00. Node 0x20 bytes = 0x10 links + a 4-byte key + a
//   12-byte array copied by the vector<C3DVector> copy constructor: Ego_r.pdb CEngineInternalPrimitiveAnimatedMesh::CCache {map<unsigned long,
//   CArray<C3DVector> > BoneScalings}; its operator[] is 0x00BD9110 (called by InitialiseBoneScalings 0x00BD2A90).
// Callees: malloc @ 0x00BFEA0E (the 0x20-byte node), std::vector<C3DVector> copy constructor 0x006F0810 (the copy constructor of CArray is
//   expanded; its own copy stands at 0x0075F6A0).
// Model: the shared stlport/fable_map.h and engine/CArray.h; the explicit instantiation makes the compiler write this one member.
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"

typedef std::pair<const unsigned long, CArray<C3DVector> > CBoneScalingsEntry;
template std::_Rb_tree_node<CBoneScalingsEntry>* std::_Rb_tree<unsigned long, CBoneScalingsEntry, std::_Select1st<CBoneScalingsEntry>, std::less<unsigned long>, std::allocator<CBoneScalingsEntry> >::_M_copy(std::_Rb_tree_node<CBoneScalingsEntry>* x, std::_Rb_tree_node<CBoneScalingsEntry>* p);
