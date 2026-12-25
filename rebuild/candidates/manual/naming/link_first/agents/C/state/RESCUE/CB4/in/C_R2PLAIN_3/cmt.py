import re
_S=lambda r:open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_R2PLAIN_3/src/'+r+'.cpp').read()
def _l(r,k):
    x=[l for l in _S(r).split('\n') if k in l]; return x[0] if x else k
_X='CCountedPointer<const CFileInstaller::CFileInfo>'
C=[('0041e61b','// NUISystem::CManager::ShowErrorMessageOnInstance(long message) -- static: forwards to the front-end UI manager singleton\'s ShowErrorMessage\n',''),
('0041e61b',"0x0041E61B, 14 bytes, static `__fastcall` (argument in ecx). Catalog label\n// NUISystem::CSpellContainerList::AddChild is wrong. Evidence:","0x0041E61B, 14 bytes, `__fastcall` (argument in ecx). Evidence:"),
('0041e61b',"// The static's name is descriptive. Shape:","// Shape:"),
('0088c7c0','_global::_Push_heap(SKeyedPair*, long, long, SKeyedPair, SKeyGreater) -- heap sift-up for 8-byte (long key, dword value) pairs','std::__push_heap of pair<long, CAIStateGroupBase*> -- heap sift-up'),
('0088c7c0','landed _Adjust_heap','landed __adjust_heap'),('0088c7c0','Label correction: the propagated pair<float,EConversationAttitude> label is wrong -- the compare is','The compare is'),
('00680460','_global::_Push_heap(SPair*, long, long, SPair, SLess) -- heap sift-up for 8-byte (long key, dword value) pairs','std::__push_heap of pair<EReactionSpeechType, long> -- heap sift-up'),
('00680460','landed _Adjust_heap','landed __adjust_heap'),('00680460','Label correction: the propagated pair<float,EConversationAttitude> label is wrong -- the compare is','The compare is'),
('0088ce60','STLport __insertion_sort<SElement8*, Compare>','std::__insertion_sort of pair<long, CAIStateGroupBase*>'),
('009c6ec0','// std::list<T_009c6ec0>::~list() -- STLport list destructor: clear','// std::_List_base<'+_X+' >::~_List_base() -- STLport 4.6 _list.h: clear'),
('009c7020','// std::list<T_009c7020>::~list() -- STLport list destructor: clear','// std::list<'+_X+' >::~list() -- the implicit destructor, ~_List_base expanded: clear'),
('009c6ec0',_l('009c6ec0','// Renamed (fistp pass'),'// Identity: it calls 0x009C6CC0, the clear() of this list. The twin 0x009C7020 has the same body: the lower one is ~_List_base, the higher one ~list, as in 0x00442330 / 0x00443290.'),
('009c7020',_l('009c7020','// Renamed (fistp pass'),'// Identity: it calls 0x009C6CC0, the clear() of this list. The twin 0x009C6EC0 has the same body: the lower one is ~_List_base, the higher one ~list, as in 0x00442330 / 0x00443290.'),
('0065fe9a',"// CRetailList_CValue_0065d507::clear() -- destroy every node's CValue_0065d507 value","// std::_List_base<CCountedPointer<CVillageTaskPatrol> >::clear() -- destroy every node's value"),
('0065fe9a','// Retail std::list::clear for CValue_0065d507 values: walks','// It walks'),(  '0065fe9a',' The manifest label is propagated. One of 11 bodies.',''),
('0065fe9a',_l('0065fe9a','// Naming (NF180')+'\n//   (engine','// Naming (NF180, 2026-11-20): the node value is the shared CCountedPointer<CVillageTaskPatrol>\n//   (engine'),
('0065fe9a',' The list is still the row-local\n//   CRetailList_CValue_0065d507 (STLport list<CCountedPointer<CVillageTaskPatrol> >::clear); its own leaf is unchanged (see NOTES).',''),
('0065fe9a','call CValue_0065d507::~CValue_0065d507','call ~CCountedPointer 0x0065D507'),
('00f2a250','and this file is the piece of','and that unit is the piece of'),
('00f2a250','// Why the file holds more than one function (NOTES.md "What decides the base chain"; every function of this file equals its retail\n//   counterpart, tools/sib.py):','// Why that unit holds more than one function (every one of them equals its retail counterpart):'),
('00f2a250','// Header opt-ins: ','// Header opt-ins of that unit: '),
]
