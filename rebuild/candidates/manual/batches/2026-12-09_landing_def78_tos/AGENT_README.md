# run tos (agent DEF78, 2026-12-09): CPersistTraitsSLONG::TransferOut 0x009E2560: self respell from the descriptive AppendLongToString onto the two-PDB spelling (T3 nf303 pull)

HAND_TABLE_CHANGES: 0 lines. No header change. Tests shipped in tests/. CATALOG_CHANGES: 0 lines; DESCRIPTIVE_NAMES: 0 lines; relabel.tsv: 1 lines. SELF_SYMBOLS: 1 lines. 1 tracker moves. T3_PULL: 1 lines. Base wt_T1B2 at 63f9a69ada.
Rows (1; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 009e2560.

| row | self (new; old in brackets when it changes) | change |
|---|---|---|
| 0x009E2560 | `?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z` (old `?AppendLongToString@@YIXPAXAAVCCharString@@ABJ@Z`) | self respell (queue lines 670 / 1783 |

## What
Scope item 1 (BRIEF_DEF78; queue lines 670 / 1783; T3 nf303 0x009E2560): the self respell of 0x009E2560 onto the two-PDB
`?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z`. The binders were done by DEF76 to1..to4 and DEF77 tm3.
- 0x009E2560 (self): was the descriptive free function `?AppendLongToString@@YIXPAXAAVCCharString@@ABJ@Z` over a row-local CCharString model.
  Now it defines the static `__fastcall` member declared in engine/CPersistTraits.h (existing opt-in `FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT`,
  the full header with engine/CPersistContext.h and fable_string.h's CCharString under `FABLE_RETAIL_CCHARSTRING`), the form the 47 binders use
  (e.g. 0x00EB6730). GFIntToCharString keeps the usual one-line declaration (0x0099F830). Bytes unchanged (evidence/COPYCMP_head_new.txt).
  Strict: HEAD `LEAF_MISMATCH(?AppendLongToString...)`, new RELOCATION_MATCH PASS.
- relabel.tsv: catalog label CPersistContext::TransferOutLong -> CPersistTraitsSLONG::TransferOut (the grade's WARN STANDIN_LEAF quotes HEAD's
  catalog label; it goes with the relabel, as in def77_cbb).
- T3_PULL.tsv: the nf303 line for 0x009E2560 (the census line's premise, stand-in binders, is gone: every binder binds the PDB spelling and the
  self now defines it). land_check pre stops only on that line; rest with REL=nf303 passes.
- Test: tests/009e2560_test.cpp renames the self-contained model's function to CPersistTraitsSLONG::TransferOut (local CPersistContext /
  CPersistTraitsSLONG models; same checks, same pass pattern `009e2560_TEST PASS`).

## Evidence / inference
- evidence/CENSUS_compile.txt: 54 landed sources naming the address, AppendLongToString, the old stand-in names of queue line 1783 or the
  TransferOut opt-in, compiled at HEAD: 47 reference the PDB spelling, only the self row names AppendLongToString, no third spelling.
  No reloc_bindings line targets 0x009E2560 except the PDB spelling (witness 00566360); no descriptive_names line at 0x009E2560.
- evidence/PDB_names.txt: the new spelling in Ego_r.pdb and FableWin.pdb publics; AppendLongToString in neither (nor Ego_d).
- pk: no pick-any copies in either object (PKLAND 0 findings: one SELF line). postsim 0 holds.

## Not done
- Rows 007b41a0 / 00cdcc00 / 00cdcf60 still define the made-up `?TransferOut@CTransferableLong_009e2560@@UAEXPAVCPersistContext@@J@Z`
  (other addresses; their own queue lines, not this run's).

## Table (TABLE_CHANGES, 0 lines: 0 deletes, 0 adds)
- Census before the deletes: evidence/CENSUS_compile.txt (compile census at HEAD, object symbols) and evidence/CENSUS_only_binder.txt (identifier grep, worktree and main).

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)
- 670 | 540 | 009e2560 | ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z | partial -> closed
- 1783 | c605 | 009e2560 | ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z | partial -> closed

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 1, new 1, after 1 of 1 rows. Strict: head 0 (LEAF_MISMATCH on the old bare leaf), new 1: the row now passes strict.
- relsym: head `relsym: 1 objects, 0 problems, 0 vftables unbound at the retail address`; new `relsym: 1 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 1 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 0 distinct NEQ. postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 009e2560 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 2 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: STOPPED only on T3 nf303 0x009E2560 (the line this run pulls, T3_PULL.tsv); rest (REL=nf303): PASS (after the claim check).
- witness: {'table_lines': 0}; missing pairs: 0.
- Tracker (main, fresh before): 009e2560 split_fixable -> agree_pdb.
