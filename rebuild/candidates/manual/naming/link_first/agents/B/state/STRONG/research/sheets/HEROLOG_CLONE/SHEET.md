# HEROLOG_CLONE: _Rb_tree<CHeroLogBookEntry::ECategory, ..>::_M_clone_node (00619950), last open caller of 0047BB90
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
- 0047BB90 (vector<CHeroLogBookEntry> copy constructor) is right: no edit.
- 00619950 `CLongToVectorMap::_M_clone_node` -> `_M_clone_node` of the tree whose _M_copy is landed next to it at 00619A10 (inferred: 0x20-byte node with a 4-byte key and a vector copied by 0047BB90, whose element is CHeroLogBookEntry; same clone text). The exe has no call of 00619950 (read), so the name rests on the callee and the neighbour.
- Recipe: form of landed 0042BE11 (own STLport text, protected member, instantiated in the last line). The vector copy constructor is declared only.
- 00619A10 emits its own _M_clone_node (it expands it in _M_copy): once the home has this name, compare that copy, 67 bytes.
- The other callers of 0047BB90 are done elsewhere: 0047C500 in HEROLOGBOOK_TREE, 0047CB50 in HDR_MAPINDEX_3; 0047A9F0 and 00619A10 are right.

STATUS: READY TO TRY (compile 00619950; compare the copy of 00619A10)
