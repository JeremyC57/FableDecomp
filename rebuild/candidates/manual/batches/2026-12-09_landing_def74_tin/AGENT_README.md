# run tin (agent DEF74, 2026-12-09): 0x00756D00 calls CPersistTraitsSLONG::TransferIn / TransferOut by their PDB names (0x009E2590 closes)

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 1 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at af5aa756af.
Rows (1; rowchk + bchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no B claim / B batch, T3 and claims as listed in evidence/ROWCHK.txt): 00756d00.

| row | self (old = new) | change |
|---|---|---|
| 0x00756D00 | `??$TransferMap@U?$pair@JJ@std@@VCCharString@@@CPersistContext@@QAEXPBDAAV?$map@VCCharString@@U?$pair@JJ@std@@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@@std@@ABU?$pair@JJ@2@@Z` | callee respell (queue lines 671 / 7484): the row-local free `TransferIn(CPersistContext*, CStringParser*, long*)` 0x009E2590 and `TransferOutLong(CPersistContext*, CCharString*, long*)` 0x009E2560 become the PDB static members `CPersistTraitsSLONG::TransferIn(CPersistContext&, CStringParser&, long&)` / `CPersistTraitsSLONG::TransferOut(CPersistContext&, CCharString&, const long&)` (Ego_r.pdb + FableWin.pdb publics |

## What
Row 0x00756D00 (CPersistContext::TransferMap<pair<long,long>, CCharString>) calls the two long-traits helpers by their PDB names: the free `TransferIn(CPersistContext*, CStringParser*, long*)` -> `CPersistTraitsSLONG::TransferIn(CPersistContext&, CStringParser&, long&)` 0x009E2590 and the free `TransferOutLong(CPersistContext*, CCharString*, long*)` -> `CPersistTraitsSLONG::TransferOut(CPersistContext&, CCharString&, const long&)` 0x009E2560, through a row-local `class CPersistTraitsSLONG` with two static __fastcall members (the form the landed 0x00E1E0F0 family uses).

## Evidence / inference
- Names: evidence/PDB_names.txt: both S_PUB32 in Ego_r.pdb and FableWin.pdb (two PDBs; not in the Ego_d carved set). 0x009E2590's landed self is the TransferIn spelling; 0x00566360 binds the TransferOut spelling.
- Nothing inferred. Bytes unchanged (references and pointers pass alike).

## Not done / inherited
- Only the TransferIn table line is deleted (this row was its only binder: census). `?TransferOutLong@@YIXPAVCPersistContext@@PAVCCharString@@PAJ@Z` -> 009e2560 stays: its witness is 0x00405A10 and about twenty other rows declare that form. 0x009E2560 remains split (six stand-in spellings, self `?AppendLongToString@@...`, T3 nf303 census line): a family run of about 35 rows, not started (DEBT D-DEF74-2).
- Queue lines 671 / 5192 / 5213 / 7484 stay `partial` in QUEUE_STATUS although the address moves to agree_pdb: their other-spellings column reads the plain `TransferIn` (the self row 0x009E2590's Leaf line is the bare name, not the full symbol). Flag F-DEF74-3: the coordinator can close them by hand or a later run can give 0x009E2590 a full `// Leaf:` line.
- pk NEQ 00755f40 / 00755a30 (the same-TU noinline CPersistTraits<pair<long,long>> bodies) are HEAD's (PK_WORKTREE head column; postsim RN564-2 leafref, 0 holds).

## Table (TABLE_CHANGES, 1 lines: 1 deletes, 0 adds)
- delete `?TransferIn@@YIXPAVCPersistContext@@PAVCStringParser@@PAJ@Z` -> 009e2590 (witness 00756d00)
- Census before the deletes: evidence/CENSUS_only_binder.txt (grep of each old identifier over rebuild/src + rebuild/include, worktree and main, code positions): every code user is a row of this run unless the fragment above says otherwise.

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 1, new 1, after 1 of 1 rows. Strict: head 0, new 0; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 1 objects, 0 problems, 0 vftables unbound at the retail address`; new `relsym: 1 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 1 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 2 distinct NEQ: 00755a30 `?TransferOut@?$CPersistTraits@U?$pair@JJ@std@@@@QAEXAAVCPersistContext@@AAVCCharString@@AAU?$pair@JJ@std@@@Z`, 00755f40 `?TransferIn@?$CPersistTraits@U?$pair@JJ@std@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAU?$pair@JJ@std@@@Z` (each also at HEAD: PK_WORKTREE.txt head column; postsim). postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 00756d00 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 1 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'reproduced': 7, 'reproduced_leaf': 7, 'table_lines': 7}; missing pairs: 0.
- Tracker (main, fresh before): 009e2590 split_fixable -> agree_pdb.
