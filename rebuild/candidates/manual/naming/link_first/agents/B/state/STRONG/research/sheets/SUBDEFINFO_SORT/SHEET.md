# SUBDEFINFO_SORT: the std::sort chain of CVectorMap<unsigned long, CDefClassBase::CSubDefInfo>

## Names
- 009b84c0 ??$sort@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@std@@YIXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@0V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@Z. Sources: landed 009b00d0 binds sort under this name; landed 009b7dd0 and 009b5670 fix the element; FableWin has the CVectorMap instance. 009b6830, 009b2cb0 and 009b8970 are not in the 586 list: claim them.
- 009b6830 ??$__final_insertion_sort@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@std@@YIXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@0V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@Z. Sources: landed 009b00d0 binds sort under this name; landed 009b7dd0 and 009b5670 fix the element; FableWin has the CVectorMap instance. 009b6830, 009b2cb0 and 009b8970 are not in the 586 list: claim them.
- 009b2cb0 ??$__unguarded_insertion_sort_aux@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@U12@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@std@@YIXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@00V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@Z. Sources: landed 009b00d0 binds sort under this name; landed 009b7dd0 and 009b5670 fix the element; FableWin has the CVectorMap instance. 009b6830, 009b2cb0 and 009b8970 are not in the 586 list: claim them.
- 009b8970 ?Sort@?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@QAEXXZ. Sources: landed 009b00d0 binds sort under this name; landed 009b7dd0 and 009b5670 fix the element; FableWin has the CVectorMap instance. 009b6830, 009b2cb0 and 009b8970 are not in the 586 list: claim them.

## Rows to edit (5; symbols and opt-ins: rows.tsv)
- 009b84c0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SUBDEFINFO_SORT/src/009b84c0.cpp): explicit instantiation of the shared sort with __final_insertion_sort called out of line (form of landed 004495d0 and of SORT_MORPHENTRY's 0081e030); new self.
- 009b6830 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SUBDEFINFO_SORT/src/009b6830.cpp): explicit instantiation of the shared __final_insertion_sort; new self.
- 009b2cb0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SUBDEFINFO_SORT/src/009b2cb0.cpp): explicit instantiation of the shared __unguarded_insertion_sort_aux (form of landed 004dfd60); new self.
- 009b8970 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SUBDEFINFO_SORT/src/009b8970.cpp): CVectorMap<..>::Sort of the shared header (form of landed 004cd650); new self.
- 009b0200 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SUBDEFINFO_SORT/src/009b0200.cpp): names only: the local pair, comparator and SortSubDefInfos become std::pair, CKeyPairCompareLess and a declared std::sort over CDefClassBase::CSubDefInfo; the packed class model stays.

## Settled: do not decide again
- 009b2cb0 expands __unguarded_linear_insert; the shared body does too in landed 004dfd60 (size) and in SORT_MORPHENTRY's draft. If it calls 009b1a30 instead, keep the row's own two templates and only replace SValue8 by CDefClassBase::CSubDefInfo.
- desc lines for the three std:: names: one-source:caller-binding.
- All homes become pick-any (shared templates, rule 3).

## Read or inferred
- Read: sources, header arms, PDB names.
- Inferred: byte equality of the shared bodies for this element.

STATUS: READY TO TRY (compile the four homes; 009b0200 is a respell)
