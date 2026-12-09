# DEF63 run follow (land_scripted, PRIORITY beh71 nb1): the NScript::CExpression_FollowScript family onto a NEW engine/CExpression_FollowScript.h

One of the 8 nB1 script Alloc families (the "Expression_Follow" script, Alloc 0x00EEA3E0), in the BEH70 run scripts + scaff form as one run (no
scaffolding intermediate). Same form as run steal (landed, `batches/2026-12-09_landing_def63_steal`), but the class had no header: this run adds it.

7 rows. Selves unchanged; code bytes unchanged.

| row | was | now |
|---|---|---|
| 0x00EE9F50 `??0CExpression_FollowScript` | its own class copy with a strong constructor (an LNK2005 pair with the Alloc) and a user-declared virtual destructor neither PDB has | thin row: `#include` the Alloc 0x00EEA3E0 TU |
| 0x00EE9F70 `?Init@CExpression_FollowScript@NScript@@UAEXXZ` | row-local `NScript::CExpression_FollowScript` (on CScriptBase, or an empty `{ }`) | `#include "engine/CExpression_FollowScript.h"` |
| 0x00EE9F80 `?RegisterMain@CExpression_FollowScript@NScript@@UAEXXZ` | row-local `NScript::CExpression_FollowScript` (on CScriptBase, or an empty `{ }`) | `#include "engine/CExpression_FollowScript.h"` |
| 0x00EEA010 `?SuspendableProcess@?$CSpawnedFunc@VCExpression_FollowScript@NScript@@@@UAEXXZ` | row-local `NScript::CExpression_FollowScript` (on CScriptBase, or an empty `{ }`) | `#include "engine/CExpression_FollowScript.h"` |
| 0x00EEA3C0 `??_G?$CSpawnedFunc@VCExpression_FollowScript@NScript@@@@UAEPAXI@Z` | row-local `NScript::CExpression_FollowScript` (on CScriptBase, or an empty `{ }`) | `#include "engine/CExpression_FollowScript.h"` |
| 0x00EEA3E0 Alloc | row-local class on CScriptBase with its own Game and its own out-of-line constructor definition (Option S, R48-1) | `FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE` + the NEW header; no constructor definition of its own |
| 0x00EEA410 `??_GCExpression_FollowScript` | its own class copy with a strong constructor (an LNK2005 pair with the Alloc) | thin row: `#include` the Alloc 0x00EEA3E0 TU |

## Not in this run (DEBT.tsv)
- 0x00EEA020 ?Main@CExpression_FollowScript@NScript@@UAEXXZ stays on its row-local class (line 76: `class CExpression_FollowScript : public CLevelScriptBase<CQ_SunnyvaleMasterData>`, a base neither PDB gives); moving it onto the NEW header is a body re-port (DEBT.tsv).
- 0x00EEA240 ?FollowThread@CExpression_FollowScript@NScript@@QAEXXZ: no landed row (declared in the NEW header from the PDB).

## Header (HEADERS/engine/CExpression_FollowScript.h, NEW)
- In the engine/CGlobal_ToggleTimeDisplayScript.h form: `#error` unless FABLE_RETAIL_NSCRIPT; the class on CLevelScriptNoMasterBase with the constructor in the
  class (out-of-line copy pick-any), static Alloc, RegisterMain / Main / Init (slots 1-3; slot 4 OnPersist is CScriptBase's 0x00CBD4E0, read from the
  retail vftable), the PDB's non-virtual extra method where it has one; plain `FABLE_STATIC_ASSERT` sizeof 0x44 (new assert).
- PDB: the first LF_BCLASS of NScript::CExpression_FollowScript is CLevelScriptNoMasterBase in Ego_r.pdb and FableWin.pdb; Ego_r sizeof 88 = the base's (no members of
  its own); both mark the destructor compiler-generated (tools/pdbbase.sh, NOTES.md).
- hdrcheck2: `NEW    engine/CExpression_FollowScript.h`.
- ppid (evidence/PPID_includers.txt): 0 landed includer(s) same, 0 DIFF (a new header: no landed includer before this run).

## Grades
- vland --recheck-landed new, strict and non-strict: all PASS. HEAD sources graded strict under the run's header overlay: 7 row(s) WARN SHARED_HEADER_AVAILABLE (they model the class locally) -> now PASS. Once the header lands, the family's rows left outside the run (DEBT) grade the same way under strict until they move.
- **Thin rows graded for real** (evidence/GRADE_after_*; tools/after.sh: every run row at its landed path, the run's tables): all PASS strict and non-strict (2 MATCH, 5 RELOCATION_MATCH). The thin rows' objects there are EQUAL to the ported Alloc object (evidence/OBJEQ.txt).
- No byte change: 0x00EE9F70, 0x00EE9F80, 0x00EEA010, 0x00EEA3C0 object-EQUAL HEAD. The Alloc's code bytes are unchanged (RELOCATION_MATCH both sides); its object now also
  carries the pick-any constructor / ??_G of the class and of CLevelScriptNoMasterBase.
- Catalog: none of the rows has CompilerFlags; tests unchanged (tests/ = orig/), Pass strings = catalog.

## Gates
| gate | result |
|---|---|
| probe | the ported Alloc TU alone (pk_all, --addrs): ??0CExpression_FollowScript EQ at its ctor row, ??_GCExpression_FollowScript EQ at its ??_G row, ??0 / ??_GCLevelScriptNoMasterBase EQ at 0x00CDD2F0 / 0x00CDD310 |
| pk (worktree, after objects v HEAD; evidence/PK_WORKTREE.txt) | 0 new NEQ; GAINED only the Alloc TU's copies |
| pk against main + this run's tables (evidence/PK_AFTER_MAIN.txt) | every gained copy EQ; NEQ lines: 2 (NEQ	00cdd4c0	??1CSpawnedFuncBase@@UAE@XZ) - each also NEQ in HEAD |
| relsym: 7 objects, 0 problems, 0 vftables unbound at the retail address | |
| purity / ppcheck | 00ee9f50 genuine/genuine 00ee9f70 genuine/genuine 00ee9f80 genuine/genuine 00eea010 genuine/genuine 00eea3c0 genuine/genuine 00eea3e0 genuine/genuine 00eea410 genuine/genuine / 14 same 0 DIFF |
| vtgate2 | after: ??_7?$CSpawnedFunc@VCExpression_FollowScript@NScript@@@@6B@ retail vftable not found; ??_7CExpression_FollowScript@NScript@@6B@ retail vftable not found; ??_7CLevelScriptNoMasterBase@@6B@ retail vftable not found / HEAD: ??_7?$CSpawnedFunc@VCExpression_FollowScript@NScript@@@@6B@ retail vftable not found; ??_7CExpression_FollowScript@NScript@@6B@ retail vftable not found (no-RTTI script vftables; ??_7CLevelScriptNoMasterBase is bound at 0x012C2F50) |
| tracker (main, tools/trkrunm.sh, HEADERS in the sandbox) | no moves |
| witness (compile-only, main sandbox) | rows with >= 1 missing pair: 0 of 7; add lines: 0 in 0 files; slot add lines: 0 in 0 files (distinct folded (symbol, target), none already a leaf add); control: {'reproduced': 2, 'reproduced_leaf': 2, 'table_lines': 2} |
| land_check pre | stops only at the DEF63 claim; lcrest PASS |

## Tables
- SELF_SYMBOLS: 7 lines (insert self lines where HEAD has none; the rest unchanged). RESULTS: 7 ACCEPT, full symbol twice.
- TABLE_CHANGES / HAND_TABLE_CHANGES / relabel / EXPECTED_MOVES / T3_PULL / CATALOG_CHANGES: empty. No reloc_bindings line deleted or respelt.
- The vftable line `??_7` of the class keeps its witness, the constructor row (a thin row now: its pick-any constructor stores the vptr; witness control reproduced it).
