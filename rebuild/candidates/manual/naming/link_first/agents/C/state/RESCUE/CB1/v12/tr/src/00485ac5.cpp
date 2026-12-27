// std::_Rb_tree<CWideString>::_Rb_tree(const less&, const allocator&) of map<CWideString, bool> -- an empty tree: only the header node (STLport 4.6 _tree.h)
// Leaf: ??0?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAE@ABU?$less@VCWideString@@@1@ABV?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00485AC5, 42 bytes, compiled for size, `ret 8`; its one call is at 0x00486064 in the map constructor 0x00486055.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Thin row: the file of the map constructor holds the copy.
#include "../src/compiled/00/48/std_map_T_00486055_map_00486055.cpp"
