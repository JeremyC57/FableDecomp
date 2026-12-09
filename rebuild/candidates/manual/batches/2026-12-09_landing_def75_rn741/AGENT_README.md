# run rn741 (agent DEF75, 2026-12-09): RN74-1: 0x013B7D70 is GWorldFrame (research), the two g_RenderFrame_013b7d70 binders respelled

HAND_TABLE_CHANGES: 0 lines. No header change. Tests shipped in tests/. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 1 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at d25509e7fb.
Rows (2; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 0069e980 00435530.

| row | self (old = new) | change |
|---|---|---|
| 0x0069E980 | `?Render@CView3DBase@NDisplayView@@UAEXABVCInterpolationInfo@@_N@Z` | data respell (RN74-1 research): the made-up `g_RenderFrame_013b7d70` at 0x013B7D70 becomes `GWorldFrame` (?GWorldFrame@@3KA |
| 0x00435530 | `?DoRender@CDisplayEngine@@IAEXPBVCInterpolationInfo@@_N1@Z` | data respell (RN74-1 research): the made-up `g_RenderFrame_013b7d70` at 0x013B7D70 becomes `GWorldFrame` (?GWorldFrame@@3KA |

## What (RN74-1: research, then the respell of the losing binders)
0x013B7D70 carried two names: the table's `?GWorldFrame@@3KA` (witness 0x00418289) and the made-up `?g_RenderFrame_013b7d70@@3KA` (witness 0x0069E980; 0x00435530 also declared it); queue line 12517 proposed `?GRenderFrame@@3KA`. Result: **GWorldFrame is right at 0x013B7D70; GRenderFrame is the neighbour 0x013B7D6C** (already bound there by 0x00417001). The two losing binders are respelled; their tests are respelled with them (0x00435530's test links against the row, 0x0069E980's is a self-contained copy).

## Evidence (evidence/PDB_BUILD_USERS.txt, tools/frameuse.py)
- Both PDBs have both publics, GRenderFrame 4 bytes BELOW GWorldFrame: Ego_r 0003:477364 / 477368 (VA 0x0126C8B4 / B8), FableWin 0004:508996 / 509000 (VA 0x04ABC444 / 48). Retail has the same pair at 0x013B7D6C / 0x013B7D70.
- ego_r.exe and FableWin.exe `CDisplayEngine::DoRender` (the function of row 0x00435530) contain the absolute address of GWorldFrame (+0x21C / +0x282) and never GRenderFrame's: the `% 15` loading throttle reads the world frame.
- The site queue line 12517 itself cites (FableWin 0x018A5B2F = `CMainGameComponent::UpdateForcedTickSpeed`, "+148") holds GWorldFrame's address at +0x149, not GRenderFrame's: the line misread its own evidence. `CMainGameComponent::Render` stores GRenderFrame (+0x266 / +0x427), as the landed 0x00417001 does at 0x013B7D6C.
- The scan is a byte search for the two VAs over a fixed window from each function start; the window runs past short functions, so late hits (e.g. `Update` +0x6E7 / +0x6ED in ego_r.exe) belong to following functions. The DoRender hits are inside the function (its length exceeds the offset).
- Inferred: that retail's CView3DBase::Render (row 0x0069E980) names the same variable is not checked against the PDB builds' own Render body; it reads the same retail address as DoRender, and one address has one name.

## Coordinator
- Queue line 12517 (`0x013B7D70 ?GRenderFrame@@3KA`) is refuted: annotate it (it will read `open` after this run, nobody binds GRenderFrame there). 0x013B7D70 moves split_fixable -> agree_pdb.
- 0x00435530 emits the nf340 NEQ pick-any copy 0x00436D60 (HEAD's; this run changes nothing inside it: evidence/COPYCMP_head_new.txt).

## Not done / inherited
- Both rows keep their row-local models (strict 0 at HEAD and new; SHARED_HEADER_AVAILABLE lines as at HEAD).

## Table (TABLE_CHANGES, 1 lines: 1 deletes, 0 adds)
- delete `?g_RenderFrame_013b7d70@@3KA` -> 013b7d70 (witness 0069e980)
- Census before the deletes: evidence/CENSUS_only_binder.txt (grep of each old identifier over rebuild/src + rebuild/include, worktree and main, code positions): every code user is a row of this run unless the fragment above says otherwise.

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 2, new 2, after 2 of 2 rows. Strict: head 0, new 0; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 2 objects, 0 problems, 0 vftables unbound at the retail address`; new `relsym: 2 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 2 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 2 distinct NEQ: 00434740 `??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z`, 00436d60 `??$GetAllThingsInRoughArea@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_OverlappingCircle@@@CThingSearchTools@@Q` (each also at HEAD: PK_WORKTREE.txt head column; postsim). postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 0069e980 genuine/genuine 00435530 retail_asm/retail_asm
- passchk: passchk: 0 bad; ppcheck: 4 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'reproduced': 40, 'reproduced_leaf': 40, 'table_lines': 40}; missing pairs: 0.
- Tracker (main, fresh before): 013b7d70 split_fixable -> agree_pdb.
