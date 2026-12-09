# DEF63 run watch (land_scripted, PRIORITY beh71 nb1): the NScript::CGlobal_WatchForHeroDeathScript family onto a NEW engine/CGlobal_WatchForHeroDeathScript.h

One of the 8 nB1 script Alloc families (the "Global_WatchForHeroDeath" script, Alloc 0x00EE90A0), in the BEH70 run scripts + scaff form as one run (no
scaffolding intermediate). Same form as run steal (landed, `batches/2026-12-09_landing_def63_steal`), but the class had no header: this run adds it.

8 rows. Selves unchanged; code bytes unchanged.

| row | was | now |
|---|---|---|
| 0x00EE8E80 `??0CGlobal_WatchForHeroDeathScript` | its own class copy with a strong constructor (an LNK2005 pair with the Alloc) and a user-declared virtual destructor neither PDB has | thin row: `#include` the Alloc 0x00EE90A0 TU |
| 0x00EE8EA0 `?Init@CGlobal_WatchForHeroDeathScript@NScript@@UAEXXZ` | row-local `NScript::CGlobal_WatchForHeroDeathScript` (on CScriptBase, or an empty `{ }`) | `#include "engine/CGlobal_WatchForHeroDeathScript.h"` |
| 0x00EE8EB0 `?RegisterMain@CGlobal_WatchForHeroDeathScript@NScript@@UAEXXZ` | row-local `NScript::CGlobal_WatchForHeroDeathScript` (on CScriptBase, or an empty `{ }`) | `#include "engine/CGlobal_WatchForHeroDeathScript.h"` |
| 0x00EE8F40 `?SuspendableProcess@?$CSpawnedFunc@VCGlobal_WatchForHeroDeathScript@NScript@@@@UAEXXZ` | row-local `NScript::CGlobal_WatchForHeroDeathScript` (on CScriptBase, or an empty `{ }`) | `#include "engine/CGlobal_WatchForHeroDeathScript.h"` |
| 0x00EE8F50 `?Main@CGlobal_WatchForHeroDeathScript@NScript@@UAEXXZ` | row-local `NScript::CGlobal_WatchForHeroDeathScript` (on CScriptBase, or an empty `{ }`) | `#include "engine/CGlobal_WatchForHeroDeathScript.h"` |
| 0x00EE9080 `??_G?$CSpawnedFunc@VCGlobal_WatchForHeroDeathScript@NScript@@@@UAEPAXI@Z` | row-local `NScript::CGlobal_WatchForHeroDeathScript` (on CScriptBase, or an empty `{ }`) | `#include "engine/CGlobal_WatchForHeroDeathScript.h"` |
| 0x00EE90A0 Alloc | row-local class on CScriptBase with its own Game and its own out-of-line constructor definition (Option S, R48-1) | `FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE` + the NEW header; no constructor definition of its own |
| 0x00EE90D0 `??_GCGlobal_WatchForHeroDeathScript` | its own class copy with a strong constructor (an LNK2005 pair with the Alloc) | thin row: `#include` the Alloc 0x00EE90A0 TU |

## Not in this run (DEBT.tsv)
- 0x00EE8FE0 ?WatchForHeroDeath@CGlobal_WatchForHeroDeathScript@NScript@@QAEXXZ stays on its row-local `struct CGlobal_WatchForHeroDeathScript : CScriptBase_Retail` (a local CScriptBase stand-in, line 45); the NEW header declares it; moving it is a body re-port (DEBT.tsv).

## Header (HEADERS/engine/CGlobal_WatchForHeroDeathScript.h, NEW)
- In the engine/CGlobal_ToggleTimeDisplayScript.h form: `#error` unless FABLE_RETAIL_NSCRIPT; the class on CLevelScriptNoMasterBase with the constructor in the
  class (out-of-line copy pick-any), static Alloc, RegisterMain / Main / Init (slots 1-3; slot 4 OnPersist is CScriptBase's 0x00CBD4E0, read from the
  retail vftable), the PDB's non-virtual extra method where it has one; plain `FABLE_STATIC_ASSERT` sizeof 0x44 (new assert).
- PDB: the first LF_BCLASS of NScript::CGlobal_WatchForHeroDeathScript is CLevelScriptNoMasterBase in Ego_r.pdb and FableWin.pdb; Ego_r sizeof 88 = the base's (no members of
  its own); both mark the destructor compiler-generated (tools/pdbbase.sh, NOTES.md).
- hdrcheck2: `NEW    engine/CGlobal_WatchForHeroDeathScript.h`.
- ppid (evidence/PPID_includers.txt): 0 landed includer(s) same, 0 DIFF (a new header: no landed includer before this run).

## Grades
- vland --recheck-landed new, strict and non-strict: all PASS. HEAD sources graded strict under the run's header overlay: 8 row(s) WARN SHARED_HEADER_AVAILABLE (they model the class locally) -> now PASS. Once the header lands, the family's rows left outside the run (DEBT) grade the same way under strict until they move.
- **Thin rows graded for real** (evidence/GRADE_after_*; tools/after.sh: every run row at its landed path, the run's tables): all PASS strict and non-strict (2 MATCH, 6 RELOCATION_MATCH). The thin rows' objects there are EQUAL to the ported Alloc object (evidence/OBJEQ.txt).
- No byte change: 0x00EE8EA0, 0x00EE8EB0, 0x00EE8F40, 0x00EE8F50, 0x00EE9080 object-EQUAL HEAD. The Alloc's code bytes are unchanged (RELOCATION_MATCH both sides); its object now also
  carries the pick-any constructor / ??_G of the class and of CLevelScriptNoMasterBase.
- Catalog: none of the rows has CompilerFlags; tests unchanged (tests/ = orig/), Pass strings = catalog.

## Gates
| gate | result |
|---|---|
| probe | the ported Alloc TU alone (pk_all, --addrs): ??0CGlobal_WatchForHeroDeathScript EQ at its ctor row, ??_GCGlobal_WatchForHeroDeathScript EQ at its ??_G row, ??0 / ??_GCLevelScriptNoMasterBase EQ at 0x00CDD2F0 / 0x00CDD310 |
| pk (worktree, after objects v HEAD; evidence/PK_WORKTREE.txt) | 0 new NEQ; GAINED only the Alloc TU's copies |
| pk against main + this run's tables (evidence/PK_AFTER_MAIN.txt) | every gained copy EQ; NEQ lines: 3 (NEQ	00cdd4c0	??1CSpawnedFuncBase@@UAE@XZ) - each also NEQ in HEAD |
| relsym: 8 objects, 0 problems, 0 vftables unbound at the retail address | |
| purity / ppcheck | 00ee8e80 genuine/genuine 00ee8ea0 genuine/genuine 00ee8eb0 genuine/genuine 00ee8f40 genuine/genuine 00ee8f50 genuine/genuine 00ee9080 genuine/genuine 00ee90a0 genuine/genuine 00ee90d0 genuine/genuine / 16 same 0 DIFF |
| vtgate2 | after: ??_7?$CSpawnedFunc@VCGlobal_WatchForHeroDeathScript@NScript@@@@6B@ retail vftable not found; ??_7CGlobal_WatchForHeroDeathScript@NScript@@6B@ retail vftable not found; ??_7CLevelScriptNoMasterBase@@6B@ retail vftable not found / HEAD: ??_7?$CSpawnedFunc@VCGlobal_WatchForHeroDeathScript@NScript@@@@6B@ retail vftable not found; ??_7CGlobal_WatchForHeroDeathScript@NScript@@6B@ retail vftable not found (no-RTTI script vftables; ??_7CLevelScriptNoMasterBase is bound at 0x012C2F50) |
| tracker (main, tools/trkrunm.sh, HEADERS in the sandbox) | no moves |
| witness (compile-only, main sandbox) | rows with >= 1 missing pair: 0 of 8; add lines: 0 in 0 files; slot add lines: 0 in 0 files (distinct folded (symbol, target), none already a leaf add); control: {'reproduced': 3, 'reproduced_leaf': 3, 'table_lines': 3} |
| land_check pre | stops only at the DEF63 claim; lcrest PASS |

## Tables
- SELF_SYMBOLS: 8 lines (insert self lines where HEAD has none; the rest unchanged). RESULTS: 8 ACCEPT, full symbol twice.
- TABLE_CHANGES / HAND_TABLE_CHANGES / relabel / EXPECTED_MOVES / T3_PULL / CATALOG_CHANGES: empty. No reloc_bindings line deleted or respelt.
- The vftable line `??_7` of the class keeps its witness, the constructor row (a thin row now: its pick-any constructor stores the vptr; witness control reproduced it).
