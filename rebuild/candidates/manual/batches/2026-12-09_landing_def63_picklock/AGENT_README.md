# DEF63 run picklock (land_scripted, PRIORITY beh71 nb1): the NScript::CExpression_PicklockScript family onto a NEW engine/CExpression_PicklockScript.h

One of the 8 nB1 script Alloc families (the "Expression_Picklock" script, Alloc 0x00EEBD70), in the BEH70 run scripts + scaff form as one run (no
scaffolding intermediate). Same form as run steal (landed, `batches/2026-12-09_landing_def63_steal`), but the class had no header: this run adds it.

7 rows. Selves unchanged; code bytes unchanged.

| row | was | now |
|---|---|---|
| 0x00EEB780 `??0CExpression_PicklockScript` | its own class copy with a strong constructor (an LNK2005 pair with the Alloc) and a user-declared virtual destructor neither PDB has | thin row: `#include` the Alloc 0x00EEBD70 TU |
| 0x00EEB7A0 `?Init@CExpression_PicklockScript@NScript@@UAEXXZ` | row-local `NScript::CExpression_PicklockScript` (on CScriptBase, or an empty `{ }`) | `#include "engine/CExpression_PicklockScript.h"` |
| 0x00EEBCB0 `?RegisterMain@CExpression_PicklockScript@NScript@@UAEXXZ` | row-local `NScript::CExpression_PicklockScript` (on CScriptBase, or an empty `{ }`) | `#include "engine/CExpression_PicklockScript.h"` |
| 0x00EEBD40 `?SuspendableProcess@?$CSpawnedFunc@VCExpression_PicklockScript@NScript@@@@UAEXXZ` | row-local `NScript::CExpression_PicklockScript` (on CScriptBase, or an empty `{ }`) | `#include "engine/CExpression_PicklockScript.h"` |
| 0x00EEBD50 `??_G?$CSpawnedFunc@VCExpression_PicklockScript@NScript@@@@UAEPAXI@Z` | row-local `NScript::CExpression_PicklockScript` (on CScriptBase, or an empty `{ }`) | `#include "engine/CExpression_PicklockScript.h"` |
| 0x00EEBD70 Alloc | row-local class on CScriptBase with its own Game and its own out-of-line constructor definition (Option S, R48-1) | `FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE` + the NEW header; no constructor definition of its own |
| 0x00EEBDA0 `??_GCExpression_PicklockScript` | its own class copy with a strong constructor (an LNK2005 pair with the Alloc) | thin row: `#include` the Alloc 0x00EEBD70 TU |

## Not in this run (DEBT.tsv)
- 0x00EEB7B0 ?Main@CExpression_PicklockScript@NScript@@UAEXXZ stays on its row-local class (`class CExpression_PicklockScript : public CQuestScriptBase`, line 96, a base neither PDB gives); moving it onto the NEW header is a body re-port (DEBT.tsv).

## Header (HEADERS/engine/CExpression_PicklockScript.h, NEW)
- In the engine/CGlobal_ToggleTimeDisplayScript.h form: `#error` unless FABLE_RETAIL_NSCRIPT; the class on CLevelScriptNoMasterBase with the constructor in the
  class (out-of-line copy pick-any), static Alloc, RegisterMain / Main / Init (slots 1-3; slot 4 OnPersist is CScriptBase's 0x00CBD4E0, read from the
  retail vftable), the PDB's non-virtual extra method where it has one; plain `FABLE_STATIC_ASSERT` sizeof 0x44 (new assert).
- PDB: the first LF_BCLASS of NScript::CExpression_PicklockScript is CLevelScriptNoMasterBase in Ego_r.pdb and FableWin.pdb; Ego_r sizeof 88 = the base's (no members of
  its own); both mark the destructor compiler-generated (tools/pdbbase.sh, NOTES.md).
- hdrcheck2: `NEW    engine/CExpression_PicklockScript.h`.
- ppid (evidence/PPID_includers.txt): 0 landed includer(s) same, 0 DIFF (a new header: no landed includer before this run).

## Grades
- vland --recheck-landed new, strict and non-strict: all PASS. HEAD sources graded strict under the run's header overlay: 7 row(s) WARN SHARED_HEADER_AVAILABLE (they model the class locally) -> now PASS. Once the header lands, the family's rows left outside the run (DEBT) grade the same way under strict until they move.
- **Thin rows graded for real** (evidence/GRADE_after_*; tools/after.sh: every run row at its landed path, the run's tables): all PASS strict and non-strict (2 MATCH, 5 RELOCATION_MATCH). The thin rows' objects there are EQUAL to the ported Alloc object (evidence/OBJEQ.txt).
- No byte change: 0x00EEB7A0, 0x00EEBCB0, 0x00EEBD40, 0x00EEBD50 object-EQUAL HEAD. The Alloc's code bytes are unchanged (RELOCATION_MATCH both sides); its object now also
  carries the pick-any constructor / ??_G of the class and of CLevelScriptNoMasterBase.
- Catalog: none of the rows has CompilerFlags; tests unchanged (tests/ = orig/), Pass strings = catalog.

## Gates
| gate | result |
|---|---|
| probe | the ported Alloc TU alone (pk_all, --addrs): ??0CExpression_PicklockScript EQ at its ctor row, ??_GCExpression_PicklockScript EQ at its ??_G row, ??0 / ??_GCLevelScriptNoMasterBase EQ at 0x00CDD2F0 / 0x00CDD310 |
| pk (worktree, after objects v HEAD; evidence/PK_WORKTREE.txt) | 0 new NEQ; GAINED only the Alloc TU's copies |
| pk against main + this run's tables (evidence/PK_AFTER_MAIN.txt) | every gained copy EQ; NEQ lines: 2 (NEQ	00cdd4c0	??1CSpawnedFuncBase@@UAE@XZ) - each also NEQ in HEAD |
| relsym: 7 objects, 0 problems, 0 vftables unbound at the retail address | |
| purity / ppcheck | 00eeb780 genuine/genuine 00eeb7a0 genuine/genuine 00eebcb0 genuine/genuine 00eebd40 genuine/genuine 00eebd50 genuine/genuine 00eebd70 genuine/genuine 00eebda0 genuine/genuine / 14 same 0 DIFF |
| vtgate2 | after: ??_7?$CSpawnedFunc@VCExpression_PicklockScript@NScript@@@@6B@ retail vftable not found; ??_7CExpression_PicklockScript@NScript@@6B@ retail vftable not found; ??_7CLevelScriptNoMasterBase@@6B@ retail vftable not found / HEAD: ??_7?$CSpawnedFunc@VCExpression_PicklockScript@NScript@@@@6B@ retail vftable not found; ??_7CExpression_PicklockScript@NScript@@6B@ retail vftable not found (no-RTTI script vftables; ??_7CLevelScriptNoMasterBase is bound at 0x012C2F50) |
| tracker (main, tools/trkrunm.sh, HEADERS in the sandbox) | no moves |
| witness (compile-only, main sandbox) | rows with >= 1 missing pair: 0 of 7; add lines: 0 in 0 files; slot add lines: 0 in 0 files (distinct folded (symbol, target), none already a leaf add); control: {'reproduced': 2, 'reproduced_leaf': 2, 'table_lines': 2} |
| land_check pre | stops only at the DEF63 claim; lcrest PASS |

## Tables
- SELF_SYMBOLS: 7 lines (insert self lines where HEAD has none; the rest unchanged). RESULTS: 7 ACCEPT, full symbol twice.
- TABLE_CHANGES / HAND_TABLE_CHANGES / relabel / EXPECTED_MOVES / T3_PULL / CATALOG_CHANGES: empty. No reloc_bindings line deleted or respelt.
- The vftable line `??_7` of the class keeps its witness, the constructor row (a thin row now: its pick-any constructor stores the vptr; witness control reproduced it).
