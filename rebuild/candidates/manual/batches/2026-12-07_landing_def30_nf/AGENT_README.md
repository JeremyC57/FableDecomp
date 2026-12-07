# runs/nf (DEF30, BRIEF_DEF30 scope 1): the landing def29_su NAME_FIXES respells, as ports onto the shared headers (5 rows)

Worktree wt_DEF30. Each HEAD row was a row-local model (`struct T`, `struct CCPtr`, a free __fastcall, `std::list_T_0053c965`, `struct List`),
so each respell is a port onto the shared header, not an in-place rename. No header change (no HEADERS/ dir).

| row | new self | was | header / opt-ins |
|---|---|---|---|
| 0x0053E8B0 (7 B) | ?GetActions@CMenuEntry@NUISystem@@UAEPAV?$list@..CAction..@std@@XZ (Ego_r ui_menu_entry.obj 35 + FableWin) | ?Get@T@@QAEHXZ (vfunc_154) | engine/NUISystem_CMenuEntry.h ACTIONPARAMS + ACTIONLISTS + GETACTIONS (landing def29_rs) |
| 0x00535FBE (38 B) | ?ShareData@?$CCountedPointer@VCListArrow@NUISystem@@@@QAEXPAVCListArrow@NUISystem@@PAVCCPPointerInfo@@@Z (FableWin + Ego_r ui_list.obj 48; already bound here, witness 0x0053B91E) | ?ShareData@CCPtr@@QAEXPAXPAJ@Z | engine/CCountedPointer.h RELEASEDATA, as landed 0x0042920A |
| 0x0053C94A (27 B) | ??0?$_List_base@U?$pair@JJ@std@@..@QAE@ABV?$allocator@U?$pair@JJ@std@@@1@@Z (already bound here, witness 0x0053CB20) | ?List_Sentinel_Init@@YIPAPAXPAPAXPAX1@Z | stlport/fable_containers.h STLP_LIST, as landed 0x0042AB58 |
| 0x0053C965 (23 B) | ??1?$_List_base@U?$pair@JJ@std@@..@QAE@XZ | ??1list_T_0053c965@std@@QAE@XZ | + STLP_LIST_CLEAR_OUTOFLINE, as landed 0x0042AB73 |
| 0x0053C8A9 (39 B) | ?clear@?$_List_base@U?$pair@JJ@std@@..@QAEXXZ | ?Clear@List@@QAEXXZ (catalog StdList_Clear_0053c8a9) | STLP_LIST, as landed 0x0042A141 |

- Identity of the pair<long,long> list: CList::SaveState 0x0053852B calls 0x0053C94A (its local CListState::Structure), 0x0053CA7B (insert),
  0x0053CB20 (the copy constructor, the return) and 0x0053C965 (the local's destructor); the 0x10-byte node is next / prev / two longs.
  0x0053C8A9's only caller is 0x0053C965 (rel32 census), so it is the same instance's clear (the NF239 pair 0x0042A141 / 0x0042AB1C).
  UNITS.tsv: 0x0053C8A9 + 0x0053C965 land together (the clear binding is witnessed by 0x0053C965).
- Grades (evidence/): strict headers + strict leaf MATCH PASS x1 (0x0053E8B0), RELOCATION_MATCH PASS x4; HEAD strict LEAF_MISMATCH x4 /
  STANDIN_LEAF x1. Two STANDIN_LEAF warnings (0x0053C94A / 0x0053C965) are the catalog stand-in names (List_Sentinel_Init, list<T_0053c965>::~list):
  relabel.tsv fixes them. HEAD's standalone tests are kept (PASS).
- pk_all v HEAD: 0 NEQ on all five, no gained copy. vtgate: no vftable in any object. ppcheck same x5.
- relsym: one UNDEF, the new clear spelling from 0x0053C965 = the TABLE_CHANGES add (0x0053C8A9, witness 0x0053C965); nothing else.
- relabel.tsv: 5 catalog names (vfunc_154, CCountedPointer<CAction>::ShareData, List_Sentinel_Init, list<T_0053c965>::~list, StdList_Clear_0053c8a9).
- EXPECTED_MOVES (gen/trkruns.sh: relabel + SELF_SYMBOLS + TABLE_CHANGES applied, run sources swapped in): 3 moves. 0x0053C94A / 0x0053C965
  stay split_unknown: HEAD's SaveState 0x0053852B binds the made-up struct-allocator `list<pair<long,long>,struct allocator>` spellings at both
  (run ss deletes them), and 0x006DB7E0 binds the made-up `??1CPickupList@@QAE@XZ` at 0x0053C965 (NAME_FIXES.tsv: CPickupList is
  NUISystem::CListState, the SaveState slot 159 return type).
- land_check pre: screen OK; stops at the claim check (the coordinator adds the DEF30 claim line); lcrest (holds / results / stale + HEAD grade) PASS.
- Catalog flags; no FLAGS.tsv.
- Slot 154: no derived slot line applies. The only landed source defining FABLE_RETAIL_CMENUENTRY_GETACTIONS is CList::RestoreState
  0x00536C64, which does not emit the CMenuEntry vftable; the vftable emitters (the CMenuEntry(long) TU rows) do not declare slot 154.
- The two STANDIN_LEAF warnings are expected to clear with relabel.tsv (catalog labels); expected, not measured by a relabelled grade.
- Callers of 0x0053C94A / 0x0053C965 (rel32 census): 0x0053852B (SaveState, run ss), 0x0053CA1A / 0x0053CA25 and 0x0053CAD9 / 0x0053CAE3 (two
  unlisted list<pair<long,long> > functions, no manifest row), 0x0056FDB8 / 0x006DB846 (the CPickupList models, NAME_FIXES). No landed source
  spells List_Sentinel_Init / list_T_0053c965 / CCPtr::ShareData as a binder of these addresses (reloc_bindings + text grep).
