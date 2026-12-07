# runs/ss (DEF30, BRIEF_DEF30 scope 2): NUISystem::CList::SaveState 0x0053852B port under R29-2 (1 row; land after run nf; READY pending R30-1)

DEF29's held run ss (landing def29_su `held_ss/`), with one change: `#pragma optimize("s", on)` moves from before the includes to after
them. Same body, same TABLE_CHANGES (5 deletes + 3 adds, re-checked against the current reloc_bindings: each delete's line is present at
its target, no add is bound yet), same self ?SaveState@CList@NUISystem@@UAE?AUCListState@2@XZ (Ego_r + FableWin).

- **R29-2: proposed resolution (RULINGS_NEEDED R30-1), no waiver needed:** with the pragma after the includes the header's non-template inline members compile at the file's
  /O2, and the three gained `std::_List_iterator_base` pick-any copies equal retail: `_M_incr` 0x0041C7A0 7 v 7, `_M_decr` 0x0041C7B0 8 v 8
  (edx form, the R29-2 finding), `operator!=` 0x0041C7C0 22 v 22 (was 18 v 22 under the NF532-4 waiver). pk_all v HEAD (evidence/PK.txt,
  pk_new_0053852b.tsv): **0 NEQ**; 13 copies at table addresses, all EQ (??2 0x00405C10, ??0_List_iterator_base 0x0041C780, the three
  above, and the list<pair<long,long> > members 0x0053C8A9 / 0x0053C94A / 0x0053C965 / 0x0053C9F1 / 0x0053CA7B (leaf-referenced) /
  0x0053CAA0 / 0x0053CB02 / 0x0053CB20); HEAD's object had the leaf-referenced insert NEQ 48 v 37. No symeq waiver is needed.
  The leaf is unchanged by the move (cmpfn 50 v 50, one ds: normalizer blank). 355 landed rows already place the size pragma after
  an include.
- Grades: strict headers + leaf RELOCATION_MATCH PASS; 2 RELOC_NAME warnings = the catalog stand-in labels of 0x0053C94A / 0x0053C965,
  which run nf relabels (so land nf first). HEAD strict: HEADER_POLICY. HEAD's test kept (PASS).
- relsym 0 problems; no vftable (vtgate). ppcheck same.
- Census (evidence/CENSUS.txt): DEF29's compiled census re-cited; the rows it covered are unchanged since.
- EXPECTED_MOVES (gen/trkruns.sh after nf + ss, measured against the after-nf tracker): 2 moves (0x0053C94A split_unknown -> agree_std,
  0x0053CB20 split_fixable -> agree_pdb). 0x0053C965 stays split_unknown: 0x006DB7E0 binds the made-up ??1CPickupList@@QAE@XZ there
  (NAME_FIXES.tsv).
- land_check pre: stops at the claim check (coordinator); lcrest PASS. Catalog flags; no relabel (nf carries the labels).
