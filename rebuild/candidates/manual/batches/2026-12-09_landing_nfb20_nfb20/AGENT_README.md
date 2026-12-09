# run nfb20 (agent NFB20, 2026-12-09): 0x00C10B30 is LHA::CEngine slot 0 SetHeadroomBits (R-NFB20-1, ACCEPTED; PRIORITY nfb20 / F-NFB17-1)

13 rows, all ACCEPT, RELOCATION_MATCH + test PASS non-strict. Strict: 0x00C10B30 goes LEAF_MISMATCH -> RELOCATION_MATCH PASS; the funclets stay
RELOCATION_MATCH. 0x00C13470 / 0x00C11D00 stay HEADER_POLICY under strict, exactly as at HEAD (local models; F-NFB17-2 is the follow-up).
Base: wt_BEH69 at d8ec75b989. Every file the run reads (the 13 sources, the header and the oracle tables) is identical in the main checkout.

## Name (R-NFB20-1, ruled by main 2026-12-09)
- 0x00C10B30 is slot 0 of the libpk engine vtable 0x012B2748 (dword read from the exe).
- Ego_r TPI LHA::CEngine 0x62cc0 and FableWin TPI 0x70bec both declare `void SetHeadroomBits(unsigned int)` at vftable offset 0
  (park50 receipts LHA_ABI.tsv). Slots 2 / 9 / 14 of the same table are already landed under their LHA::CEngine names
  (0x00C10A90 / 0x00C10D40 / 0x00C12E50).
- Retail chain: CSoundManagerLH::SetHeadroomBits 0x00A3E330 does `mov eax,[ecx+40h]; call [eax+18h]` (LHA::CSystem slot 6 GetEngine =
  CSoundSystem 0x00C0A590 `mov eax,[ecx+38h]`, the +0x38 manager that ~CSoundSystem destroys with 0x00C13470) and then `jmp [edx]`
  (engine slot 0) with the bits. Slot 5 0x00C0A570 (+0x60, GetMusicSystem) and slot 3 0x00C0A580 (+0x64, GetAtmosSystem) fit the
  same CSystem order.
- New self: `?SetHeadroomBits@CSoundEventManager@@UAEXI@Z`. Was the made-up `?Add@CEditControlCentre_00c10b30@@QAEXPAX@Z`.
- The class is the libpk light descriptive owner. DESCRIPTIVE_NAMES.tsv has 1 line, basis `style`, in the form of 0x00C10A90 / 0x00C10D40;
  it is ADDED (there is no line for 00c10b30 at HEAD).

## Rows
| row | self old -> new | change |
|---|---|---|
| 0x00C10B30 | ?Add@CEditControlCentre_00c10b30@@QAEXPAX@Z -> ?SetHeadroomBits@CSoundEventManager@@UAEXI@Z | Now on libpk/CSoundEventManager.h (polymorphic branch, the 0x00C10A90 macro set + the new opt-in); was a local padded class. The callee 0x00C1BED0 keeps its landed spelling `?Add@CTarget_00c10b30@@QAEXPAX@Z` through a view of the +0x7BC `Resources` pointer: it is outside this run, and libpk/CAudioResources.h is not in this agent's header set (FLAGS F-NFB20-1). The lock keeps `g_lock_0143bb14`, so no table line moves. Test unchanged (standalone model). |
| 0x01211452 | same respell (SELF_SYMBOLS) | The funclet of 0x00C10B30. The source only `#include`s the parent; the comment now names the parent. |
| 0x00C13470 | ??1 unchanged | Binder port: local model slot 0 `AddToWorld(void*)` -> `SetHeadroomBits(unsigned int)`. Its vftable COMDAT referenced an unbound `?AddToWorld@CSoundEventManager@@UAEXPAX@Z`; it now references the new self. Body unchanged. |
| 0x0121180A / 15 / 23 | unchanged | funclets of 0x00C13470, regraded with the parent (sources unchanged) |
| 0x00C11D00 | ??0 unchanged | Same binder port (local model slot 0). |
| 0x0121162E / 39 / 47 / 52 / 5D / 68 | unchanged | funclets of 0x00C11D00, regraded with the parent (sources unchanged) |

## Header (HEADERS/libpk/CSoundEventManager.h = $W's header + 6 lines, add-only)
- Opt-in `FABLE_RETAIL_CSOUNDEVENTMANAGER_SETHEADROOMBITS`, in the polymorphic (STREAMED_PASS23) branch:
  `#ifdef ... virtual void SetHeadroomBits(unsigned int); #else virtual void AddToWorld(void*); #endif`. This is the PLAYEVENT pattern.
  The default is unchanged.
- ppid (HEADERS/logs/ppid.txt, passing libpk/CSoundEventManager.h):
  - all 47 transitive includers (sources + tests) preprocess the same;
  - positive control: 0x00C10B30 DIFF. The other 12 rows are the same, since they do not include the header.
  - No landed file defines the macro.
- Static asserts are already pinned with FABLE_STATIC_ASSERT_AT, so nothing moves.

## Cut (closed under one name, R-NFB4-2)
- **Retail references to 0x00C10B30** (evidence/XREFS_00c10b30.txt): exactly one, the .rdata dword at 0x012B2748 (vtable slot 0). There
  are no E8/E9 calls.
- **Landed objects that reference slot 0:** only 0x00C13470 and 0x00C11D00 emit a CSoundEventManager vftable (grep of every source /
  include / oracle for AddToWorld: only these two sources; the tests that define AddToWorld are test fixtures, not witnesses). Both are in
  the run.
- **reloc_bindings:** no line has target 00c10b30. One line has witness 00c10b30: `?Add@CTarget_00c10b30@@QAEXPAX@Z 00c1bed0 00c10b30`.
  It is kept and reproduced (witness control).
- **self_symbols:** 00c10b30 and 01211452 are both respelt (SELF_SYMBOLS.tsv).
- **T3_PORT_QUEUE / UNMATCHED_ROWS:** no line names any of the 13 rows.

## Tables
- TABLE_CHANGES / HAND_TABLE_CHANGES: none. No reloc_bindings line is deleted or respelt.
  - The slot reference resolves through the self.
  - derive: 0 missing pairs, 0 add lines, 0 slot rows missing.
- SELF_SYMBOLS: 2 lines (replace). relabel: 00c10b30 CSoundEventManager SetHeadroomBits. DESCRIPTIVE_NAMES: 1 line (ADDED).
- CATALOG_CHANGES / T3_PULL: none.

## Gates (evidence/)
- **Grades:** GRADE_{head,new,after}_{ns,st}.txt. After = rows at landed paths + after tables: all 13 RELOCATION_MATCH PASS non-strict;
  strict as above.
- **relsym:** 18 problems at HEAD, 16 new (RELSYM_HEAD.txt / RELSYM.txt). Gone: the two `?AddToWorld@CSoundEventManager@@UAEXPAX@Z` UNDEFs
  in 0x00C13470 / 0x00C11D00. Nothing new. 0 vftables unbound at the retail address.
- **pk:**
  - 0x00C10B30 gains only the renamed `__ehhandler$?SetHeadroomBits...` stub and a `$L` label (R524-1 ehhandler rename-only: the same
    NOADDR static, 10 bytes).
  - Every other row: same NOADDR set as HEAD. No NEQ.
- **POST_SIM:** 0 holds. Its 01211452 leaf-line BAD is the known new/-grade artefact: the funclet `#include`s the HEAD parent path.
  POST_SIM_after.txt shows `# leaf ?SetHeadroomBits@CSoundEventManager@@UAEXI@Z` for both 00c10b30 and 01211452 in the after sandbox.
- **witness** (re-witness control on the after sandbox): 14 of 14 table lines reproduced; derive 0 missing of 13 rows (WITNESS_*).
- **Tracker** (TRACKER_MOVES.txt): 00c10b30 standin -> agree_descriptive; 01211452 standin -> agree_std. Exactly EXPECTED_MOVES.tsv.
- **purity:** 13 genuine / genuine. **passchk:** all 13 tests unchanged (HEAD tests print the catalog patterns).
- **land_check:**
  - pre stops only at the claim stage (claim NFB20 open).
  - lcrest (OWNCLAIM="PRIORITY nfb20") PASS: holds, results, stale (orig == HEAD, head payload fresh).
- symeq: no deleting destructor gained.
