# Run q592 (NFB15): the Q59-2 port -- 0x00616580 find<long>, 0x0075D8B0 onto set<long>, and the const chain it forces

Serves account B (COORDINATION_LOG "0x00616580: thanks; B waits for the Q59-2 port"; queue `PRIORITY nfb15`, `acctB_b12a14` CHECK line,
`PRIORITY def60` / landing_def59_cb AGENT_NAME_FIXES). Q59-2 is moot since NFB1: `??$find@J@` (find<long>) now names only 0x00616580.

## Rows (4, all ACCEPT; tests PASS)
| row | old self | new self | grade (new ns / st; HEAD st) |
|---|---|---|---|
| 0x00616580 | `?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z` (made-up, no Leaf line) | STLport `_Rb_tree<long,...>::find<long>` const (QBE ... ABJ) | MATCH / MATCH; HEAD LEAF_MISMATCH |
| 0x0075D8B0 | `?IsCombatSplineValidForAnimAndThing@CTCCameraPointScriptedSpline@@QAE_NJPAVCThing@@@Z` | `...@@QBE_NJABVCThing@@@Z` (Ego_r 0x0076CB80 + FableWin 0x025CB000) | RELOCATION_MATCH / RELOCATION_MATCH; HEAD HEADER_POLICY |
| 0x0075C4F0 | `?IsCombatSpline@CTCCameraPointScriptedSpline@@QAE_NXZ` (descriptive) | `?IsCombatSpline@CTCCameraPointDefinitionBase@@QBE_NXZ` (Ego_r 0x0076AF40 + FableWin 0x024F4870) | RELOCATION_MATCH / RELOCATION_MATCH; HEAD HEADER_POLICY |
| 0x0085AFD0 | `??RCThingFilter_IsValidCombatSpline@@QBE_NPAVCThing@@@Z` | unchanged (binder port only) | RELOCATION_MATCH / HEADER_POLICY; HEAD HEADER_POLICY (R-NFB11-3) |

- **0x00616580:** the row is now the explicit instantiation on stlport/fable_map.h with FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY, the
  same model as the landed 0x00B2EB20 (find<unsigned long>). The body is unchanged (71 bytes, MATCH). Evidence for the name: every
  receiver is set<long> in Ego_r / FableWin (DEF59 q_b0082afa0, B_ANSWERS NFB12), every caller passes a long key, and STLport 4.6.1
  forwards _KT (_set.h 171-173 into _tree.h 457-459). There are 56 byte-identical copies with no ICF, so this address is one instance.
  Neither PDB lists the inline member template, so it takes the repo's STLport spelling (EXTRA_RULES 2026-11-20). The test is unchanged (its own model).
- **0x0075D8B0:** ported onto engine/CTCCameraPointScriptedSpline.h with the new add-only opt-in
  `FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST`:
  - Ego_r `set<long> ValidAnimList` at retail +0xC0, with a pinned offset assert;
  - the PDB member declaration (public const, `const CThing&`);
  - fable_map.h included under the macro.
  The set find goes through `FABLE_RETAIL_STLP_SET_FIND_TEMPLATE` + `FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE` (NFB14's stlport headers are
  used as they are; no stlport change). The call binds 0x00616580 by its new self, so the `?find@CAnimSet@@` slip line is deleted.
  Const-ness: both PDB sets give `QBE_NJABVCThing@@@Z` (NFB12 read it as const correctly), so the self is respelt. The new test models
  the const signature.
- **0x0075C4F0** (forced by the const respell: a const member cannot call the non-const stand-in):
  - Both PDB sets name it `?IsCombatSpline@CTCCameraPointDefinitionBase@@QBE_NXZ`. Its only retail caller is 0x0075D8B0, and the body is
    the type-7 + "CAMERA_POINT_COMBAT_SPLINE" test.
  - The descriptive_names line ("absent from Ego_r/FableWin") was wrong and is removed (DESCRIPTIVE_REMOVES.tsv).
  - Ported onto engine/CTCCameraPointGeneralCase.h:
    - `_VTABLE` / `_POINTTYPES`, so the compare uses CAMERA_POINT_TYPE_SCRIPTED_SPLINE (7, FableWin enum);
    - the new add-only opt-in `FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_ISCOMBATSPLINE`, a declaration only;
    - engine/CDefString.h `FABLE_RETAIL_CDEFSTRING_EQUALS`, as row 0x0064BFBA does.
  - The local CDefString / v00..v27 class models are gone.
- **0x0085AFD0:** binder only. The callee is declared with the PDB `const CThing&` and called with `*Thing` (the same pushed pointer).
  Its own self (the `?A0x` anonymous-namespace filter, queue line b1120p25E, tied to 0x0085B0D0) is not touched: FLAGS F-NFB15-1.
  Strict stays HEADER_POLICY exactly as at HEAD (local spline model), so under R-NFB11-3 it lands non-strict.

## Tables (reloc_bindings lines this run deletes / adds)
- delete `?find@CAnimSet@@QAE?AUCAnimSetIterator@@ABJ@Z 00616580 0075d8b0` (the Q59-2 slip line)
- delete `?IsCombatSpline@CTCCameraPointScriptedSpline@@QAE_NXZ 0075c4f0 0075d8b0`
- delete `?IsCombatSplineValidForAnimAndThing@CTCCameraPointScriptedSpline@@QBE_NJPAVCThing@@@Z 0075d8b0 0085afd0`
- add `?IsCombatSpline@CTCCameraPointDefinitionBase@@QBE_NXZ 0075c4f0 0075d8b0` and
  `?IsCombatSplineValidForAnimAndThing@CTCCameraPointScriptedSpline@@QBE_NJABVCThing@@@Z 0075d8b0 0085afd0`. These are the NF501 witness
  stage's two missing pairs. Without them the stage reports 2 of 4 rows missing a pair; with them, 0 of 4.
- No add for find<long> -> 0x00616580: B's line (witness 0x005FE840) already holds that pair, and a duplicate would make apply_table
  refuse the table. HAND_TABLE_CHANGES.tsv: none. reloc_bindings: 42,211 lines in main now, net -1 (3 deletes, 2 adds).
- SELF_SYMBOLS.tsv: all four rows (0x0085AFD0's symbol unchanged). relabel.tsv: 0x00616580 (module std::_Rb_tree<long, long, ...>, name
  find<long>) and 0x0075C4F0 (module CTCCameraPointDefinitionBase). DESCRIPTIVE_REMOVES.tsv: 0x0075C4F0. No catalog flag change (no
  CompilerFlags on any of the four). T3_PULL: none (no T3 line names these rows).

## Census (by retail call site, not by name)
The retail E8 sites calling 0x00616580 are:
- 0x005FEB1E / 0x005FEB5B / 0x005FEECA: B's 0x005FE840;
- 0x00616B7B: the uncalled set<long>::find<long> wrapper 0x00616B70, no row;
- 0x00637E51: IsGameMapActive 0x00637E40, no row;
- 0x006D134D / 0x006D1467 / 0x006D1734: A's 0x006D1250;
- 0x0075D8CF: this run;
- 0x0082B1D7 / 0x0082B1FB / 0x0082B378: B's unlanded 0x0082AFA0.

Compiled at HEAD, 0x006D1250 defines and calls `??$find@J@` (FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE). No landed object other
than the old 0x0075D8B0 references `?find@CAnimSet@@`, and no landed row binds 0x00616580 by the old CRetailTree_longkey self. That
spelling remains the self of 14 other addresses: FLAGS F-NFB15-2. Nothing else to port.

## Gates (evidence/)
- GRADE_{head,new}_{ns,st}.txt: as in the table above. GRADE_after_{ns,st}.txt (after tables, rows at their landed paths): the same,
  and no RELOC warning. The STANDIN_LEAF note on 0x0075C4F0 is the catalog module, which relabel.tsv fixes.
- RELSYM.txt: 0 problems.
- pk_new_*.tsv: no NEQ in any of the four objects.
  - 0x0075D8B0 gains pick-any `set<long>::find<long>`, `end`, `!=` and the iterator ctor. The set wrapper is EQ to retail 0x00616B70
    (`--addrs`, pk_new_0075d8b0_addrs.tsv); `??9_Rb_tree_base_iterator` is EQ at 0x0041C830; the others are NOADDR.
  - 0x00616580 gains its inline helpers (NOADDR) and EQ `_M_find` at 0x00614A10.
  - No `??_G` / `??_E` gained, so there is nothing for symeq.
- REGRADE_after_006d1250_005fe840.txt and pk_after_*.tsv: A's 0x006D1250 and B's 0x005FE840 regraded with the after tables are both
  RELOCATION_MATCH PASS with no warning. Their find<long> copy is EQ at 0x00616580 (sources a,b,c). 0x006D1250's pk is identical to HEAD's.
  0x005FE840's two NEQ are B's own (0x00429C53, 0x006182F0), unrelated to this run.
- HDRCHECK2.txt: both headers CHANGED with default=same and every pre-existing macro =same; only the new macro is DIFF.
  PPID_includers.txt: the 41 landed includers (src + tests) preprocess the same with the run headers; the positive control is DIFF for the
  two rows that define the new macros.
- PURITY.txt genuine x4 (HEAD and new). PPCHECK.txt: same x6 (worktree v main include trees).
- Tracker (x/trk_q592, run headers, rows and after tables, descriptive line removed): exactly EXPECTED_MOVES.tsv:
  - 0x00616580 split_unknown -> agree_std;
  - 0x0075C4F0 agree_descriptive -> agree_pdb;
  - 0x0075D8B0 split_unknown -> agree_pdb.
- Witness (WITNESS_summary.txt / WITNESS_control.txt): 0 of 4 rows miss a pair; control 3 / 3 reproduced.
- land_check_pre.txt stops only at the claim (NFB15's own PRIORITY nfb15 line). land_check_rest.txt PASS: holds (own claim skipped),
  results, stale (orig/ equals HEAD, head/payload fresh, HEAD graded and pk_head run).

## Headers (HEADERS/, add-only)
- engine/CTCCameraPointScriptedSpline.h: `FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST`, with three blocks: the fable_map.h
  include, the member + method, and `FABLE_STATIC_ASSERT_AT(103, offsetof(..., ValidAnimList) == 0xc0)`.
- engine/CTCCameraPointGeneralCase.h: `FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_ISCOMBATSPLINE` (declaration).
Both equal main's current file plus the block(s). Neither is NFB14's (stlport/*) or a not-yours header.

## Landing
Independent of NFB14's runs: no shared address, header or table line. Land after the coordinator's claim line for PRIORITY nfb15 is set
to done. Then B's 0x0082AFA0 can land with its find<long> -> 0x00616580 line, which is now the address's only spelling.
