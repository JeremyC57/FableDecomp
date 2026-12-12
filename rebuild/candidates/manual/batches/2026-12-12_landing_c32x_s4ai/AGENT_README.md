# C32X run s4ai (in place): the CGridCursor cluster respelt to the libpk/CGridCursor.h names, two visitor TUs moved to /EHsc (land BEFORE s4a)

The Codex row s4a 0x00C371C0 `CGridCursor::Update` calls helpers that HEAD names with stand-in or wrong-class spellings (CSequencePlayer_00c36ea0, CScriptVar_00c37050, CVoiceSet, CUnprovenPKAgent_00c36fb0, CQuadric, ...). Codex pass 32's respell/ dirs for these owners hold only TSVs (no port sources), so I wrote each respell from HEAD's landed source onto the shared headers already in HEAD (libpk/CGridCursor.h, libpk/CGridCursorOwners.h).

## Headers: no edit shipped
- Codex's hdr/PATCHES.json, composed onto HEAD 89c1e6ea33, gives text identical to HEAD for all three headers: libpk/CGridCursor.h (13 patches), CGridCursorOwners.h (3) and CAmbientEvent.h (5). HEAD already carries them (evidence/HEADER_CHECK.tsv: SAME, sha1 of HEAD's file).
- incwalk over rebuild/src, rebuild/tests and rebuild/include: no landed file reaches any of the three (evidence/HEADER_WALK.txt).
- So include/, orig/include/ and HEADERS.tsv are not shipped, and no landed object can change. evidence/HEADER_CHECK.tsv is shipped.

## Rows (26)
Bytes: every row's function is SAME as HEAD's object: size, bytes, and relocation kinds and offsets. Only relocation target names change (evidence/OBJCMP.txt, work/objcmp.py, 26/26 SAME with each rename listed).

| Row | HEAD self -> new self | new plain / strict (HEAD plain / strict) |
|---|---|---|
| 0x00C25730 | `??9C3DVector@@QBIHABV0@@Z` -> `??9C3DVector@@QBI_NABV0@@Z` (bool return) | MATCH / MATCH (M / HEADER_POLICY) |
| 0x00C25790 | `CPairOwner_Retail::GetPair` -> `CVector3::GetXY` | MATCH / MATCH (M / M) |
| 0x00C2A470 | `CVtable_012b4178::Invoke(CUnprovenTarget_00c371c0*)` -> `(CGridCursor*)` | RM / RM (RM / RM) |
| 0x00C36B90 | `CGridCursor::GetCell` (same name; moves onto the shared header) | RM / RM (RM / HEADER_POLICY) |
| 0x00C36D80 | `CVtable_012b51e0` ctor -> `CGridFractionVisitor::CGridFractionVisitor`; `// Flags: /EHsc` | RM / RM (RM / LEAF_MISMATCH) |
| 0x00C36DA0 | `CMaxValueVisitor::CMaxValueVisitor` (same name); `// Flags: /EHsc` | RM / RM (RM / RM) |
| 0x00C36E00 | `CSequencePlayer_00c36ea0::Begin` -> `CGridCursor::Begin` | RM / RM (RM / RM) |
| 0x00C36EA0 | `CSequencePlayer_00c36ea0::ExecuteAttackSequence` -> `CGridCursor::UpdateCell` | RM / RM (RM / LEAF_MISMATCH) |
| 0x00C36FB0 | `CUnprovenPKAgent_00c36fb0::Post` -> `CGridCursor::PostFraction` | RM / RM (RM / RM) |
| 0x00C37000 | `CVoiceSet::GetMaxValue` -> `CGridCursor::GetMaxRadius` | RM / RM (RM / LEAF_MISMATCH) |
| 0x00C37050 | `CScriptVar_00c37050::UpdateFloatVariable` -> `CGridCursor::UpdateRadius` | RM / RM (RM / LEAF_MISMATCH) |
| 0x00C37400 / 0x00C37410 | `??1T` / `CLandscapeBackgroundPatch_vector_deleting_destructor` -> `CGridFractionVisitor` ??1 / ??_G (thin rows that include the 0x00C36D80 TU); `/EHsc` | RM / RM (??1: RM / RM; ??_G: RM / HEADER_POLICY) |
| 0x00C37430 / 0x00C37440 | the same -> `CMaxValueVisitor` ??1 / ??_G (include the 0x00C36DA0 TU); `/EHsc` | RM / RM (??1: RM / RM; ??_G: RM / HEADER_POLICY) |
| 0x00C463A0 | `CClass_00c463a0::ReleaseMember_00c463a0` -> `CRegionSnapshot::~CRegionSnapshot` | RM / RM (RM / LEAF_MISMATCH) |
| 0x00C463B0 | `DrawGetEnvironment` -> `CRegionSnapshot::GetCount` | MATCH / MATCH (M / LEAF_MISMATCH) |
| 0x00C463C0 | `S::M` -> `CRegionSnapshot::GetCellOffset` | MATCH / MATCH (M / HEADER_POLICY) |
| 0x00C463E0 | `CTCInventoryAbilities::GetAbilityLevel` -> `CRegionSnapshot::GetCellFlag` | MATCH / MATCH (M / HEADER_POLICY) |
| 0x00C46E70 | `CQuadric_operator_add_eq` -> `AddCellOffset` | MATCH / MATCH (M / LEAF_MISMATCH) |
| 0x00C46EB0 | `CTCGatherPointBuilding::Init` -> `CGridCellKey::GetPositionImpl` | MATCH / MATCH (M / LEAF_MISMATCH) |
| 0x01214534 / 558 / 56A / 57C / 584 | Unwind funclets: source text unchanged; they include the parent TUs, so their self symbol follows the parent (SELF_SYMBOLS) | RM / RM (= HEAD) |

- Grades: plain 26/26, strict 26/26 (HEAD 12/26 strict). No gate is lowered. Gates: evidence/GATES.tsv; grades: evidence/GRADE_*.
- **Names.** None of the renamed addresses is in a PDB set (no `agree_pdb` row is touched). They are the libpk light descriptive names already in HEAD's shared header: 18 DESCRIPTIVE_CHANGES `add` lines, basis `style`. The old names were stand-ins or names of other classes' functions; each old self is replaced, not kept as a second name.
- **Spelling notes** (all in the row sources' comments):
  - 0x00C36B90: `_CRTIMP` is set to dllimport before the include, so `floor` binds to the import as retail's call does. The explicit `(double)` argument keeps `floor(float)` from emitting a COMDAT, which had been a gained NEQ copy.
  - 0x00C36FB0 / 0x00C37000: a same-TU `__declspec(noinline)` visitor constructor, so the caller sees its register use. `auto_inline(off)` would also keep the base's implicit constructor out of line.
  - 0x00C36EA0: a static helper returns the C2DVector.
- **/EHsc on 0x00C36D80, 0x00C36DA0 and the four thin rows.** Retail's grid-cursor TU is EH-framed: Begin, PostFraction, GetMaxRadius and UpdateRadius have `6a ff 68` prologues. The thin rows' `??_G` copies match retail only under /EHsc. With /EHsc the derived visitor's `??_G` copy in each ctor object is 30 B and reads EQ at retail's address (`??_GCGridFractionVisitor` at 0x00C37410 in 0x00C36D80's object; `??_GCMaxValueVisitor` at 0x00C37440 in 0x00C36DA0's). HEAD's 0x00C36DA0 copy was 31 B and NOADDR. The base's `??_GCGridCursorVisitor` copy stays 31 B NOADDR, a note only (not reachable, no table address). The graded functions are SAME as HEAD under the new flags. The rows carry `// Flags: /EHsc`. CATALOG_CHANGES has 6 `CompilerFlags /O2 /Oy /W3 /EHsc` lines, repeated in CATALOG_FLAGS.tsv (`address flags`, for session_kit/catalog_flags.py before the land step).
- **Tests.**
  - 0x00C46E70 has a new link test (tests/00c46e70_test.cpp) that calls AddCellOffset. The landed test called `CQuadric_operator_add_eq` and LINK_FAILs once the name changes.
  - The other 25 are the landed tests, unchanged. All 25 are model-only: each defines its own model of the function, and none includes the row source or links the row object. This is existing debt, not relisted in DEBT.tsv (as in s3ai).
- **Unwind rows.** Their text is unchanged. Their header comments still name the old parents (e.g. `CUnprovenPKAgent_00c36fb0::Post`). I left that deliberately so the rows stay byte- and text-identical to HEAD; a comment-only respell can follow.
- **GATES warns.**
  - STANDIN_LEAF: graded against HEAD's catalog names. Every warned address is in the 17 auto_re_name lines.
  - RELOC_NAME: the renamed relocation targets. Those on 0x00C37410 / 0x00C37440 are vtable-slot references with no table target (evidence/TABDIFF.txt `NEW ????????`), the optional kind the coordinator ruled not to chase on s3ai. No TABLE_CHANGES line is witnessed by them.

## Gained / postpk: R-EHSTATIC DEBT (9 lines)
- postpk replay of s4ai (evidence/POSTPK_S4AI.txt, lane env) fails only on the four EH owners and the five Unwind rows. Each fails on one line, `__ehhandler$<parent>` (static, 10 B, reach y): R524-1 NOADDR. HEAD has the same NOADDR lines under the old names.
- The 0x00C36D80 / 0x00C36DA0 NEQ and the thin-row EQ_AMBIG lines are gone.
- Per the R-EHSTATIC ruling, DEBT.tsv has one line per row. Each line gives:
  - the retail operand: the prologue `6a ff 68 <imm32>` pushes 0x0121453C, 0x01214560, 0x01214572 or 0x0121458F, read from Fable.exe;
  - the pk_all `--addrs` proof: evidence/PK_<addr>_ehaddrs.tsv (lines `symbol<TAB>address`, handler plus each `$L` funclet) and evidence/PK_<addr>_ehcheck.tsv.
  - In the four owners' objects, every `__ehhandler$` and `$L` reads EQ.
  - In the five Unwind objects, the handler and any sibling funclet read EQ, and the row's own funclet reads SELF.
  - The Unwind objects number their `$L` one higher than the parent's object, so each ehaddrs file and DEBT line uses its own object's names.
- evidence/GAINED.txt (fx/gained.py on postpk's replay pk files against HEAD's PKLAND): the only holds are those `__ehhandler$` statics.
  - Its second section is the pre-landing pk.sh view. There, 01214558 and 0121456a also hold `??1`/`??0` visitor copies (NOREAD 9cc37400 / 9cc37430, NOADDR).
  - HEAD's PKLAND_head_01214558 / _0121456a have the same bogus NOREAD 9cc37400 / 9cc37430 lines under the old names.
  - The replay reads those copies EQ at 0x00C37400 / 0x00C36D80 (and 0x00C37430 / 0x00C36DA0).
- deflink (evidence/DEFLINK.txt): 7 duplicate groups, HEAD 9.
  - Each group has a HEAD counterpart under the old name: the parent/Unwind included-TU pairs, and the 36d80/36fb0/01214558 and 36da0/37000/0121456a visitor ctor groups. HEAD already defines both ctor stand-ins strongly, as `??0CVtable_012b51e0` and `??0CMaxValueVisitor`.
  - **New definers (coordinator ruling needed).** Four addresses are new strong definers in those ctor groups: 0x00C37400 and 0x00C37410 of `??0CGridFractionVisitor`, and 0x00C37430 and 0x00C37440 of `??0CMaxValueVisitor`. The thin rows now include the ctor TUs (the same included-TU pattern as s3ai's 0x00A43FD0).
  - HEAD's thin-row duplicates (`??1T` 37400/37430, `CLandscapeBackgroundPatch_vector_deleting_destructor` 37410/37440) are gone, so the net count goes from 9 to 7.
  - Making the ctor stand-ins pick-any is a separate rework, not absorbed here.

## Files
- RESULTS: 26 ACCEPT. SELF_SYMBOLS: 26 (the Unwind rows carry the parent's new symbol, leaf_given `Unwind@<addr>`).
- TABLE_CHANGES: 19 replaces, each witnessed by a row of this run (2a470, 36d80, 36fb0, 36ea0 x11, 37050 x5). tabsim then s4a's adds: 0 misses (runs/s4a/evidence/TABSIM.txt). No HAND_TABLE_CHANGES.
- CATALOG_CHANGES: 17 auto_re_name + 6 CompilerFlags; relabel: the 17 renames. CATALOG_FLAGS.tsv: 6.
- DESCRIPTIVE_CHANGES: 18 `add ... style`.
- DEBT.tsv: 9 R-EHSTATIC.
- NAME_FIXES: 3 lines, landed callers outside the run that spell an old self name in code. The coordinator respells them at landing; none has a reloc_bindings pair, so the tracker sim does not see them, except as noted.
  - 0x00C37130 (and its Unwind row 0x01214599, which includes it) calls 0x00C463A0 as `??1CVar_00c37050@@QAE@XZ`. New: `??1CRegionSnapshot@@QAE@XZ`.
  - 0x00C36C70 CAmbientScene::Lookup calls 0x00C463C0 as `?GetItem@CSequenceList@@QBEPAUCSequenceItem@@K@Z`. New: `?GetCellOffset@CRegionSnapshot@@QBEPBVC2DVector@@K@Z`.
  - 0x00C466F0 (source and test) calls 0x00C46E70 as `?AddGridVector@@...`. Its reloc_bindings pair is why 0x00C46E70 was already split; respelling it clears that split.
  - Scan: no landed file outside the 26 rows includes any of their sources. Every landed file that names a row address or an old spelling was read. Apart from the three callers above, the hits are comments (0x00C36220, 0x00C36CC0, 0x00C46DA0, 0x00C467D0, 0x00C46400) and 0x00C46860's own self, `??1CVarState_00c37050`. That self stays split as before: the table now spells `??1CRegionMap` (witness 00c37050) beside `??1CAliveHelper_00c36cf0` (witness 00c36cf0).
- evidence/TABDIFF.txt: work/tabdiff.py rerun on the final objects. Its GONE/NEW pairs are exactly the 19 replaces; its other NEW lines have no target (vtable slots, Unwind views).
- Tracker:
  - The group sim with s4a (evidence/TRACKER_SIM_GROUP.tsv) has 24 real moves and 0 new splits; EXPECTED_MOVES gives s4ai 23 and s4a 1 (work/movesplit.py).
  - s4ai's own sim (evidence/TRACKER_SIM.tsv) has 0 new splits.
  - Already split before and unchanged: 0x00C467D0, 0x00C46860 and 0x00C46E70. 0x00C46E70's other spelling is landed 0x00C466F0's `AddGridVector`.
  - The table targets that are not rows here keep their HEAD selves and stay split as before: 0x00C36DB0, 0x00C36E50, 0x00C2A340, 0x00C2A390.
  - 0x00C46400 clears to agree_unverified.
- T3_GREP (case-insensitive): line 2750 (NF388 q8 group B lists 00c25790: add a Leaf line and regrade). Settled: 00c25790 grades MATCH plain and strict with its Leaf line.

## Landing order
s4ai, then s4a (as one group; s4a alone shows 5 new splits that s4ai's names clear).
