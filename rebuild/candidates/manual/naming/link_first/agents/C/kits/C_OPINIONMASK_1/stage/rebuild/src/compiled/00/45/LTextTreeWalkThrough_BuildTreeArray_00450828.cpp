// std::_Rb_tree<EOpinionDeedType>::_M_erase(node*) of map<EOpinionDeedType, bool> -- frees a subtree: right child by recursion, then the left (STLport 4.6 _tree.c)
// Leaf: ?_M_erase@?$_Rb_tree@W4EOpinionDeedType@@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@U?$less@W4EOpinionDeedType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00450828, 45 bytes, compiled for size, `ret 4`; calls at 0x0045083A (itself) and at 0x00451167 in _Rb_tree<EOpinionDeedType>::clear 0x00451159.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Thin row: the file of the map constructor 0x00453465 holds the copy.
#include "../src/compiled/00/45/stdmapEOpinionDeedTypeboolstdlessEOpinionDeedTypestdallocatorstdpairEOpinionDeed_map_00453465.cpp"
