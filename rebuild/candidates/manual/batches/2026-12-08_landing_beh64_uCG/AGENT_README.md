# BEH64 run uCG (land_scripted): the CarryingGoodsStand class unit, ctor onto NCreatureMode / CModeStandBase.h (2 rows; unblocks nCG 0x00742710)
| row | old self (made-up) | new self (PDB) | sets |
|---|---|---|---|
| 0x0073FCE0 | ??0CModeCarryingGoodsStand@@QAE@PAVCThing@@@Z (global, CThing*, stand-in base CBase_00861e00; descriptive line) | ??0CModeCarryingGoodsStand@NCreatureMode@@QAE@AAVCThing@@@Z | Ego_r 0x00526AD0 + FableWin 0x01DD6440 |
| 0x0073FD80 | ?CModeCarryingGoodsStand_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z (free stand-in) | ??_GCModeCarryingGoodsStand@NCreatureMode@@UAEPAXI@Z (slot 0 of 0x01267AE8) | one PDB set (Ego_d); FableWin has ??_E / ??1 |
- 0x0073FCE0: the CModeBully 0x0073F650 modeunits form (class in NCreatureMode on the shared CModeStandBase.h + CAnimFilterOfGroup.h inline ctor), with the typed
  CModeBase view (CMODEBASE_VIRTUALS + CMODESTANDBASE_PASS22_VTABLE / ACTIVATE / DEACTIVATE, the SummonerSummon 0x008CC0B0 prelude) so the emitted
  ??_7CModeCarryingGoodsStand@NCreatureMode@@6B@ is 12 / 12 slots OK against 0x01267AE8 (the flat view put GetAnimFilter in slot 2, as HEAD's sibling 0x0073FC10).
  RTTI: GoodsStand's direct base is CModeStandBase (not CModeCarryingStandBase, unlike PlateStand).
- 0x0073FD80: the thin NF467 ctor-owned form (includes the ctor row; the uPA 0x008FEA25 precedent). Graded on a shadow root holding this run's ctor source
  (tools/mkshadow.py + gsubfr.sh), exactly what the tree holds once the run lands.
- TABLE_CHANGES (1): the ??_7 respell, R58-3 census in evidence/CENSUS_vftables.txt (only 0x0073FCE0 and its includer 0x0073FD80 emit either spelling).
- descriptive_names.tsv: delete the 0x0073FCE0 line (DESCRIPTIVE_REMOVE.tsv); the new self is a two-PDB name.
- Catalog relabels (relabel.tsv): 0x0073FCE0, 0x0073FD80 (`scalar deleting destructor').
- The ctor's other binder 0x00848730 is run u8G (held for a ruling: RULINGS_NEEDED.tsv). Without u8G, 0x0073FCE0 is split_fixable (self PDB, binder made-up).
- DERIVED_TABLE_CHANGES_proposed.tsv: GetType / GetAnimFilter slot lines (witness 0073fce0), slotscreen ok 2 / 2; the ??_E line is not proposed.
## Gates
- vland --recheck-landed strict headers + strict leaf (shadow root, catalog relabel in the oracle; logs/vland_s3.log): RELOCATION_MATCH + PASS 2 / 2. One WARN:
  RELOC_NAME ??1CAnimFilterOfGroup@@UAE@XZ -> 0x00739DB0, whose catalog label / self is the stand-in CAnimFilterNamed_00739db0 (T3 nf303); the binding line
  (witness 0x008C37C0) already names the PDB spelling. Not shown at HEAD (no HEAD source graded for it): unlogged claim.
- pk_all (worktree PK_post.tsv; main HEAD bindings logs/pk_main.txt): EQ 7 / NEQ 0 / NOADDR 6 on both objects.
- vtgate2 (logs/vtgate2.txt): ??_7CModeCarryingGoodsStand@NCreatureMode@@6B@ 12 / 12 OK (slot 0 ??_G bytes EQ 40); ??_7CAnimFilterOfGroup@@6B@ OK. One BAD:
  ??_7CAnimFilterBase@@6B@ slot 2 ??_ECAnimFilterBase (the shared inline-ctor shape): symeq-identical to HEAD's landed 0x0073FC10 object (2bac4ed7ec7e), as
  every modeunits sibling emits it.
- Tracker (trksim2, uCG alone): 0x0073FCE0 agree_descriptive -> split_fixable, 0x0073FD80 agree_unverified -> agree_pdb, 0x01267AE8 agree_std -> agree_pdb.
  With u8G (work/uCG8): 0x0073FCE0 -> agree_pdb (3 moves).
- Witness (witsim, uCG + u8G): 3 / 3 RELOCATION_MATCH, 0 rows miss a pair; 2 slot lines derived (proposed).
- land_check pre (no-claim copy): PASS.
- Not run: wsweep / evidence/LINK_R52.txt (context). The new-row witness sims printed NOPRECHECK for the new rows (no precheck entry in the shadow): the new rows were not witnessed.
