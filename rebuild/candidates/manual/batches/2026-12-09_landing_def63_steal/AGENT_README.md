# DEF63 run steal (land_scripted, PRIORITY beh71 nb1): the NScript::CExpression_StealScript family onto CLevelScriptNoMasterBase

The first of the 8 nB1 script Alloc families (DEF62's NOTES: the cheapest, since it already had engine/CExpression_StealScript.h). One run in
the BEH70 run scripts + scaff form; Steal has no scaffolding intermediate, so it is a single run.

7 rows. Selves unchanged; code bytes unchanged.

| row | was | now |
|---|---|---|
| 0x00EEC390 Alloc | header default path (CScriptBase + its own Game) and its own out-of-line constructor definition (Option S, R48-1) | `FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE` + the new opt-in `FABLE_RETAIL_CEXPRESSION_STEALSCRIPT_NOMASTERBASE`; no constructor definition of its own |
| 0x00EEBDC0 ??0CExpression_StealScript | its own strong constructor (and a user-declared `virtual ~CExpression_StealScript()` that neither PDB has: both mark it compiler-generated) | thin row: `#include` the Alloc 0x00EEC390 TU |
| 0x00EEC3C0 ??_GCExpression_StealScript | its own class copy with a strong constructor (an LNK2005 pair with 0x00EEBDC0 / the Alloc) | thin row of the Alloc 0x00EEC390 TU |
| 0x00EEBDE0 Init, 0x00EEC2D0 RegisterMain, 0x00EEC360 / 0x00EEC370 CSpawnedFunc<..> SuspendableProcess / ??_G | row-local `NScript::CExpression_StealScript` (on CScriptBase, or an empty `{ }`) | `#define FABLE_RETAIL_CEXPRESSION_STEALSCRIPT_NOMASTERBASE` + `#include "engine/CExpression_StealScript.h"` |

## Not in this run: Main 0x00EEBDF0 (DEBT)
- It already includes the header (default path). The move onto the opt-in is one `#define` line; ported and graded the same as HEAD
  (RELOCATION_MATCH strict, object EQUAL HEAD; source in $A/held/steal_main/).
- It was dropped from the run because land_check pre's screen stops on its landed test: line 222 of
  `rebuild/tests/00/ee/NScriptCExpressionStealScript_Main_00eebdf0_test.cpp` has an 80-character `"000...0"` string literal (the HEX_RUN rule),
  and that text is also in orig/ and head/payload.json. Pre-existing; any run that carries this row trips it. See DEBT.tsv / FLAGS.tsv.

## Header (HEADERS/engine/CExpression_StealScript.h, add-only)
- New opt-in `FABLE_RETAIL_CEXPRESSION_STEALSCRIPT_NOMASTERBASE`, in the `FABLE_RETAIL_CEXPRESSION_PICKPOCKETSCRIPT_NOMASTERBASE` form: the class on
  CLevelScriptNoMasterBase with the constructor in the class, Alloc / RegisterMain / Main / Init. The `#else` branch is the HEAD class unchanged.
- The one plain `FABLE_STATIC_ASSERT` (line 32 at HEAD) moved below the block, so it is pinned `FABLE_STATIC_ASSERT_AT(32, ...)`.
- Evidence (PDB): the first LF_BCLASS of NScript::CExpression_StealScript is CLevelScriptNoMasterBase in Ego_r.pdb (field list 0x13323, base 0xDCB4)
  and FableWin.pdb (0x134DD, base 0xDBD9); Ego_r sizeof 88 = the base's 88 (no own members; retail 0x44). Both mark the destructor compiler-generated.
- hdrcheck2 (evidence/hdrcheck2.txt): CHANGED; every macro `same` (the bare default and the new macro alone stop at the header's own `#error`, as
  for every NScript header); FABLE_RETAIL_NSCRIPT=same.
- ppid (evidence/PPID_includers.txt): the 2 landed includers (0x00EEC390, 0x00EEBDF0) preprocess identically against HEAD sources; 0x00CD52D0
  only names the class (no include). Controls: the ported rows DIFF; the two thin rows `same` (ppid's tree keeps the worktree src/).

## Grades
- vland --recheck-landed (evidence/GRADE_*; these logs also carry 0x00EEBDF0, graded before it was dropped): new strict and non-strict, all 7 PASS
  (2 MATCH, 5 RELOCATION_MATCH), 0 WARN. HEAD strict: 6 of them HEADER_POLICY (SHARED_HEADER_AVAILABLE engine/CExpression_StealScript.h) -> now PASS.
- **Thin rows graded for real** (evidence/GRADE_after_*): tools/after.sh builds a symlink sandbox with every run row at its landed path (so
  `../src/compiled/00/ee/NScriptCExpressionStealScript_Alloc_00eec390.cpp` resolves to the PORTED Alloc) and the run's tables; all 7 PASS strict and
  non-strict. The thin rows' objects there are EQUAL to the ported Alloc object (objeq).
- No byte change: Init / RegisterMain / the two CSpawnedFunc rows are object-EQUAL HEAD (evidence/OBJEQ_head_v_new.txt). The Alloc's code bytes
  are unchanged (RELOCATION_MATCH both sides); its object now also carries the pick-any constructor / ??_G of the class and of
  CLevelScriptNoMasterBase.
- Catalog: none of the 7 rows has CompilerFlags; Pass strings unchanged (tests = orig).

## Gates
| gate | result |
|---|---|
| probe | the ported Alloc TU alone (pk_all, --addrs = the run's selves): ??0CExpression_StealScript EQ at 0x00EEBDC0, ??_GCExpression_StealScript EQ at 0x00EEC3C0, ??0 / ??_GCLevelScriptNoMasterBase EQ at 0x00CDD2F0 / 0x00CDD310 |
| pk (worktree, after objects v HEAD) | GAINED only the Alloc TU's copies: ??0 / ??_G CLevelScriptNoMasterBase EQ, ??1CLevelScriptNoMasterBase NOADDR, the Alloc EQ (thin rows); 0 new NEQ |
| pk against main + this run's tables (evidence/PK_AFTER_MAIN.txt, tools/pkam.sh) | every gained copy EQ; the only NEQ are pre-existing: ??1CSpawnedFuncBase (0x00CDD4C0) in RegisterMain and CSpawnedFunc ??_G, the same in HEAD's objects |
| relsym | 0 problems |
| purity / ppcheck | genuine x7 / 16 same |
| vtgate2 | BAD only for the no-RTTI script vftables (`retail vftable not found`): ??_7CExpression_StealScript as HEAD, plus ??_7CLevelScriptNoMasterBase in the Alloc TU (bound at 0x012C2F50, witness 0x00CDD2F0), as BEH70's scaff Allocs |
| tracker (main, tools/trkrunm.sh; HEADERS in the sandbox) | no moves (all 8 addresses agree_pdb before and after) |
| witness (compile-only, on the main sandbox) | 0 rows with a missing pair, 0 add lines; control: both table lines the rows witness reproduced (??_7CExpression_StealScript from 0x00EEBDC0 now a thin row, ??_7 CSpawnedFunc from 0x00EEC2D0). One slot add proposed for 0x00EEBDF0 (??_ECScriptGameResourceObjectMovieBase, rtti_conflict): pre-existing, Main not in the run, not taken |
| land_check pre | screen / stale / results OK; stops at the DEF63 claim (as for every agent run). lcrest PASS |

## Tables
- SELF_SYMBOLS: 7 lines (6 insert self lines for addresses with none at HEAD, 0x00EEC390 unchanged). RESULTS: 7 ACCEPT, full symbol twice.
- TABLE_CHANGES / HAND_TABLE_CHANGES / relabel / EXPECTED_MOVES / T3_PULL / CATALOG_CHANGES: empty. No reloc_bindings line deleted or respelt.
- No `// Pass:` change: tests/ = orig/.
