// std::_Rb_tree<unsigned long, pair<const unsigned long, CArray<C3DVector> >, ...>::_M_erase(node* x) -- STLport: frees a subtree without rebalancing (recurse right, destroy the value, free the node, continue left)
// Leaf: ?_M_erase@?$_Rb_tree@KU?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BD8A10, 67 bytes, `__fastcall`, `ret 4`, self-recursive.
// Identity: the manifest label LTextTreeWalkThrough::BuildTreeArray is propagated across every byte-similar tree erase. The
// rows that call this address (AnimatedMesh updates and destructors) have the tree of map<unsigned long, CArray<C3DVector> >,
// and the node value is a 4-byte key and a 12-byte vector.
// Callees: free @ 0x00BFEA14 (the node and the buffer).
// Layout: STLport node -- colour +0, parent +4, left +8, right +0x0C, value +0x10: a dword key and a malloc-allocated buffer.
// Shape: `while (x) { Erase(x->right); y = x->left; destroy(value); free(x); x = y; }` rotated into a guarded do-while;
// the value's member destructors are inline (out-of-line string destructors called on their addresses).
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"

typedef std::pair<const unsigned long, CArray<C3DVector> > CBoneScalingsEntry;
typedef std::_Rb_tree<unsigned long, CBoneScalingsEntry, std::_Select1st<CBoneScalingsEntry>, std::less<unsigned long>, std::allocator<CBoneScalingsEntry> > CBoneScalingsTree;
template void std::_Rb_tree<unsigned long, CBoneScalingsEntry, std::_Select1st<CBoneScalingsEntry>, std::less<unsigned long>, std::allocator<CBoneScalingsEntry> >::_M_erase(std::_Rb_tree_node<CBoneScalingsEntry>*);
