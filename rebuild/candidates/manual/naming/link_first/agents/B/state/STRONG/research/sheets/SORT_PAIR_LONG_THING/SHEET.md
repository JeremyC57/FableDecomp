# SORT_PAIR_LONG_THING (006a3f20 and the seven STLport helpers under it)
## Names
- The sort of CVectorMap<long, CIntelligentPointer<CThing>, CKeyPairCompareLess<...> >: 006a3f20 sort, 006a3d30 __final_insertion_sort, 006a3b90 __insertion_sort, 006a3440 __unguarded_partition, 006a3830 __linear_insert, 006a2dc0 __unguarded_linear_insert, 006a2eb0 __copy_backward, 006a2d40 iter_swap. Full spellings: rows.tsv.
- Sources: element and comparator from the landed rows 006a3e00 (__introsort_loop), 006a32b0, 006a3520, 006a38c0 of the same sort and from the caller 00814260 (read). The PDBs have no STLport names. The spellings of 006a3f20, 006a3440 and 006a2dc0 are already bound by 00814260, 006a3e00 and 006a32b0; the other five are built after landed sibling instantiations (inferred).
- Each address has its own body and its own caller, so no twin is open.
## Rows to edit (drafts/<addr>.cpp, 8 files, never compiled)
- 006a3f20: shared headers, form of landed 008298f0; pointer opt-ins of landed 006a3e00.
- 006a3d30: shared header body, form of landed 00a418f0.
- 006a3b90 006a3440 006a3830 006a2dc0 006a2eb0 006a2d40: body text kept; the global `pair` moves into namespace std, the comparator becomes the class template, the function becomes a std template with an explicit instantiation (so the home is pick-any).
## Settled
- 006a3440 does not take FABLE_RETAIL_STLP_SORT_INTERNALS: that text expands iter_swap in place, retail calls 006a2d40.
- 006a3f20 and 006a3e00 differ in build flags (default v /Gr); the drafts write __fastcall, as 008298f0 does.
- If 006a3f20 or 006a3d30 moves with the shared headers, keep the old body and make only its types and names std templates, as the other six.
## Callers
- 006a2540: sheet GETSUBDEF_CCARRYINGDEF_006a2540 gives it the right name. Order is free; the line SortCarrySlots goes with that kit.
- 006a3f80 and 006a3fa0 are held by A. They are CVectorMap<long, CIntelligentPointer<CThing>, ...>::Sort and ::Update (FableWin.pdb has both; same text as landed 00829950 and 00829970). Their two lines at 006a3f20 stay until A has changed them. Please send A these two names.
- 00814260 006a3e00 006a32b0: right already.
## Can wait
- 006a3da0 `CVectorMap_Things::Add` is CVectorMap<...>::Add of the same class (calls push_back 006a3cd0 by a stand-in name).
- No claim lines exist for the eight rows. Tests hold a copy of the row text: respell them with the rows.

STATUS: READY TO TRY (compile the 8 drafts; 006a3f20 and 006a3d30 change to shared headers, the rest keep their text)
