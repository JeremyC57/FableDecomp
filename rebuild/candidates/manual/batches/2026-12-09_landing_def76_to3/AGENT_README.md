# run to3 (agent DEF76, 2026-12-09): 0x009E2560 CPersistTraitsSLONG::TransferOut, part 3 of 4: the last seven pointer-form TransferOutLong binders and the table line (land after to2)

HAND_TABLE_CHANGES: 0 lines. No header change. Tests shipped in tests/. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 0 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at 02a2b04326.
Rows (7; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 00614080 00614290 006c7960 006c78f0 006d3880 00755a30 00405a10.

| row | self (old = new) | change |
|---|---|---|
| 0x00614080 | `?TransferOut@?$CPersistTraits@VCUIMiniMapMarker@CTCInventoryMap@@@@QAEXAAVCPersistContext@@AAVCCharString@@ABVCUIMiniMapMarker@CTCInventoryMap@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x00614290 | `?TransferOut@?$CPersistTraits@VCUIRegionInfo@CTCInventoryMap@@@@QAEXAAVCPersistContext@@AAVCCharString@@ABVCUIRegionInfo@CTCInventoryMap@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x006C7960 | `?TransferOut@?$CPersistTraits@PAVCOpinionDeed@@@@QAEXPAVCPersistContext@@PAVCCharString@@PBQAVCOpinionDeed@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x006C78F0 | `?TransferOut@?$CPersistTraits@U?$pair@JPAVCOpinionDeed@@@std@@@@QBEXAAVCPersistContext@@AAVCCharString@@PBU?$pair@JPAVCOpinionDeed@@@std@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x006D3880 | `?TransferOut@?$CPersistTraits@U?$pair@VCCharString@@J@std@@@@QBEXAAVCPersistContext@@AAVCCharString@@PBU?$pair@VCCharString@@J@std@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x00755A30 | `?TransferOut@?$CPersistTraits@U?$pair@JJ@std@@@@QAEXAAVCPersistContext@@AAVCCharString@@AAU?$pair@JJ@std@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x00405A10 | `?TransferOut@?$CPersistContext_TransferableComponent@E@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z, Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |

## What
0x009E2560 is `CPersistTraitsSLONG::TransferOut` (?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z: Ego_r.pdb + FableWin.pdb S_PUB32, evidence/PDB_names.txt; a static __fastcall member: context ecx, out edx, the value pushed by reference; already bound by 17 landed objects, table witness 0x00566360). Thirty landed rows still called it through six free stand-in spellings (compile census, evidence/CENSUS_compile.txt); runs to1..to4 respell twenty-seven; the three TransferOutLong_009e2560 binders 0x00463334 0x00475026 0x0047550F are held (T3 nf291 on 0x00475026), so one stand-in line stays; the rest. In each row the stand-in declaration is replaced by `#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY` / `#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT` / `#include "engine/CPersistTraits.h"` (the existing opt-ins of the shared header; no header change) and each call becomes `CPersistTraitsSLONG::TransferOut(context, out, value)`: pointer arguments become the references they point at (same code), the `long` local is passed by const reference.
This run: the last seven pointer-form `TransferOutLong(CPersistContext*, CCharString*, long*)` binders (0x00614080 0x00614290 0x006C7960 0x006C78F0 0x006D3880 0x00755A30 and the table witness 0x00405A10); the line is deleted. **Land after to2** (to2's eight rows bind the same line until then).
- Tests shipped: tests/006c78f0_test.cpp, 006d3880_test.cpp, 00755a30_test.cpp (LINKED tests: the callee definition is respelled with the same body); the other four are self-contained and unchanged.
- Same-TU copies that carry the substitution: 0x006C78F0 and 0x006D3880 each also emit a `CPersistTraits<long>::TransferOut` COMDAT that calls 0x009E2560 (evidence/COPYCMP_head_new.txt lists every differing section: bytes equal, same relocation offsets and types, only this symbol).

## Evidence / inference
- evidence/CENSUS_compile.txt: all 106 landed sources naming any 0x009E2560 spelling, compiled at HEAD, object symbols: 30 objects reference a stand-in (TransferOutLong pointer form 15, reference form 5, TransferOut_009e2560 5, TransferOutLong_009e2560 3, AppendIntegerText_009e2560 1, @Transfer_9e2560@12 1), 17 the PDB symbol, the self row defines `?AppendLongToString@@YIXPAXAAVCCharString@@ABJ@Z`. evidence/CENSUS_only_binder.txt is the identifier grep; its six extra files (00cdcdb0 00e38f60 00e9e400 00eb6730 00eb68e0 00f2d660) name an old identifier in comments only and reference the PDB symbol.
- evidence/NEWOBJ_symbols.txt: every new object references the PDB symbol and no stand-in. evidence/COPYCMP_head_new.txt: HEAD object v new object per row.
- Inferred: that no source outside the 106 binds a further spelling (the table has exactly the six stand-in lines, the PDB line and no other at the address).

## Not done / inherited (identical at HEAD)
- The self row 0x009E2560 still defines `?AppendLongToString@@YIXPAXAAVCCharString@@ABJ@Z` (held: target of T3 nf303 0x009E2560, RN75-3), so the address stays split and queue lines 670 / 1783 stay partial until it is respelled.
- Row-local models, stand-in self spellings (e.g. CTransferableLong_009e2560, the free CPersistContext_TransferableComponent_TransferOut of 0x0057F95E, bare `TransferOut` Leaf lines) and every WARN are HEAD's; only the callee changes.

## Table (TABLE_CHANGES, 1 lines: 1 deletes, 0 adds)
- delete `?TransferOutLong@@YIXPAVCPersistContext@@PAVCCharString@@PAJ@Z` -> 009e2560 (witness 00405a10)
- Census before the deletes: evidence/CENSUS_compile.txt (compile census at HEAD, object symbols) and evidence/CENSUS_only_binder.txt (identifier grep, worktree and main).

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 7, new 7, after 7 of 7 rows. Strict: head 1, new 1; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 7 objects, 0 problems, 0 vftables unbound at the retail address`; new `relsym: 7 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 7 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 0 distinct NEQ. postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 00614080 genuine/genuine 00614290 genuine/genuine 006c7960 genuine/genuine 006c78f0 genuine/genuine 006d3880 genuine/genuine 00755a30 genuine/genuine 00405a10 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 10 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'table_lines': 3, 'reproduced': 3, 'reproduced_leaf': 3}; missing pairs: 0.
- Tracker (main, fresh before): .
- COPYCMP: 13 differing sections over the seven rows, every one bytes equal with the same single symbol substitution (0 exceptions); pk reports no NEQ copy in this run.
