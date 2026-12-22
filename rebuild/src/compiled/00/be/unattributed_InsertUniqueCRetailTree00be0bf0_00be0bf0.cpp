// Leaf: ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@U?$_Select1st@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@2@@Z
// std::pair<std::_Rb_tree_iterator<std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock>, std::_Nonconst_traits<std::pair<long const, CEngineStaticMapFileBlockManage... -- STLport insert_unique over long keys: descend from the root, step back through the out-of-line decrement @ 0x00BE0310 unless at begin, insert through the hidden-pointer _M_insert @ 0x00BE0B20; returns {iterator, inserted} through the hidden pointer
//   Was the stand-in label: CRetailTree_00be0bf0::InsertUnique(const SValue&) -- STLport insert_unique over long keys: descend from the root, step back through the out-of-line decrement @ 0x00BE0...
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE0BF0, oracle length 180 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; mov ebx,[value] ; push ebp ; mov ebp,ecx ; mov ecx,[ebp] ; push esi ; mov esi,[ecx+4] ; test esi,esi ; push edi ; mov edi,ecx ; mov al,1 ; je J ; L: (compare key with [node+10h]) ; mov edi,esi ; (left or right) ; test esi,esi ; jne L ; J: test al,al ; (j = y) ; je C ; cmp edi,[head+8] ; jne D ; (insert x,y,v,0 ; result {it,true}) ; ret 8 ; D: lea ecx,[j] ; call iterator::operator-- ; C: (compare [j+10h] with key) ; jae F ; (insert ; result {it,true}) ; ret 8 ; F: (result {j,false}) ; ret 8
// STLport `_Rb_tree::insert_unique(const value_type&)`: `y` starts at the header, `x` at the root
// (+4 of the header), and the descent keeps `comp = key < node key` choosing left (+8) or right
// (+0xC); if the last comparison went left and `y` is not the leftmost node (+8 of the header),
// the iterator steps back through the out-of-line decrement @ 0x00BE0310; a key that is not
// already present is inserted through _M_insert @ 0x00BE0B20 (x, y, value, null; the inserted
// iterator is written through an explicit result pointer -- the address of `j`, whose slot is
// the dead value-argument slot -- and returned) and the {iterator, bool} pair is written
// through the function's own hidden pointer. The node layout is STLport's (colour, parent, left, right,
// value at +0x10). Labels are propagated; names are descriptive. One of 16 bodies.
// TU: VC7.1 emits ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@U?$_Select1st@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@2@@Z as a pick-any COMDAT in the landed row 0x00BE06B0 (CEngineStaticMapFileBlockManager_AddRequest_00be06b0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/be/CEngineStaticMapFileBlockManager_AddRequest_00be06b0.cpp"
