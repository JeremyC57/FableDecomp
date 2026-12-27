// std::_Rb_tree<void*>::_Rb_tree(const less&, const allocator&) of map<void*, float> -- an empty tree: only the header node (STLport 4.6 _tree.h)
// Leaf: ??0?$_Rb_tree@PAXU?$pair@QAXM@std@@U?$_Select1st@U?$pair@QAXM@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXM@std@@@2@@std@@QAE@ABU?$less@PAX@1@ABV?$allocator@U?$pair@QAXM@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD4B1, 42 bytes, compiled for size, `ret 8`; its one call is at 0x004DF9AF in the map constructor 0x004DF9A0.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Thin row: the file of the map constructor holds the copy.
#include "../src/compiled/00/4d/std_map_T_004df9a0_map_004df9a0.cpp"
