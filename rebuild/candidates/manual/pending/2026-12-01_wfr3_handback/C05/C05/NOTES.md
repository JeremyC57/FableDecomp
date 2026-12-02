# C05 (wfr3 closure pool, porter W3C05): notes

## Result
- 36 units probed: **5 ported**, 23 header_lane, 8 held, 0 not_naming (VERDICTS.tsv, one reason each).
- One land_scripted run dir: `batches/C05/`, 5 rows: 006c04b0 (u11), 0077cde0 (u21), 007f50b0 (u34), 008a99f0 (u13), 0121ef30 (u8).
- Tracker dry run (same tree, base then new in one session, REPO_STABLE stamps equal; the batch applied through apply_tables and the
  relabel; no descriptive line): **7 SPLIT_CLOSED, exactly the 7 lines of EXPECTED_MOVES.tsv, 0 new splits, 0 narrowings**.
  agree_pdb 32880 -> 32886 (+6), agree_unverified +1, split_fixable -6, split_unknown -1 (evidence/trkdiff_C05.txt, trk_counts.txt).
  - Closures: the pool targets 0x006C0330, 0x0077CCA0, 0x007F53A0, 0x006A2520 and 0x009E5200; the binder self 0x006C04B0
    (-> ?IncrementDressLevel@CTCBuyableHouse@@QAEXXZ); and the datum 0x013BADB4 (two tabled spellings -> one: agree_unverified).
  - History: a first run carried a DESCRIPTIVE.tsv registration of g_DoorTypeSymbolMap (0x013BADB4 -> agree_descriptive). That
    registration is now a proposal only (RULINGS_NEEDED C05-1; proposals/), so DESCRIPTIVE.tsv is header-only. EXPECTED_MOVES.tsv was
    rewritten before the final run (evidence/expected_written_before_run.txt keeps both statements). A middle run showed 4 CHANGED
    lines on untouched addresses, from repo drift (a landing between base and new). The final run took base and new from the same
    tree.
- Stale-pool check: every unit's stand-in spelling is still tabled in the live reloc_bindings.tsv (no not_naming unit).

## Routes
- **u11 (0x006C04B0):** the free stand-in `CTCBuyableHouse_IncrementDressLevel(CTCBuyableHouse*)` and its `CTCBuyableHouse_Methods::SetDressLevel(int)`
  become the member CTCBuyableHouse::IncrementDressLevel on engine/CTCBuyableHouse.h (FRAMEUPDATE: SetupDressingAtLevel and the private
  members; RECEIVEDCONFIRMATION: the IncrementDressLevel declaration). The self takes its PDB spelling. The HEAD test called the free
  function (LINK_FAIL on probe 1), so the row carries an edited test, tests/006c04b0_test.cpp (raw buffer; private members read by offset).
- **u13 (0x008A99F0):** the stand-in `CarryingMethods : CTCBase` gives way to engine/CTCCarrying.h (SETBYPASSFILTER). The header needs the
  shared ETCInterfaceType, so the row's local `enum ETCInterfaceType { }` becomes engine/ETCInterfaceType.h. The row-local inline helper
  GetCarrying renames with its return type (pick-any, NOADDR, no other definer: T3 nf423's "check no other definer").
- **u21 (0x0077CDE0):** the row's include of engine/CTCHighlightItem.h moves to the retail branch (FABLE_RETAIL_CTCHIGHLIGHTITEM). The
  derived stand-in calls the protected DoStopRunning. The self stays the stand-in (no NTCMessages::CMessageBase header).
- **u34 (0x007F50B0):** R522-7 rename in the row-local CTCSoundAtmosphere (no engine header): `virtual void OnInitialActivate()` replaces
  the opaque `void* __vfptr` word. sizeof and every offset stay (laymove SAME_OFFSET). There is no ctor, so no vftable is emitted, and the
  qualified base call stays a direct call. DEBT line.
- **u8 (0x0121EF30):** the stand-in `CStatic_009e5200` gives way to engine/CSymbolMap.h. The global is `CSymbolMap g_DoorTypeSymbolMap`,
  the type and descriptive name the landed reader 0x0077F510 gives 0x013BADB4. Ego_r.pdb calls it `anonymous namespace'::DoorTypeSymbolMap,
  whose hash is TU-path dependent. Its registration is a proposal, not part of the batch (RULINGS_NEEDED C05-1). The landed thunk row
  0x01229B20 still names the datum g_AutoTinyThunkObject_013badb4 in its source (a third spelling, untabled). The catalog name follows (relabel.tsv). sizeof 1 -> 0x24 is the
  stub-to-header move; the header asserts 0x24, and the next bound datum is at 0x013BADD8 = 0x013BADB4 + 0x24 (retail-proven).
- No header was edited.

## Gates (batches/C05/evidence)
- **vland --recheck-landed, HEAD and new:** all 5 rows RELOCATION_MATCH / PASS on both sides (evidence/vland/, the grade lines of the
  vland and strict logs).
- **Strict (r449d), not worse:**
  - 006c04b0: HEADER_POLICY -> PASS (its local CWorld left with the move onto the headers).
  - 007f50b0: HEADER_POLICY on both sides, the same warnings (DEBT).
  - The other three rows: PASS on both sides.
- **objcmp:** RAW_EQUAL leaves with relocation offsets equal, and `.drectve` equal, on all 5. 0121ef30's leaf is the static `_$E1`,
  which objcmp569 cannot see (LEAF_NOT_FOUND on both sides). The manual compares are equal (objcmp/0121ef30_manual.txt):
  - its `.text$yc` section: md5 of the section dump equal, relocation offsets 1 / 6 / b / 10;
  - the `_$E2` atexit thunk's `.text$yd`: equal, offsets 1 / 6.

  pk's `# leaf` line reads `_$E1` on both sides.
- **Leaf lines:** each names a symbol its new object defines. The bare `SetThingAndCarriedItemsNotAffectedByScreenFilter` and `vfunc_6`
  Leaf lines are now the full selves.
- **name_gate:** 006c04b0 FAIL(5) -> PASS; 0077cde0 5 -> 3; 007f50b0 18 -> 17; 008a99f0 22 -> 20. 0121ef30 is like for like: the `_$E1`
  leaf is not a mangled name, on both sides.
- **purity:** genuine on both sides. No __asm, naked, _emit or volatile in rows or tests.
- **pk_all --leaf on each new object:** no leaf-referenced NEQ.
  - 007f50b0's one NEQ (GetPItem<CThingBuilding> at 0x00A01B50, leafref n / reach n) is in HEAD's object too: debt.
  - The only gained copy is 008a99f0's renamed GetCarrying (NOADDR, n / n).
- **Definer link:** expected counts written first (link_C05_expected.txt).
  - run C05: HEAD 0 / new 0 duplicates.
  - run C05plant (a second copy of 006c04b0): HEAD 1 / new 1, the old and the new self.
- **Callee pairs:**
  - Differential: one changed pair per row; u8 has two, the ctor and the datum (callee/*_diff.txt).
  - Absolute, against the new dry-run records: 11 SELF, 8 TABLE, 1 NOT_BOUND. The NOT_BOUND is the static `_$E2` atexit thunk, the
    same as HEAD (callee_abs.txt).
- **Layout (laymove r3):** 13 lines, all numeric. 12 SAME_OFFSET; 1 DIFF, u8's stub sizeof 1 -> CSymbolMap 36, retail-proven above.
- **Table:** re-derived from the new objects (rederive.tsv). TABLE_CHANGES.tsv has 5 delete and 1 replace.
  - The deletes are NF517 duplicates: each new pair is already tabled under another witness.
  - The replace is the u34 QAE -> UAE line.
  - apply_table --dry: misses 0; multi-target 21 -> 21. HAND is empty.
- **Old-spelling census** (oldspelling_census.tsv): every dropped mangled token has no hit over rebuild/src. Each source-level spelling
  appears, outside comments, only in its batch row:
  - the three CModes rows' `CarryingMethods` declare GetThingInPrimarySlot only;
  - of the 15 CTCSoundAtmosphere sources, only 007f50b0 calls OnInitialActivate non-virtually.
  - Hence the deletes, with no rewitness.
- **T3:** every column, with and without 0x, rows and relocation targets (T3_SCAN_full.txt; T3_PULL.tsv): 4 close (nf288 93,
  nf289 123 / 124 / 125) and 15 pull_and_restore.
- **Hash-keyed lists:** no HEAD sha1 is in any list (hash_lists.txt).
- **orig/:** equal to HEAD for every source and test (orig_cmp.txt).
- **land_check by import:** screen OK; results OK (5). The holds per-row loop finds only my locks (released at the end) and the T3 lines
  in T3_PULL.

## Held / header_lane summary
- Header lane (23): the exact declarations are in FOLLOWUPS.tsv.
- Held (8):
  - **u1, u22, u35:** the D2 / D3 same-TU-body pattern. u1's probe proved it: DIFFER 117v115 without the same-TU SetDefaultRenderStates.
  - **u4:** the emitted row-local ??_7 / ??0 / ??_G (llvm-nm of the HEAD object).
  - **u6, u24:** identity in doubt.
  - **u9:** HOLDS.tsv.
  - **u25:** the ??1 destructor-family class port.

## Screens
- Pool re-checked at the current HEAD.
- No other wfr3 pool, HOLDS line or open claim names a batch row.
- The NF372 claim line (545, "locks via nflocks owner NF372") names targets 0x00686DB0 / 0x007E7450 / 0x007F53A0 / 0x00582027 /
  0x0066BC10 / 0x008F1D40 / 0x00A04630 without nflocks. 0x007F53A0 is a target of this batch: no lock exists, and target rows are not
  edited.
- Operations: no git, rm, sleep or kill. Nothing was written in the repo. Probes and grades ran under timeout 900, at most two compile
  jobs at a time.

## For the coordinator
- Apply the 5 rows, tests/006c04b0_test.cpp, TABLE_CHANGES.tsv (HAND is empty) and relabel.tsv (0121ef30). DESCRIPTIVE.tsv is empty.
  - If C05-1 is accepted, add proposals/DESCRIPTIVE_C05-1_proposal.tsv. 0x013BADB4 then reads agree_descriptive instead of
    agree_unverified.
  - If C05-2 goes against u21, its strip list is in RULINGS_NEEDED.tsv.
- After the screens below, the repo moved (another landing). orig/, apply_table --dry, the T3 scan and the table re-derive were re-run
  after the final tracker run: all unchanged.
- Respell the data_vas.tsv evidence line for 0x013BADB4 (it cites the deleted stand-in datum; DEBT.tsv).
- No header changes, so the lander's pre stage grades HEAD as is.
- Pull the 15 pull_and_restore lines and close the 4 answered lines (T3_PULL.tsv).
