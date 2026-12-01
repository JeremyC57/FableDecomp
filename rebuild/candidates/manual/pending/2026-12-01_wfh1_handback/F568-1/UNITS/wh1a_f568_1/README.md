# Unit wh1a_f568_1 = F568-1 (wfh1 header-port agent WH1A; HEAD 53ae959c97, tracker base g2/post_trk/trk/after.json)

## STATUS: HELD on ruling RWH1A-1 (.drectve). Gates NOT run (listed so nothing reads as passed)
- **Hold:** the new object gains four compiler-emitted `/alternatename` lines,
  `??$ResetBlockPercentageChance@V<T>@@@CTCCombat@@QAEXXZ=?ResetBlockPercentageChance@CTCCombat@@QAEXXZ` (T = the four AttackDefs).
  NF531-1 allows a gained line only when nothing in the table or rebuild/src defines or binds its right-hand side. Here the right-hand side
  is this row's own new self, a PDB name (Ego_r + FableWin). Condition 2 is NOT met, so this needs a ruling (RULINGS_NEEDED.tsv, RWH1A-1).
- **Not run (none depends on the ruling; run them when the ruling allows the unit):** tracker dry run (so there is no EXPECTED_MOVES.tsv;
  the expected moves are in evidence/EXPECT.txt and below, stated, not measured), includer objeq sample, name_gate HEAD v new, land_check pre.
- **T3:** nf308 line 1130 (`0x00739360`, column 3 names binder 0x00734320) holds the row at landing; `--release-t3` cannot release it
  (column 2 is not the row). The coordinator closes it with the unit (T3_CLOSED.tsv).

## Row
- **0x00734320 -> `?ResetBlockPercentageChance@CTCCombat@@QAEXXZ`** (Ego_r 0x0074B8B0 / FableWin 0x02503EC0, both name sets checked by grep).
  - Was the made-up free `?Dest_val_allocator@@YIXPAX@Z` (catalog `_global::Dtor_ResetBlockPercentageChance_CCoBase_00734320`) on `void*`,
    calling four extern "C" `__fastcall` stubs `@sub_A_00739030@4 / @sub_B_00739140@4 / @sub_C_00739250@4 / @sub_D@4`.
  - Body: `ResetBlockPercentageChance<T>()` x4 (Unarmed, LightWeapon, HeavyWeapon, ProjectileWeapon) on engine/CTCCombat.h's retail branch;
    the four AttackDef classes are forward-declared (elaborated `class`, mangling `V`). Strict vland raises no SHARED_HEADER warning.
  - Callees = the landed selves of 0x00739030 / 0x00739140 / 0x00739250 / 0x00739360 (already the PDB template spellings).
  - The four template rows are NOT edited (they keep their row-local CTCCombat with only the member template; closed, not ported).
  - Test: the HEAD test is a self-contained model of the old free stand-in. The new `tests/00734320_test.cpp` is a self-contained model of the
    member + member template, same PASS string `DESTVAL_OK` (catalog PassPattern unchanged). vland behaviour PASS both modes.
  - Catalog: module `_global` -> CTCCombat, name ResetBlockPercentageChance (relabel.tsv, CATALOG.tsv).

## Header (HEADERS/, HEADERS_wh1a_f568_1.diff; add-only, new opt-in, started from the repo copy at 53ae959c97)
- engine/CTCCombat.h `FABLE_RETAIL_CTCCOMBAT_RESETBLOCKPERCENTAGECHANCE`, right after HP38's FABLE_RETAIL_CTCCOMBAT_FRAMEUPDATE block:
  `public: void ResetBlockPercentageChance(); template<class T> void ResetBlockPercentageChance();` Declarations only, no layout change.
  The macro name existed nowhere before (grep of rebuild/ and tools/).
- pin_asserts: 0 to pin (all 32 asserts in CTCCombat.h are FABLE_STATIC_ASSERT_AT); the file is unchanged by pin_asserts.py.
- Includers (evidence/includers/CTCCombat.txt): closure 80 rows. equiv_check (evidence/equiv): real tree 0 / 80 differ; token tree 80 / 80 flag.
- Header base sha1 at the run: evidence/header_base_sha1.txt.

## Gates run (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed, overlay on the new side only): non-strict and strict, HEAD and new: RELOCATION_MATCH PASS,
  0 WARN each. Graded symbol HEAD `?Dest_val_allocator@@YIXPAX@Z`, new `?ResetBlockPercentageChance@CTCCombat@@QAEXXZ`.
- **objects** (obj/): leaf raw-equal 30 / 30 (masked equal too); new `// Leaf:` is a defined symbol of the new object; no ??_7/??_G/??_E/??_R
  either side. Defined diff: self only. Undefined diff: the four stub spellings -> the four PDB template spellings.
- **.drectve: DIFF** (drectve/drectve.txt): + four /alternatename lines (above). For reference, three of the four HEAD template objects
  (0x00739030 / 0x00739140 / 0x00739250) already carry one compiler-emitted /alternatename each (`??$QuerySubDefBoundary@V<T>...=?QuerySubDefBoundary@@...`),
  each for a function-template instance the TU references but does not define (QuerySubDefBoundary<T> is unresolved there); 0x00739360
  references no undefined template instance and carries none. So VC7.1 emits the line for a referenced, undefined template instance.
- **pk** (obj/pk/; repo pk_all --leaf --tsv --merge-anon --fold-eg): no copies, no NEQ either side; `# leaf` names the self.
- **layout:** not applicable: HEAD has no row-local model (`void*` self), so no model-for-header swap; the header gains declarations only.
- **callee pairs** (callee/pairs.txt): differential = the four stub -> PDB respells at the same offsets / targets; absolute = each new symbol is
  its target's self in the tracker base. vland reloc_identity silent.
- **definer link** (link/; EXPECT stated in evidence/EXPECT.txt before the run): set = the four template rows (HEAD, no overlay) + unit object.
  Duplicates HEAD 0 -> new 0, added 0. Control (+ a planted second copy of the new object): added exactly 1,
  `?ResetBlockPercentageChance@CTCCombat@@QAEXXZ`, as stated. Map (link/map_new_ResetBlock.txt): each of the four instance symbols has one
  definer (its template row's object) and binds there; the self binds to 00734320.obj. So with the template rows linked the alternatename
  lines never fire.
- **self-binder census** (census/): retail has 0 call / jmp sites and 0 absolute references to 0x00734320 (callsites.py, xref.py); no table
  line has target 00734320; no landed source names the old self outside this row and its test. The census's eight hits for
  `ResetBlockPercentageChance()` are the four template rows' member-template definitions and their tests (no non-template use); the
  definer link shows one definer of the non-template symbol (00734320.obj) and 0 duplicates.
- **table** (TABLE_CHANGES.tsv): 4 replace (the stub lines -> the PDB template spellings, same target, witness 00734320). The PDB pairs were
  not tabled under another witness (grep: 0 lines mention ResetBlockPercentageChance). apply_table --dry: replace 4, misses 0, multi-target 21 = 21.
- **old-spelling census** (census/old_spellings_text.txt): `Dest_val_allocator`, `sub_A_00739030`, `sub_B_00739140`, `sub_C_00739250`,
  `sub_D` appear only in this row's HEAD source and HEAD test. The table's `@sub_A/B/C@4` lines (witness 00456dc0) are other symbols.
- **hash-keyed lists** (hashlists.txt): 0 lines in datum_witnesses / einit_anchors / einit_thunks by address or by the HEAD row_sha1.

## Expected tracker moves (stated, NOT measured; the dry run is not run)
00734320 agree_unverified -> agree_pdb; 00739030 / 00739140 / 00739250 / 00739360 split_fixable -> agree_pdb (n_spellings 2 -> 1). agree_pdb +5.

## Locks
00734320 taken by WH1A with the marker absent (LOCKS.txt), released at hand-back. orig/ cmp-equal to the repo at hand-back.
