# C01 (wfr3 closure pool, porter W3C01): notes

## Result
- 26 units probed: **10 ported**, 15 held, 1 header_lane, 0 not_naming (VERDICTS.tsv).
- One land_scripted run dir: `batches/C01/`, 13 rows: the 11 pool binders of the 10 ported units plus two co-rows that the
  old-spelling census pulled in: 0x004E40C3, which also emits ??0CElement16_004d788d, and 0x0086D4E0, which also emits ??0CSecond_0086b2a0
  (R522-6: a pair that is still emitted cannot be deleted).
- Tracker dry run (one batch run against a same-tree base, both re-taken after u12 was pulled): 20 moves, set-equal to EXPECTED_MOVES.tsv,
  and 0 new splits. agree_pdb +13 (32831 -> 32844), agree_std +7, split_fixable -11, split_unknown -6, standin -3. 0x004E40C3 narrows
  from 3 spellings to 2 without a status move. multi-target stays 21 in both the dry run and `apply_table --dry` (replace 6, delete 9,
  misses 0).
- Bonus closures beyond the pool targets: the InsertGrow stand-ins of 0x004E3526, 0x005BC0FB, 0x0076C590 and 0x0076C470, and the binder
  selves 0x004DA525, 0x005BC237, 0x0076C710, 0x0076C6D0, 0x0086D4A0 and 0x0086D4E0.

## Routes used (no header edit anywhere)
- **Destructor callee stand-ins** (u1, u16, u17, u23, u25): the free `__fastcall` / local-struct destructor stand-in becomes the
  container's own destructor, called through a cast pointer or on the typed member. It stays out of line through an existing opt-in:
  - `FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE`, the NF48 precedent 0x00D61C00;
  - `FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY`;
  - for `std::deque<C2DVector>` (stlport/fable_deque.h, no opt-in), a declaration-only explicit specialization (RHP23-2).
- **Bases moved onto engine headers** while editing: 0x00723240 uses `engine/CTCBase.h` under FABLE_RETAIL_CTCBASE (without
  it the header's PDB-layout model expands an inline dtor: probe DIFFER 45v40). 0x0048D680 uses `engine/CAInputProcess.h`
  (FABLE_RETAIL_INPUTPROCESS) and 0x00D84B20 uses `engine/CTimer.h` (FABLE_RETAIL_NSCRIPT). The strict check (r449d) goes from 3
  HEADER_POLICY rows at HEAD (0x0048D680, 0x00723240, 0x00D84B20) to 0 new.
- **Binder ports onto the header templates** (u2, u13, u18, u19, u26): the stand-in push_back / _Uninit_fill_n / _Uninit_copy bodies become
  explicit instantiations of the header's STLport members:
  - push_back with `FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY`;
  - `__uninitialized_fill_n` with `FABLE_STLP_OUTOFLINE_UNINIT_FILL_N`;
  - `__uninitialized_copy` with `FABLE_STLP_OUTOFLINE_UNINIT_COPY`;
  - the element copy constructor kept out of line by a declaration-only explicit specialization (precedent: the landed
    `vector<CDefendingCombatantInfo::CProng>` rows).

  Each new self is the spelling the tracker already held for that address from the landed callers.
- 0x0076C710 / 0x0076C6D0 take no `#pragma optimize("s")`: their HEAD rows had none, and the pragma gave a framed 56-byte body against
  retail's 59.

## Gates (batches/C01/evidence)
- vland --recheck-landed, HEAD and new: all 13 RELOCATION_MATCH / PASS (vland/). Strict: HEAD 3 HEADER_POLICY, new 0.
- objcmp: every leaf RAW_EQUAL with relocation offsets equal; `.drectve` equal on all 13 (SUMMARY.txt). The Leaf of every row is a symbol
  its new object defines.
- name_gate: every row is better or equal. HEAD fails 4-8 per row; new has 3 PASS and the rest fail 1-5 (name_gate/SUMMARY.txt).
- purity: genuine on both sides. No __asm, naked, _emit or volatile.
- pk_all --leaf on each new object: neq 0. The copies the units gain are all `leafref n, reach n` (NOADDR) or EQ (pk/).
- Definer link, expected counts written first (link_C01_expected.txt), re-run on the 13 rows: HEAD 0 / new 0; plant HEAD 1 / new 1 on
  the planted strong self.
- Callee pairs: the differential lists are in callee/*_diff.txt. The absolute check against the dry-run records: 27 SELF, 6 TABLE,
  0 NOT_BOUND (callee_abs.txt).
- Layout (laymove r3, layout/): 27 lines, all with numeric offsets and all SAME_OFFSET (the push_back vector models, the element sizes,
  and CMeshTextureSet against the {long, CSecond} model).
- Old-spelling census (oldspelling_census.tsv): every stand-in token is emitted only by batch rows (non-comment source lines over
  rebuild/src/compiled; 0x004DA4FA names CElement16 in comments only). Hence the TABLE deletes; the new pairs that are already tabled are
  NF517 duplicates (no add).
- T3: every column with and without 0x, rows and relocation targets (T3_SCAN_full.txt; T3_PULL.tsv): 7 close and 6 pull_and_restore.
- land_check screen / results OK. Holds lists only my own locks (released at the end) and the T3 line 241 (in T3_PULL).
- Hash lists: no row's HEAD sha1 appears in any hash-keyed list.
- Tests: no edited test. The HEAD tests are self-contained mocks (behaviour PASS both sides), so they are R-WFB1-TEST debt (DEBT.tsv).

## u12 pulled after the first gate pass
0x004E3C6E graded RELOCATION_MATCH with every gate passing, but its kept row-local `CObject_004e3c6e` is CTCContainer (struct_layouts_egor:
ContainerItems vector<pair<long,CCharString>> at +12; the laymove sizeof 20 -> 24 matched the retail 24). engine/CTCContainer.h serves
it, so the row cannot keep the local class: held (VERDICTS.tsv, FOLLOWUPS.tsv). The row, its table delete, its expected move and its T3
line were stripped, and the link and tracker runs re-taken.

## Screens
- The co-rows 0x004E40C3 and 0x0086D4E0, and the InsertGrow targets: no other wfr3 pool, HOLDS line, open claim, lock or account-B row
  names them.
- HOLDS.tsv names 0x009E7BD0 (NF529 B1 pool) for its self's ??_E / ??_G emission port. This unit changes only a callee and leaves the
  self as it is (DEBT.tsv).
- Operations slip: one `sleep 0` (a no-op) was typed in a status check. No other sleep, kill or rm was used, and no git was run.

## For the coordinator
- Apply rows (13), TABLE_CHANGES.tsv (HAND is empty) and relabel.tsv: 6 catalog relabels, for the rows whose self leaves a `_global::`
  stand-in name.
- No header changes, so the lander's pre stage grades HEAD as is.
- Held units, each with its one reason: VERDICTS.tsv. Follow-ups: the u11 header-lane declaration, and one heap-family unit for u6-u9
  (FOLLOWUPS.tsv).
- Toolchain gotcha: a `#error` in an included header makes the wine cl.exe hang until vland's per-compile timeout, rather than fail. A
  clang pre-check catches it in seconds:
  `clang++ -fsyntax-only --target=i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -I rebuild/include -isystem $S/wine/vc71rtm/include`
