# run to1 (agent DEF76, 2026-12-09): 0x009E2560 CPersistTraitsSLONG::TransferOut, part 1 of 4: seven binders of three free stand-in spellings

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 0 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at 02a2b04326.
Rows (7; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 0040e910 0040f970 004b8680 00685860 007ad7d0 006859f0 0057f95e.

| row | self (old = new) | change |
|---|---|---|
| 0x0040E910 | `?TransferOut@?$CPersistContext_TransferableComponent@J@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x0040F970 | `?TransferOut@?$CPersistContext_TransferableComponent@K@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x004B8680 | `?TransferOut@?$CPersistContext_TransferableComponent@W4ENumAcceptedBoasts@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x00685860 | `?TransferOut@?$CPersistContext_TransferableComponent@W4EOpinionAttitudeType@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x007AD7D0 | `?TransferOut@?$CPersistContext_TransferableComponent@W4EScriptingStateGroups@@@@UAEXAAVCPersistContext@@AAVCCharString@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x006859F0 | `?TransferOut@?$CPersistTraits@VCOpinionTransientOffset@@@@QAEXPAVCPersistContext@@AAVCCharString@@ABVCOpinionTransientOffset@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `AppendIntegerText_009e2560` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x0057F95E | `?CPersistContext_TransferableComponent_TransferOut@@YIXPAUCPersistContext_TransferableComponent@@HPAVCPersistContext@@PAVCCharString@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `Transfer_9e2560` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |

## What
0x009E2560 is `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z: Ego_r.pdb + FableWin.pdb S_PUB32, evidence/PDB_names.txt; a static __fastcall member: context ecx, out edx, the value pushed by reference; already bound by 17 landed objects, table witness 0x00566360). Thirty landed rows still called it through six free stand-in spellings (compile census, evidence/CENSUS_compile.txt); runs to1..to4 respell all thirty. In each row the stand-in declaration is replaced by `#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY` / `#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT` / `#include "engine/CPersistTraits.h"` (the existing opt-ins of the shared header; no header change) and each call becomes `CPersistTraitsSLONG::TransferOut(context, out, value)`: pointer arguments become the references they point at (same code), the `long` local is passed by const reference.
This run: the five reference-form `TransferOutLong(CPersistContext&, CCharString&, long*)` binders (0x0040E910 0x0040F970 0x004B8680 0x00685860 0x007AD7D0; table line witness 0x007AD7D0), `AppendIntegerText_009e2560` (0x006859F0; its four `int number` locals become `long number`, the type the PDB reference takes) and the C-linkage `@Transfer_9e2560@12` (0x0057F95E; its `ETextAlignement v` local, a typedef of int, becomes `long v`). Three table lines deleted. Tests are self-contained models: unchanged, not shipped.

## Evidence / inference
- evidence/CENSUS_compile.txt: all 106 landed sources naming any 0x009E2560 spelling, compiled at HEAD, object symbols: 30 objects reference a stand-in (TransferOutLong pointer form 15, reference form 5, TransferOut_009e2560 5, TransferOutLong_009e2560 3, AppendIntegerText_009e2560 1, @Transfer_9e2560@12 1), 17 the PDB symbol, the self row defines `?AppendLongToString@@YIXPAXAAVCCharString@@ABJ@Z`. evidence/CENSUS_only_binder.txt is the identifier grep; its six extra files (00cdcdb0 00e38f60 00e9e400 00eb6730 00eb68e0 00f2d660) name an old identifier in comments only and reference the PDB symbol.
- evidence/NEWOBJ_symbols.txt: every new object references the PDB symbol and no stand-in. evidence/COPYCMP_head_new.txt: HEAD object v new object per row.
- Inferred: that no source outside the 106 binds a further spelling (the table has exactly the six stand-in lines, the PDB line and no other at the address).

## Not done / inherited (identical at HEAD)
- The self row 0x009E2560 still defines `?AppendLongToString@@YIXPAXAAVCCharString@@ABJ@Z` (held: target of T3 nf303 0x009E2560, RN75-3), so the address stays split and queue lines 670 / 1783 stay partial until it is respelled.
- Row-local models, stand-in self spellings (e.g. CTransferableLong_009e2560, the free CPersistContext_TransferableComponent_TransferOut of 0x0057F95E, bare `TransferOut` Leaf lines) and every WARN are HEAD's; only the callee changes.

## Table (TABLE_CHANGES, 3 lines: 3 deletes, 0 adds)
- delete `?TransferOutLong@@YIXAAVCPersistContext@@AAVCCharString@@PAJ@Z` -> 009e2560 (witness 007ad7d0)
- delete `?AppendIntegerText_009e2560@@YIXPAVCPersistContext@@AAVCCharString@@ABH@Z` -> 009e2560 (witness 006859f0)
- delete `@Transfer_9e2560@12` -> 009e2560 (witness 0057f95e)
- Census before the deletes: evidence/CENSUS_compile.txt (compile census at HEAD, object symbols) and evidence/CENSUS_only_binder.txt (identifier grep, worktree and main).

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 7, new 7, after 7 of 7 rows. Strict: head 0, new 0; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 7 objects, 0 problems, 0 vftables unbound at the retail address`; new `relsym: 7 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 7 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 1 distinct NEQ: 005d8185 `?TransferOut@?$CPersistTraits@K@@QAEXAAVCPersistContext@@AAVCCharString@@ABK@Z` (each also at HEAD: PK_WORKTREE.txt head column; postsim). postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 0040e910 genuine/genuine 0040f970 genuine/genuine 004b8680 genuine/genuine 00685860 genuine/genuine 007ad7d0 genuine/genuine 006859f0 genuine/genuine 0057f95e genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 7 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'table_lines': 0}; missing pairs: 0.
- Tracker (main, fresh before): .
- pk copy for the landing: row 0x0040F970's same-TU COMDAT `?TransferOut@?$CPersistTraits@K@@QAEXAAVCPersistContext@@AAVCCharString@@ABK@Z` is a NEQ pick-any copy of 0x005D8185 at HEAD and at new; it will read "not identical in HEAD and new" because its one relocation symbol changes with the callee respell (evidence/COPYCMP_head_new.txt, section 0040f970: bytes equal, 31 b, 1/1 relocations same offset and type, symbol substitution only). The same substitution is in the EQ / NOADDR CPersistTraits<T>::TransferOut copies of 0x0040E910 0x004B8680 0x00685860 0x007AD7D0.
