# LISTCLEAR_1: list<T>::clear homes whose callers are already right (self change only), their four destructor twins, and one list constructor call
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00441140 public: void __thiscall std::_List_base<class CCountedPointer<class NPlayerGui::CDrawQuestInfo::CQuestInfoElement>, class std::allocator<class CCountedPointer<class NPlayerGui::CDrawQuestInfo::CQuestInfoElement>>>::clear(void). T: landed ~CDrawQuestInfo 00443D70 binds this name on its member list (read). The body is the clear of list<CCountedPointer<T>> with the count block released in line, as landed 006C2C00.
- 00442330 ??1?$_List_base@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@QAE@XZ. Unreferenced in retail (read); lower twin over the clear = ~_List_base by the LF21 rule.
- 00443290 ??1?$list@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@QAE@XZ. Unreferenced; higher twin = ~list by the same rule (landed pair 00743250 / 00743B10).
- 0073e6a0 public: void __thiscall std::_List_base<class CCountedPointer<class CTCCreatureModeManager::CModeBase>, class std::allocator<class CCountedPointer<class CTCCreatureModeManager::CModeBase>>>::clear(void). T: landed CTCCreatureModeManager rows 0073AE70 0073AEA0 0073B0D0 bind it on PModes (read).
- 00742260 ??1?$_List_base@V?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@V?$allocator@V?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@std@@@std@@QAE@XZ. Unreferenced in retail (read); lower twin over the clear = ~_List_base by the LF21 rule.
- 00743220 ??1?$list@V?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@V?$allocator@V?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@std@@@std@@QAE@XZ. Unreferenced; higher twin = ~list by the same rule (landed pair 00743250 / 00743B10).
- 00592ba7 public: void __thiscall std::_List_base<class NUISystem::CEditBox *, class std::allocator<class NUISystem::CEditBox *>>::clear(void). Callers 00587847 00587A41 (CTCInventory::EditBoxes) and landed ~_List_base 005931F5 already use the name (read).
- 005f8b7d public: void __thiscall std::_List_base<class CWideString, class std::allocator<class CWideString>>::clear(void). Only caller: landed ~_List_base<CWideString> 005F900A (read).
- 00a20e10 public: void __thiscall std::_List_base<class CWall, class std::allocator<class CWall>>::clear(void). Only caller: landed CSBCCorridor::Process 00A880C0 on Walls (read).
- 0042ab01 ??0?$_List_base@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAE@ABV?$allocator@PAVCActionParam@NUISystem@@@1@@Z. Right at HEAD, no edit. Only binder 005953E2 uses the list spelling: retail expands list(const allocator&) and calls the base constructor.
## Rows to edit (10; symbols, drafts and opt-ins: rows.tsv)
- 00441140 (home): explicit instantiation of the shared _List_base<T>::clear (draft in src/); strong -> pick-any
- 00442330 (home): explicit instantiation of the shared ~_List_base, clear declared only (draft in src/); strong -> pick-any
- 00443290 (home): explicit instantiation of the shared ~list, clear declared only (base destructor expanded) (draft in src/); strong -> pick-any
- 0073e6a0 (home): explicit instantiation of the shared _List_base<T>::clear (draft in src/); strong -> pick-any
- 00742260 (home): explicit instantiation of the shared ~_List_base, clear declared only (draft in src/); strong -> pick-any
- 00743220 (home): explicit instantiation of the shared ~list, clear declared only (base destructor expanded) (draft in src/); strong -> pick-any
- 00592ba7 (home): explicit instantiation in size mode (draft in src/, form of landed 0053C8A9); strong -> pick-any
- 005f8b7d (home): explicit instantiation in size mode (draft in src/); ~CWideString 0099B510 must stay a call (fable_string.h declares it when FABLE_RETAIL_CWIDESTRING is set); strong -> pick-any
- 00a20e10 (home): explicit instantiation in speed mode (draft in src/); strong -> pick-any
- 005953e2: local model only: add `template <class T, class A> class _List_base { public: void* _M_node; _List_base(const A& a); };` and make `list` derive from it with `explicit list(const A& a = A()) : _List_base<T, A>(a) {}`; the call then names the base constructor. No other change
## Settled, do not decide again
- Pick-any instantiations of a shared template: outside rule 3.
- The four twins have no caller in retail; their names are descriptive.
## Read or inferred, other groups
- The two CCountedPointer families are independent of the rest; each of the five parts of this sheet can be dropped without the others.
- The drafts take their include lists from the landed callers (00443D70, 0073AE70); if an include makes the object emit other copies, compare them like any other.
- Rows of other sheets: none is edited. 00587847 and 00587A41 are binders of 004855A3 in SR22's list and are not touched here.

STATUS: READY TO TRY (compile the nine home drafts and 005953E2)
