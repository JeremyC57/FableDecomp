// std::multimap<CCharString, unsigned long>::clear() -- erase every node, reset the header, zero the count
// Leaf: ?clear@?$multimap@VCCharString@@KU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D31B0, 51 bytes; nothing in Fable.exe refers to it.
// Identity: the unit is lib_bank_file.obj. FableWin.pdb and Ego_d.pdb have there the clear of the tree of a multimap (CBankFile::FilenameIndices). The clear
//    of the tree itself is 0x005795C3, in another unit.
// Callee: _Rb_tree::_M_erase 0x00579435.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
typedef std::pair<const CCharString, unsigned long> CIndexEntry;
typedef std::_Rb_tree<CCharString, CIndexEntry, std::_Select1st<CIndexEntry>, std::less<CCharString>, std::allocator<CIndexEntry> > CIndexTree;
template<> void CIndexTree::clear();
template void std::multimap<CCharString, unsigned long>::clear();
