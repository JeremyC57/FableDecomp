// CNavSwitchableLeafNode::~CNavSwitchableLeafNode() -- compiler-generated destructor: free the UniqueIDsOpen block, then the base destructor.
// Leaf: ??1CNavSwitchableLeafNode@@UAE@XZ
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A84F00, 27 bytes, thiscall, tail jump to CNavNavigableLeafNode::~CNavNavigableLeafNode 0x00A76A80.
// Name: FableWin.pdb. The only caller, 0x00A84EE3, is the deleting destructor 0x00A84EE0. No table store inside: the class declares no
//   destructor. The freed member (+0x20) is UniqueIDsOpen (CVectorMap<unsigned __int64, bool>).
// Callees: free 0x00BFEA14 (STLport allocator<T>::deallocate), ??1CNavNavigableLeafNode@@UAE@XZ 0x00A76A80 (tail jump).
// The compiler emits it with the table in the file of the constructor 0x00A79A30.
#include "../src/compiled/00/a7/CNavSwitchableLeafNode_CNavSwitchableLeafNode_00a79a30.cpp"
