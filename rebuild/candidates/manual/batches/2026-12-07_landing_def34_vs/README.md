# Landing DEF34 (2026-12-07): vs (vector<CComponent*> selves), vl (vector<long>(n,v,a)), hs2 (CTCHeroExperience::OnInitialActivate), hu (UpdateAbilitiesForAllStats)

Landing order vs, vl, hs2, hu (vl's pk reads through the line vs deletes; two of hu's moves need hs2's binder deletes).

| record | rows | kind |
|---|---|---|
| this (vs) | 0x005D82F3 `_Vector_base<NUISystem::CComponent*>(n,a)` and 0x005D85DE `vector<NUISystem::CComponent*>` copy ctor moved onto stlport/fable_containers.h; deletes the mis-bound `_Vector_base<long>` line at 0x005D82F3 | port / respell |
| `..._def34_vl` | 0x00512630 respelt `vector<long>(n,v,a)` on the shared header | respell |
| `..._def34_hs2` | 0x006D8B00 CTCHeroExperience::OnInitialActivate with the list `resize` declaration opt-in (`FABLE_RETAIL_STLP_LIST_RESIZE_DECL`) | port |
| `..._def34_hu` | 0x006D8AD0 CTCHeroExperience::UpdateAbilitiesForAllStats on CTCHeroExperience.h (`FABLE_RETAIL_CTCHEROEXPERIENCE_UPDATEALLSTATS`, add-only private declaration); deletes two made-up binder lines | port |

## Rulings
1. **R34-1 accepted (test-only):** the fable_containers.h block sits wholly inside an `#ifdef` nothing defines. Two landed tests still
   preprocess differently, because their own `abort()` macro expands `__LINE__` in the header below the block (2362 to 2367). Both tests
   pass with the new header, and the other 41,017 files are identical.
2. **R34-2 accepted (R-LINKORDER-1):** the vs `DEBT.tsv` line. The owner 0x005D82F3 is landed in this run and is the only landed carrier
   (census of 804 rows), and a VC7.1 3077 link in retail order keeps the owner's 52-byte /Os copy (`evidence/LINK.txt`). The same ruling
   covers pk's second vs finding: the NOADDR `allocate<CComponent*>` copy is reached only from the 51-byte debt copy. The kept owner copy
   inlines it and calls `operator new`, so nothing references it in the retail-order link, which matches retail having no address for it.
3. **R34-3 held:** 0x00D38F30 needs `_Vector_base(n,a)` out of line at 0x0050FA40, whose landed self is `_Vector_base<void*>`. The only
   evidence for `long` is one script row's model, so no rename on that. DEF35 searches the three PDB name sets and the FableWin publics
   for both instances. The decl-only opt-in is granted together with a PDB-proven name. If retail folded several instances at 0x0050FA40,
   that evidence comes back as a ruling, not as a second spelling.

## Coordinator checks
Header bases unchanged since the agent's worktree (14ba88f39c). T3 retired by these ports (`T3_CLOSED.tsv`): nf345 0x005D85DE (vs; the
identity pair with 0x00514160 is resolved by the respell), nf378 0x006D8B00 (hs2), nf309 0x006D8170 / 0x006D83B0 (hu). nf386's list drops
0x006D8B00. The coordinator relabelled the catalog names of 0x005D85DE and 0x00512630 (`RELABEL_coordinator.tsv`). land_check pre PASS
x4; land 2 + 1 + 1 + 1, 0 held. pk 0 NEQ on vl / hs2 / hu. vs pk lists the two findings under ruling 2 (`UNEXPECTED_pk.txt`), and its
witness ran alone. That witness derived one `add` line binding the base-ctor call to 0x005D82F3's own self, retail's call target and not a
second spelling. The line was applied (`DERIVED_TABLE_CHANGES_applied.tsv`). Tracker shows exactly the 7 expected moves before and after
it: 0x005D82F3 / 0x005D85DE to agree_std, five to agree_pdb. agree_pdb is now 33,729.

## Open (`PRIORITY def35`)
- 0x00D38F30 (R34-3).
- 0x0056FC5D CTCInventoryExperience::GlobalUpdate (HELD plan).
- 0x005F3BCF onto the shared headers (drops the made-up `??0CLongFillVector` line at 0x00512630).
- Campaign runs 4-5 (0x0047E07F; 0x0056BE00 / 0x00625ED0).
- The CWorld rows wait for the BEH lane.
