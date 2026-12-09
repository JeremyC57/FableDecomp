# run to4 (agent DEF76, 2026-12-09): 0x009E2560 CPersistTraitsSLONG::TransferOut, part 4 of 4: the five TransferOut_009e2560 binders (three TransferMap binders held)

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 0 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at 02a2b04326.
Rows (5; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 004aa340 0077fdc0 007b41a0 00cdcc00 00cdcf60.

| row | self (old = new) | change |
|---|---|---|
| 0x004AA340 | `?TransferOut@?$CPersistContext_TransferableComponent@W4ESaveType@CWorld@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOut_009e2560` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x0077FDC0 | `?TransferOut@?$CPersistContext_TransferableComponent@W4EHeroCentreDoorType@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOut_009e2560` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x007B41A0 | `?TransferOut@CTransferableLong_009e2560@@UAEXPAVCPersistContext@@J@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOut_009e2560` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x00CDCC00 | `?TransferOut@CTransferableLong_009e2560@@UAEXPAVCPersistContext@@J@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOut_009e2560` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x00CDCF60 | `?TransferOut@CTransferableLong_009e2560@@UAEXPAVCPersistContext@@J@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOut_009e2560` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |

## What
0x009E2560 is `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z: Ego_r.pdb + FableWin.pdb S_PUB32, evidence/PDB_names.txt; a static __fastcall member: context ecx, out edx, the value pushed by reference; already bound by 17 landed objects, table witness 0x00566360). Thirty landed rows still called it through six free stand-in spellings (compile census, evidence/CENSUS_compile.txt); runs to1..to4 respell twenty-seven (three are held, below). In each row the stand-in declaration is replaced by `#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY` / `#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT` / `#include "engine/CPersistTraits.h"` (the existing opt-ins of the shared header; no header change) and each call becomes `CPersistTraitsSLONG::TransferOut(context, out, value)`: pointer arguments become the references they point at (same code), the `long` local is passed by const reference.
This run: the five `TransferOut_009e2560(CPersistContext*, long, long*)` binders (0x004AA340 0x0077FDC0 0x007B41A0 0x00CDCC00 0x00CDCF60; in the last three the row's stand-in self takes the out string as `long name`, passed on as `*(CCharString*)name`). One table line deleted (witness 0x004AA340). Tests are self-contained: unchanged, not shipped.
- Left out (HELD): the three `TransferOutLong_009e2560` binders, the CPersistContext::TransferMap instances 0x00463334 0x00475026 0x0047550F. land_check pre holds 0x00475026 on T3 nf291 (lines for 0x0043151D / 0x004314C8 name it as a live stand-in binder), RN75-3; the trio shares one table line (witness 0x00463334), so it goes as one later run. Their respelled sources graded RELOCATION_MATCH PASS and are kept in the agent dir x/keep/to4_tmap/. Consequence: one stand-in line stays at 0x009E2560, T3 nf303 0x009E2560 is not resolved by to1..to4, no T3_PULL.

## Evidence / inference
- evidence/CENSUS_compile.txt: all 106 landed sources naming any 0x009E2560 spelling, compiled at HEAD, object symbols: 30 objects reference a stand-in (TransferOutLong pointer form 15, reference form 5, TransferOut_009e2560 5, TransferOutLong_009e2560 3, AppendIntegerText_009e2560 1, @Transfer_9e2560@12 1), 17 the PDB symbol, the self row defines `?AppendLongToString@@YIXPAXAAVCCharString@@ABJ@Z`. evidence/CENSUS_only_binder.txt is the identifier grep; its six extra files (00cdcdb0 00e38f60 00e9e400 00eb6730 00eb68e0 00f2d660) name an old identifier in comments only and reference the PDB symbol.
- evidence/NEWOBJ_symbols.txt: every new object references the PDB symbol and no stand-in. evidence/COPYCMP_head_new.txt: HEAD object v new object per row.
- Inferred: that no source outside the 106 binds a further spelling (the table has exactly the six stand-in lines, the PDB line and no other at the address).

## Not done / inherited (identical at HEAD)
- The self row 0x009E2560 still defines `?AppendLongToString@@YIXPAXAAVCCharString@@ABJ@Z` (held: target of T3 nf303 0x009E2560, RN75-3), so the address stays split and queue lines 670 / 1783 stay partial until it is respelled.
- Row-local models, stand-in self spellings (e.g. CTransferableLong_009e2560, the free CPersistContext_TransferableComponent_TransferOut of 0x0057F95E, bare `TransferOut` Leaf lines) and every WARN are HEAD's; only the callee changes.

## Table (TABLE_CHANGES, 1 lines: 1 deletes, 0 adds)
- delete `?TransferOut_009e2560@@YIXPAVCPersistContext@@JPAJ@Z` -> 009e2560 (witness 004aa340)
- Census before the deletes: evidence/CENSUS_compile.txt (compile census at HEAD, object symbols) and evidence/CENSUS_only_binder.txt (identifier grep, worktree and main).

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 5, new 5, after 5 of 5 rows. Strict: head 2, new 2; verdict lines DIFFERENT at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 5 objects, 0 problems, 0 vftables unbound at the retail address`; new `relsym: 5 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 5 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 0 distinct NEQ. postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 004aa340 genuine/genuine 0077fdc0 genuine/genuine 007b41a0 genuine/genuine 00cdcc00 genuine/genuine 00cdcf60 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 5 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'table_lines': 0}; missing pairs: 0.
- Tracker (main, fresh before): .
