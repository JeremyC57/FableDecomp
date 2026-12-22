# VECMEMBERS: single vector / deque members under stand-in names (one row per name)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 0040e130 protected: void __thiscall std::_Deque_base<enum ETutorialCategory, class std::allocator<enum ETutorialCategory>>::_M_destroy_nodes(enum ETutorialCategory **, enum ETutorialCategory **). Name already bound by landed 00412210 ~deque<ETutorialCategory> (read). The thiscall member never uses ecx, so stdcall and thiscall give the same bytes.
- 0040f470 public: __thiscall std::_Deque_base<enum ETutorialCategory, class std::allocator<enum ETutorialCategory>>::~_Deque_base<enum ETutorialCategory, class std::allocator<enum ETutorialCategory>>(void). Retail reads _M_map +0x20, _M_start._M_node +0x0C, _M_finish._M_node +0x1C and calls 0040E130, byte for byte the shape of landed 0048CAF0; its neighbour 0040F4A0 is landed _Deque_base<ETutorialCategory>::_M_initialize_map (read). No caller.
- 0046324a protected: void __thiscall std::vector<struct std::pair<enum EReactionSpeechType, long>, class std::allocator<struct std::pair<enum EReactionSpeechType, long>>>::_M_clear(void). Name already bound by landed 00463169, its only caller (read).
- 0059ab7c ??0?$_Vector_base@V?$CCountedPointer@VCComponent@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@std@@QAE@IABV?$allocator@V?$CCountedPointer@VCComponent@NUISystem@@@@@1@@Z. Name already bound by landed 0059AE54, its only caller (read).
- 00656fab public: void __thiscall std::vector<class C2DCoordI, class std::allocator<class C2DCoordI>>::resize(unsigned int, class C2DCoordI const &). Name already bound by landed 00652F0A and 00657069 (read). Its callees are landed erase 00515C20 and _M_fill_insert 00656A40 of the same vector.
- 0085de40 ??0?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@std@@QAE@ABV01@@Z. Name already bound by landed 0085EAA0 (read). MAPCELLVEC (0085E3E0, 0085E440, 0085EBB0) binds this name too: any order.
- 0085e570 public: void __thiscall std::vector<class NThingMap::CMapwhoLevelInfo, class std::allocator<class NThingMap::CMapwhoLevelInfo>>::_M_fill_insert(class NThingMap::CMapwhoLevelInfo *, unsigned int, class NThingMap::CMapwhoLevelInfo const &). Name already bound by landed 0085E870 (read); QAE as the shared header emits it.
- 00c29580 ?_Ufill@?$vector@PAVCHeader@PKCHandleBasedMemoryPool@@V?$allocator@PAVCHeader@PKCHandleBasedMemoryPool@@@std@@@std@@IAEPAPAVCHeader@PKCHandleBasedMemoryPool@@PAPAV34@IABQAV34@@Z. Name already bound by 00C295B0, its only caller; landed 00C28E50 and 00C28FC0 are the same vector (read).
- 006fbe60 protected: void __thiscall std::vector<struct std::pair<class CCharString, float>, class std::allocator<struct std::pair<class CCharString, float>>>::_M_clear(void). Right at HEAD. Its wrong binder 00A55500 (pair<CCharString,long>) is respelled to float in the built kit B_STRONG_10, reserve and _M_clear both (read in its respell table): nothing left.
- 005c2a13 public: void __thiscall std::vector<class NInventory::CItem, class std::allocator<class NInventory::CItem>>::resize(unsigned int, class NInventory::CItem const &). Right at HEAD.
## Rows to edit (9; symbols, drafts and opt-ins: rows.tsv)
- 0040e130 (home): replace the __stdcall helper by _Deque_base<ETutorialCategory>::_M_destroy_nodes: text of landed 0048C820 (same 43 bytes) with C2DVector replaced by ETutorialCategory (engine/ETutorialCategory.h)
- 0040f470 (home): NOT in the list, claim it: this is ~_Deque_base of the same deque, not CBankFileAsyncData: text of landed 0048CAF0 with ETutorialCategory. Mode speed, as today
- 0046324a (home): explicit instantiation of the shared _M_clear (draft in src/, form of landed 00461EAF, same 14 bytes); strong -> pick-any
- 0059ab7c (home): name only: _Elem becomes CCountedPointer<NUISystem::CComponent> (engine/CCountedPointer.h as landed 0059AE54 includes it, NUISystem::CComponent forward declared); drop CUnprovenElement_0059ab7c. The constructor never touches the element, only its size 8
- 00656fab (home): explicit instantiation of the shared resize(n, x) (draft in src/, form of landed 005F9DF8 and 00517900); strong -> pick-any
- 0085de40 (home): explicit instantiation of the shared copy constructor (draft in src/, form of landed 00514350). If the element copy loop differs (CThingMapCell must count as non-POD), keep the present text and only replace the enum by NThingMap::CThingMapCell
- 0085e570 (home): explicit instantiation of the shared _M_fill_insert (draft in src/, the text of landed 0085E6C0 with the other element); strong -> pick-any
- 00c29580 (home): explicit instantiation from the shared libpk header (draft in src/, form of landed 00C28E50 _Xlen). If that header has no _Ufill, keep the present text and replace CUnprovenFillWord_00C29580 by PKCHandleBasedMemoryPool::CHeader*
- 005c2aa9: name only: its local vector lacks the allocator parameter; add `class _Alloc = allocator<_Tp>`. HDR_COUNTED lists this row as "compare first, likely no edit": if that kit runs first, do it there
## Settled, do not decide again
- Every row stands alone; a row that fails is dropped without touching the others.
- 0040E130 and 0040F470 together: 0040F470 is the only binder that spells 0040E130 wrong.
## Read or inferred, other groups
- Read: retail bytes, landed twins and binders. Inferred: the drafts give the bytes.

STATUS: READY TO TRY (compile the 5 drafts; the other 5 rows are text of a landed twin or name-only)
