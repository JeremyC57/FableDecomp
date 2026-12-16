# Plan 3 kit N1_DIS: the lib_data_stream unit at 0x00993B50 defines procs 1-4, 87 and 88 in PDB order, and 8 rows become its thin rows

Staged and gated; nothing is landed. PLAN3 N1 round 7. This replaces the round 5 kit that was held.
- **Route.** The advisor's N1_DIS ruling (EXTRA_RULES, 2026-12-16), widened by the coordinator's advisor ruling this round. The widening
  adds 0x00995DF0 and 0x00997240: 0x00995DC0 cannot be ported alone (the probe is below).
- **Nine rows.** 0x00993B50 holds the lib_data_stream unit. The other eight are Option S thin rows of it, each a one-line `#include` of the
  unit with no code of its own (OPTION_S.tsv): 0x00993AF0, 0x00993B10, 0x00993B20, 0x00996EA0, 0x00996ED0, 0x00995DC0, 0x00995DF0, 0x00997240.
- **Six respells, one access change, three unchanged spellings** (table below). Every leaf is LEAFEQ to its HEAD leaf, except 0x00993B20,
  whose spelling does not change (its note is below).
- **The coordinator's N1_IDC table fix** rides here as one `rewitness` line, as in round 5.

## The 0x00995DC0 probe (one probe, as the ruling asked)
- **Alone at the tip** on the shared header (`$S/names9/p1/a.cpp`), CCompressedMemoryDataInputStream() compiles to 29 B and calls
  `??0CDataInputStream@@QAE@XZ` out of line. Retail is 44 B with that ctor inlined.
  - Retail calls CDataInputStream() 0x00993B20 out of line from 8 other objects (`callers.py`: 0x00485400, 0x004A21F0, 0x00520670,
    0x00524EC0, 0x006F9F90, 0x009AD6E0, 0x00A38C20, 0x00B42530).
  - So it is not inline in the class. Proc 87 inlines it only because proc 3 is defined earlier in the same TU.
  - It cannot gate alone.
- **Inside the unit** (`p1/b.cpp`) the ctor is LEAFEQ PASS against HEAD (44 bytes, 2 relocations, the vftable map line).
  - Its stored `??_7` slot 0 then reaches `??_GCCompressedMemoryDataInputStream@@UAEPAXI@Z`.
  - With the destructor only declared, that copy is 30 B, and an `addr:00997240` trial booking grades NOHOME_NEQ (retail is 73 B).
  - With the destructor body (proc 88) in the unit (`p1/e.cpp`), pk_all grades all three NOHOME_EQ:
    - `??1CCompressedMemoryDataInputStream@@UAE@XZ` against 0x00995DF0 (52 B);
    - `??_GCCompressedMemoryDataInputStream@@UAEPAXI@Z` against 0x00997240 (73 B);
    - and the ctor.
  - 0x00997240's HEAD object also references `??0CCompressedMemoryDataInputStream_Retail@@QAE@XZ` (MakeOne). Left out of the kit, it
    would stop step 3d.
  - The three rows therefore move together.

## Rows and respells
| row | was | now | evidence |
|---|---|---|---|
| 0x00993B50 (the unit) | `??0CDataInputStream@@QAE@PAXJJ@Z` (a row-local model with no CDataStream base) | `??0CDataInputStream@@QAE@PBEJJ@Z` | Ego_r `lib_data_stream.obj` Release proc 4 (49 B); FableWin Debug proc 6 |
| 0x00993AF0 | `??0CDataStream@@QAE@XZ` (a row-local public ctor) | `??0CDataStream@@IAE@XZ` (protected, user-declared) | Ego_r proc 1 (18 B); FableWin proc 1 |
| 0x00993B10 | `??1CDataStream@@UAE@XZ` | unchanged | Ego_r proc 2 (11 B); FableWin proc 3 |
| 0x00993B20 | `??0CDataInputStream@@QAE@XZ` | unchanged (the row-wide `#pragma optimize("s",on)` is dropped) | Ego_r proc 3 (35 B); FableWin proc 4 |
| 0x00996EA0 | `??_GCDataStream@@UAEPAXI@Z` | unchanged | FableWin proc 2 `??_GCDataStream`. Ego_r folds it with 0x00996ED0 (procs 113 / 114, one address). |
| 0x00996ED0 | `??_GCDataStream@@UAEPAXI@Z` (named the other class) | `??_GCDataInputStream@@UAEPAXI@Z` | two-spelling note below |
| 0x00995DC0 | `??0CCompressedMemoryDataInputStream_Retail@@QAE@XZ` | `??0CCompressedMemoryDataInputStream@@QAE@XZ` | Ego_r proc 87 (44 B); FableWin proc 99 |
| 0x00995DF0 | `??1CCompressedMemoryDataInputStream_Retail@@QAE@XZ` (no self line at HEAD) | `??1CCompressedMemoryDataInputStream@@UAE@XZ` (public virtual) | Ego_r proc 88; FableWin proc 101 |
| 0x00997240 | `??_GCCompressedMemoryDataInputStream_Retail@@UAEPAXI@Z` | `??_GCCompressedMemoryDataInputStream@@UAEPAXI@Z` | two-spelling note below |

- **Both-PDB membership.** Both PDBs place every one of these functions in lib_data_stream.obj (`ghidra_out/egor_obj_functions.tsv`,
  `fablewin_obj_functions.tsv`):
  - procs 1, 2, 3 and 4;
  - procs 87 and 88 (Debug 99 and 101);
  - the deleting destructors: Ego_r Release procs 113 / 114 / 119; FableWin Debug procs 2 / 5 / 100.
- **Two spellings, 0x00996ED0 and 0x00997240.** Ego_r and FableWin spell the vftable-slot alias `??_E`:
  - `??_ECDataInputStream@@UAEPAXI@Z` (Ego_r procs 113 / 114, FableWin proc 5);
  - `??_ECCompressedMemoryDataInputStream@@UAEPAXI@Z` (Ego_r proc 119, FableWin proc 100).

  Ego_d (`egod_carved_names.tsv`) spells `??_GCDataInputStream@@UAEPAXI@Z` and `??_GCCompressedMemoryDataInputStream@@UAEPAXI@Z`. The
  landed precedent takes the `??_G` leaf:
  - GOTCHAS NF424 / line 504: `??_E` / `??_G` are one address's alias pair, and retail's deleting destructor is the scalar `??_G`;
  - for example 0x00996F30 `??_GCFileDataOutputStream`, whose only FableWin spelling is `??_E` (proc 77), with no descriptive line.

  Both rows follow that, and their source comments name both spellings. Neither is a plain one-PDB name.
- **The unit** (`00/99/CDataInputStream_CDataInputStream_00993b50.cpp`) includes `engine/CCompressorZlib.h` and
  `engine/CCompressedMemoryDataInputStream.h`. Its opt-ins:
  - the retail branches: CDATAINPUTSTREAM, CCOMPRESSEDMEMORYDATAINPUTSTREAM, CACOMPRESSOR, CCOMPRESSORZLIB, SCOPED_PTR, SCOPED_PTR_RESET;
  - three declaration opt-ins, below.

  It defines CDataStream(), ~CDataStream(), CDataInputStream(), the source ctor, then CCompressedMemoryDataInputStream() and its destructor,
  in proc order. It declares `operator delete[]` (0x00BFEB1C) as the landed 0x00995DF0 did.
- **0x00993B20's pragma.** In the unit, the leaf's raw bytes and relocations equal HEAD's. The section characteristics differ only in COMDAT
  alignment, 16 against 1, which is the effect of the dropped `/Os` pragma. The step 4 regrade is MATCH.
  - Without the pragma, the unit's `??_GCDataStream` / `??_GCDataInputStream` copies are the retail 36-byte bodies.
  - With it they were 28 B, which was round 5's suspected-fit T3 line. That line and the 28-byte debt line are not added.
- **Tests are unchanged**, and all nine PASS at the regrade.
  - They are the rows' existing self-contained behaviour tests.
  - The two `??_G` tests do not call MakeOne.
  - The three CCompressedMemoryDataInputStream tests model the old `_Retail` class locally and link no row object.

## Shared header opt-ins (declaration only, guarded, no layout change)
- `engine/CDataStream.h` `FABLE_RETAIL_CDATASTREAM_CTOR`: `protected: CDataStream();` (0x00993AF0).
- `engine/CDataInputStream.h` `FABLE_RETAIL_CDATAINPUTSTREAM_SOURCE_CTOR`: `CDataInputStream(const unsigned char*, long, long);` (0x00993B50).
- `engine/CCompressedMemoryDataInputStream.h` `FABLE_RETAIL_CCOMPRESSEDMEMORYDATAINPUTSTREAM_CTOR`:
  `CCompressedMemoryDataInputStream();` and `virtual ~CCompressedMemoryDataInputStream();` (0x00995DC0 / 0x00995DF0).
  - It is guarded, because an unguarded out-of-line virtual destructor would make every constructing TU bind a homeless `??1`.
  - The header's six `FABLE_STATIC_ASSERT`s are pinned to their HEAD lines with `FABLE_STATIC_ASSERT_AT` (19, 48-52). The first gate run
    showed the added lines renaming their typedefs in 0x00994590 / 0x009949F0 / 0x00994A40 / 0x00994A80.
- **4b:** 2,361 includers through 68 headers; 2 differ (0x00993B50, 0x00993B20), both kit rows ("kit rows only: yes").
- **Overlap.** No other pending kit lists any of the three headers or any kit row in its FILES.tsv or KIT.tsv. Checked by grep over
  `pending/*/*/FILES.tsv` and `KIT.tsv`.

## Binders and residue
- **The old `_Retail` selves.** Step 3d censused all four symbols whose last address the kit removes, over 8,398 landed candidate objects:
  - `??0CCompressedMemoryDataInputStream_Retail@@QAE@XZ`, `??_GCCompressedMemoryDataInputStream_Retail@@UAEPAXI@Z` and
    `??0CDataInputStream@@QAE@PAXJJ@Z`: 0 objects define or reference them;
  - `??0CDataStream@@QAE@XZ`: 4 objects, all cleared by the booking below;
  - `??1CCompressedMemoryDataInputStream_Retail@@QAE@XZ` had no self line, and only the kit rows' objects define it.
- **Rows that still name a `_Retail` symbol after the kit** (text census plus their objects):
  - 0x00996990: self `??0CCompressedMemoryDataInputStream_Retail@@QAE@PBXJJ@Z`. Its object stores `??_7CCompressedMemoryDataInputStream_Retail@@6B@`.
  - 0x00996A40: self `?OpenMemorySource@CCompressedMemoryDataInputStream_Retail@@QAEXPBXJJ@Z`.
  - 0x00994A40: self `?InternalReadUnbuffered@CCompressedMemoryDataInputStream_Retail@@QAEXPAEJ@Z`.
  - 0x009949F0: a comment only.
  - None references the three respelt selves. The step 3b hit (0x00996990, another ctor) is in RESIDUAL_OK.tsv.
- **0x0129A758 (the CCompressedMemoryDataInputStream vftable).**
  - The table line's witness moves from 0x00995DC0 to 0x00996990, which still stores the stand-in table: `rewitness
    ??_7CCompressedMemoryDataInputStream_Retail@@6B@ 0129a758 00996990`.
  - The tracker reads 1 spelling at HEAD and 1 after; the status stays rtti_conflict and does not move. No table line is added for the
    RTTI name, so the table keeps one name.
  - In object truth the address gains the RTTI spelling `??_7CCompressedMemoryDataInputStream@@6B@`, bound by the unit (the 0x00995DC0
    thin row). Two objects now spell it two ways (HEAD: 3 objects, all the stand-in).
  - That is the stand-in family's port, not a cheap in-place respell. 0x00996990 / 0x00996A40 inline CDataInputStream() and the
    CCompressorZlib ctor and bind SetStreamInput through nf293's PAX / PBXK split, so they belong in this unit after nf293. It is the
    T3_ADD 0x00996990 line.
  - EXPECTED_MOVES carries no line for it, because the tracker does not move and step 8 requires equality.
- **Old spellings in tables.** No reloc_bindings line names any of the old selves. Step 3b: every RENAMED old symbol has 0 table lines left.

## Table changes
- `reloc_bindings.tsv`: two `rewitness` lines:
  - `?IsMapLoading@CWorldMap@@QBE_NJ@Z 004fd000 0088e2a0`, the coordinator's line (unchanged from round 5);
  - the 0x0129A758 line above.
- **Multi-target before 44, after 44.**
- `self_symbols.tsv`: 6 lines replaced in place, 3 added (0x00995DF0, and 0x00993B10 / 0x00993B20, which had none).
  - Step 3c: 1,028 -> 1,027, widened or new 0. `??_GCDataStream@@UAEPAXI@Z` now has the one address 0x00996EA0.
- `nohome_copies.tsv` (step 3n, NOHOME_BOOK.tsv), 2 lines:
  - `?GetPosition@CDataInputStream@@UBEKXZ addr:00405fa0`: the inline slot-2 virtual. It is reached through the stored tables and grades
    EQ (the landed stand-in self 0x00405FA0, T3 nf318 / nf321).
  - `??0CDataStream@@QAE@XZ emitter:00996be0`: the 4 unreferenced 18-byte copies left in 0x00996BE0 / 0x00996F00 / 0x00996F30 / 0x009971A0.
    Step 3d grades each one EQ (IDENTICAL) against 0x00996BE0's copy. The letters-only follow-on removes the copies and this line.
- `functions.tsv` (MANIFEST_RELABEL.tsv): 0x00995DF0 `Dtor_CBaseBase_00995df0` / `_global` -> `~CCompressedMemoryDataInputStream` /
  `CCompressedMemoryDataInputStream`. Without it the tracker read 0x00995DF0 as catalog_standin.

## Tracker: 6 moves == EXPECTED_MOVES
- 0x00993B50 agree_unverified -> agree_pdb.
- 0x00993AF0 agree_unverified -> agree_pdb.
- 0x00995DC0 standin -> agree_pdb.
- 0x00995DF0 standin -> agree_pdb.
- 0x00996ED0 rtti_conflict -> agree_pdb.
- 0x00997240 rtti_identified -> agree_pdb.
- No address gains a spelling outside EXPECTED_MOVES.

## Gates (`logs/land_check.log`, gated on the origin tip in `logs/GATED_AT.txt`)
Steps 6b onward are first seen for this unit shape in this build round. Round 5's kit stopped before them, and round 6 ran only a dry run to
step 5.

| gate | result |
|---|---|
| header policy | 9 staged sources, 0 gained warnings, 0 notes |
| new rows | none (catalog 0, manifest 0, oracle 0, bounds 0) |
| 3 tables | 2 rewitness, misses 0; multi-target 44 -> 44 |
| 3c one name, one address | 1,028 -> 1,027, widened or new 0 |
| 3n no-home bookings | 2 added |
| 3d orphans | 4 symbols lose their last address; 8,398 candidate objects; 0 not cleared |
| 3b residual census | 0 left (RESIDUAL_OK.tsv: 2 lines) |
| 4 regrade | 9 / 9 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 4b header equivalence | 2,361 includers, 2 differ (kit rows only) |
| 5 pk_all | EQ 72, NOADDR 45, NEQ 0 (NEQ_AMBIG included); debt copies changed 0; no-home copies gained: 0 stopping, 36 listed |
| 6 vtgate2 | 9 objects, all as recorded in VT_ACCEPT.tsv (below) |
| 6b | 0 clashes, 0 HEAD debt; selection change 0; new-self check: 8 new selves, 61 candidate objects, 0 define the self |
| 7d LEAFEQ | 8 / 8 PASS (0x00993B20 is not in LEAFEQ; note above) |
| 7b owner link | 9 new owner objects: LNK2005 gained 0 |
| 8 tracker | 6 moves == EXPECTED_MOVES |
| last line | `KIT_N1_DIS_GATES_PASS` |

- **N1_TOOLS3 lines.**
  - Debt copies changed: 0.
  - No-home: 2 booked, both grading EQ in every object; 0 stopping. 36 are listed, unbooked and unreached: 4 symbols in each of the 9
    owner objects, which are one unit. They are `??0` / `??1?$scoped_ptr@VCCompressorZlib@@@boost`,
    `??$checked_delete@VCCompressorZlib@@@boost` and the implicit `??1CDataInputStream@@UAE@XZ`, all inline helpers.
  - Orphan census: 4 symbols, 8,398 candidate objects, 4 objects defining one, all cleared.
- **LNK2005 (kept apart from LNK1169).**
  - 7b's HEAD side: 7 LNK2005 lines and 1 LNK1169. The kit side: 0 and 0 (the nine owners are one object).
  - The 7 HEAD lines are 4 x `??0CDataStream@@QAE@XZ` (0x00993B20 / 0x00996EA0 / 0x00996ED0 / 0x00995DC0 against the strong 0x00993AF0),
    1 x `??1CDataStream@@UAE@XZ` (0x00997240 against 0x00993B10) and 2 x `?MakeOne@@YAPAXXZ` (scaffolding).
  - In the full link, CENSUS_LINK `lists/LNK2005_01.tsv` lines 1172-1179 are the 8 `??0CDataStream@@QAE@XZ` lines against the strong
    0x00993AF0. After this kit 4 emitters are left (the 4 unit rows emit none). They are pick-any and unreferenced with no strong definer, so
    they are no longer LNK2005 lines; they are booked (`emitter:00996be0`), and the follow-on removes them.
- **vtgate2.** All nine verdicts differ from HEAD, so they are recorded in VT_ACCEPT.tsv with `logs/vt_<row>.expected` (one unit, nine
  identical verdicts).
  - The unit now constructs through the shared headers, so it emits the full CDataStream (4 slots, OK), CDataInputStream (11) and
    CCompressedMemoryDataInputStream (11) tables. Every slot 0 is now OK: the `??_G` copies are the retail bodies, and HEAD's slot-0 NOTE is gone.
  - The BAD lines are landed stand-in selves the PDB slot names miss:
    - slot 2 0x00405FA0 and slot 4 0x00995FB0: T3 nf318 / nf321;
    - slot 7 0x00994D20: T3_ADD;
    - CCompressedMemoryDataInputStream slot 10 0x00994A40: T3_ADD 0x00996990 line.

**Rows at or above 0x00840000:** all nine (0x00993AF0-0x00997240). They are lib_data_stream rows assigned to N1, and no `pending/*/S2_*` kit
names them.

## T3 lines
**Fixed by this kit.** The coordinator strikes them after landing, at an idle queue; the kit strikes nothing.
- route4-identity 0x00996ED0 (line 1561): it now binds the CDataInputStream table's `??_G`.
- nf378 0x00995DC0 and 0x00995DF0 (lines 2682 and 2683).

**Added (T3_ADD.tsv, 4 lines):**
1. 0x00993AF0 no-home copy: `??0CDataStream@@QAE@XZ`, old-spelling copies of a known home in 4 lib_data_stream rows, fixed by unit
   membership (the follow-on).
2. 0x00996990 port: the `_Retail` family left (0x00996990 / 0x00996A40 / 0x00994A40) and 0x0129A758's two object spellings.
3. 0x0083B7F0 header round: N1_TCP-1, carried from round 5, not yet in T3.
4. 0x00994D20 self respell: vftable 0x0129A6B0 slot 7, carried from round 5.

## Findings
- **N1_DIS-1 / N1_DIS-3 (round 5):** closed by N1_TOOLS3. Step 5 now counts NEQ_AMBIG and grades no-home copies.
- **N1_DIS-2 (round 5):** answered by the 2026-12-16 ruling.
- **N1_DIS-4 (new, this round).** The 2026-12-16 ruling's premise that the nf378 family does not block failed on measurement (the probe
  above), and the coordinator's advisor ruling widened the kit to 0x00995DF0 / 0x00997240.
- **N1_DIS-5 (new, this round).** A shared header change that adds lines renames every `FABLE_STATIC_ASSERT` typedef after it, and step 4b
  reads that as a difference in every includer. Pin the asserts with `FABLE_STATIC_ASSERT_AT` before adding an opt-in.
