# run vscr (agent DEF74, 2026-12-09): VIRTUAL_SCREEN_WIDTH / VIRTUAL_SCREEN_HEIGHT: nine made-up spellings in ten binders onto the PDB names

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 2 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at af5aa756af.
Rows (10; rowchk + bchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no B claim / B batch, T3 and claims as listed in evidence/ROWCHK.txt): 0069e980 0048f50c 00499d90 009ead60 009e2330 009e22c0 009e20f0 009e1f50 009e2240 009e1e70.

| row | self (old = new) | change |
|---|---|---|
| 0x0069E980 | `?Render@CView3DBase@NDisplayView@@UAEXABVCInterpolationInfo@@_N@Z` | data respell (queue codex50 / c649 / land1011aq lines 2461 2462 2551 2552 2555 7426 7427): the row-local `g_DeprecatedScreenWidth_013961e8 / g_DeprecatedScreenHeight_013961f0` at 0x013961E8 / 0x013961F0 become the PDB `VIRTUAL_SCREEN_WIDTH / VIRTUAL_SCREEN_HEIGHT` (?VIRTUAL_SCREEN_WIDTH@@3NA / ?VIRTUAL_SCREEN_HEIGHT@@3NA |
| 0x0048F50C | `?FormatTextForVWindow@CSubtitleRenderer@@ABEXABVC2DBoxF@@ABVCFontBank@@ABVCWideString@@AAV4@AAV2@@Z` | data respell (queue codex50 / c649 / land1011aq lines 2461 2462 2551 2552 2555 7426 7427): the row-local `g_VirtualScreenWidth` at 0x013961E8 / 0x013961F0 become the PDB `VIRTUAL_SCREEN_WIDTH / VIRTUAL_SCREEN_HEIGHT` (?VIRTUAL_SCREEN_WIDTH@@3NA / ?VIRTUAL_SCREEN_HEIGHT@@3NA |
| 0x00499D90 | `?StopProgress@CProgressDisplay@@UAEX_N0@Z` | data respell (queue codex50 / c649 / land1011aq lines 2461 2462 2551 2552 2555 7426 7427): the row-local `g_ProgressScreenWidth / g_ProgressScreenHeight` at 0x013961E8 / 0x013961F0 become the PDB `VIRTUAL_SCREEN_WIDTH / VIRTUAL_SCREEN_HEIGHT` (?VIRTUAL_SCREEN_WIDTH@@3NA / ?VIRTUAL_SCREEN_HEIGHT@@3NA |
| 0x009EAD60 | `?DrawHistoryScrollBar@CConsole@@AAEXABVC2DBoxF@@@Z` | data respell (queue codex50 / c649 / land1011aq lines 2461 2462 2551 2552 2555 7426 7427): the row-local `g_virtualScreenWidth / g_virtualScreenHeight` at 0x013961E8 / 0x013961F0 become the PDB `VIRTUAL_SCREEN_WIDTH / VIRTUAL_SCREEN_HEIGHT` (?VIRTUAL_SCREEN_WIDTH@@3NA / ?VIRTUAL_SCREEN_HEIGHT@@3NA |
| 0x009E2330 | `?GFVCoordToACoord@@YIXABVC2DCoordI@@AAV1@@Z` | data respell (queue codex50 / c649 / land1011aq lines 2461 2462 2551 2552 2555 7426 7427): the row-local `g_VirtualWidth / g_VirtualHeight` at 0x013961E8 / 0x013961F0 become the PDB `VIRTUAL_SCREEN_WIDTH / VIRTUAL_SCREEN_HEIGHT` (?VIRTUAL_SCREEN_WIDTH@@3NA / ?VIRTUAL_SCREEN_HEIGHT@@3NA |
| 0x009E22C0 | `?GFVCoordToACoord@@YIXABVC2DVector@@AAV1@@Z` | data respell (queue codex50 / c649 / land1011aq lines 2461 2462 2551 2552 2555 7426 7427): the row-local `g_VirtualWidth / g_VirtualHeight` at 0x013961E8 / 0x013961F0 become the PDB `VIRTUAL_SCREEN_WIDTH / VIRTUAL_SCREEN_HEIGHT` (?VIRTUAL_SCREEN_WIDTH@@3NA / ?VIRTUAL_SCREEN_HEIGHT@@3NA |
| 0x009E20F0 | `?GFABoxToVBox@@YIXABVC2DBoxI@@AAV1@@Z` | data respell (queue codex50 / c649 / land1011aq lines 2461 2462 2551 2552 2555 7426 7427): the row-local `g_VirtualWidth / g_VirtualHeight` at 0x013961E8 / 0x013961F0 become the PDB `VIRTUAL_SCREEN_WIDTH / VIRTUAL_SCREEN_HEIGHT` (?VIRTUAL_SCREEN_WIDTH@@3NA / ?VIRTUAL_SCREEN_HEIGHT@@3NA |
| 0x009E1F50 | `?GFVBoxToABox@@YIXABVC2DBoxI@@AAV1@@Z` | data respell (queue codex50 / c649 / land1011aq lines 2461 2462 2551 2552 2555 7426 7427): the row-local `g_VirtualWidth / g_VirtualHeight` at 0x013961E8 / 0x013961F0 become the PDB `VIRTUAL_SCREEN_WIDTH / VIRTUAL_SCREEN_HEIGHT` (?VIRTUAL_SCREEN_WIDTH@@3NA / ?VIRTUAL_SCREEN_HEIGHT@@3NA |
| 0x009E2240 | `?GFACoordToVCoord@@YIXABVC2DCoordI@@AAV1@@Z` | data respell (queue codex50 / c649 / land1011aq lines 2461 2462 2551 2552 2555 7426 7427): the row-local `g_VirtualWidth / g_VirtualHeight` at 0x013961E8 / 0x013961F0 become the PDB `VIRTUAL_SCREEN_WIDTH / VIRTUAL_SCREEN_HEIGHT` (?VIRTUAL_SCREEN_WIDTH@@3NA / ?VIRTUAL_SCREEN_HEIGHT@@3NA |
| 0x009E1E70 | `?GFVBoxToABox@@YIXABVC2DBoxF@@AAV1@@Z` | data respell (queue codex50 / c649 / land1011aq lines 2461 2462 2551 2552 2555 7426 7427): the row-local `g_VirtualWidth / g_VirtualHeight` at 0x013961E8 / 0x013961F0 become the PDB `VIRTUAL_SCREEN_WIDTH / VIRTUAL_SCREEN_HEIGHT` (?VIRTUAL_SCREEN_WIDTH@@3NA / ?VIRTUAL_SCREEN_HEIGHT@@3NA |

## What
Every made-up spelling of the two virtual-screen doubles is respelled to the PDB names in all ten binders:
0x013961E8 `g_DeprecatedScreenWidth_013961e8` / `g_VirtualScreenWidth` / `g_ProgressScreenWidth` / `g_virtualScreenWidth` / `g_VirtualWidth` -> `VIRTUAL_SCREEN_WIDTH`;
0x013961F0 `g_DeprecatedScreenHeight_013961f0` / `g_ProgressScreenHeight` / `g_virtualScreenHeight` / `g_VirtualHeight` -> `VIRTUAL_SCREEN_HEIGHT`. Same type (double), global scope, row-local `extern` lines only.

## Evidence / inference
- Names: evidence/PDB_names.txt: `?VIRTUAL_SCREEN_WIDTH@@3NA` / `?VIRTUAL_SCREEN_HEIGHT@@3NA` are S_PUB32 in Ego_r.pdb and FableWin.pdb and in the Ego_d carved set; already bound by 0x009E1DA0 / 0x009E21D0 and declared so by engine/C2DBoxF.h and engine/SubtitleDrawGlobals.h.
- Nothing inferred. Bytes unchanged.

## Not done / inherited
- 0x0069E980 keeps `g_RenderFrame_013b7d70` (queue line 12517 says GRenderFrame, the table also holds `?GWorldFrame@@3KA` at 0x013B7D70 from 0x00418289: two candidate names, not resolved here; flag F-DEF74-2).
- passchk reports 2 bad (009e20f0, 009e2240): a tool artefact, the same at HEAD: those tests print the catalog string through a format (`printf("009e20f0_TEST %s\n", ...)`) and carry no `// Pass:` line. Tests are unchanged.
- pk NEQ `?GFAYToVY@@YIMM@Z` 009e1dd0 in 0x009E2240 is HEAD's (postsim: debt also in HEAD).
- The free-text queue line 2555 (c649 REVIEW: "11 and 9 descriptive spellings bound") is answered by this run: after it the table holds one spelling per address.

## Table (TABLE_CHANGES, 9 lines: 9 deletes, 0 adds)
- delete `?g_virtualScreenWidth@@3NA` -> 013961e8 (witness 009ead60)
- delete `?g_virtualScreenHeight@@3NA` -> 013961f0 (witness 009ead60)
- delete `?g_VirtualWidth@@3NA` -> 013961e8 (witness 009e1e70)
- delete `?g_VirtualHeight@@3NA` -> 013961f0 (witness 009e1e70)
- delete `?g_VirtualScreenWidth@@3NA` -> 013961e8 (witness 0048f50c)
- delete `?g_ProgressScreenWidth@@3NA` -> 013961e8 (witness 00499d90)
- delete `?g_ProgressScreenHeight@@3NA` -> 013961f0 (witness 00499d90)
- delete `?g_DeprecatedScreenWidth_013961e8@@3NA` -> 013961e8 (witness 0069e980)
- delete `?g_DeprecatedScreenHeight_013961f0@@3NA` -> 013961f0 (witness 0069e980)
- Census before the deletes: evidence/CENSUS_only_binder.txt (grep of each old identifier over rebuild/src + rebuild/include, worktree and main, code positions): every code user is a row of this run unless the fragment above says otherwise.

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)
- 2461 | codex50 | 013961e8 | ?VIRTUAL_SCREEN_WIDTH@@3NA | partial -> closed
- 2462 | codex50 | 013961f0 | ?VIRTUAL_SCREEN_HEIGHT@@3NA | partial -> closed
- 2551 | c649 | 013961e8 | ?VIRTUAL_SCREEN_WIDTH@@3NA | partial -> closed
- 2552 | c649 | 013961f0 | ?VIRTUAL_SCREEN_HEIGHT@@3NA | partial -> closed
- 7426 | land1011aq | 013961e8 | ?VIRTUAL_SCREEN_WIDTH@@3NA | partial -> closed
- 7427 | land1011aq | 013961f0 | ?VIRTUAL_SCREEN_HEIGHT@@3NA | partial -> closed
- 11712 | landB1120b6 | 013961e8 | ?VIRTUAL_SCREEN_WIDTH@@3NA | partial -> closed
- 11713 | landB1120b6 | 013961f0 | ?VIRTUAL_SCREEN_HEIGHT@@3NA | partial -> closed

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 10, new 10, after 10 of 10 rows. Strict: head 1, new 1; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 10 objects, 0 problems, 0 vftables unbound at the retail address`; new `relsym: 10 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 10 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 1 distinct NEQ: 009e1dd0 `?GFAYToVY@@YIMM@Z` (each also at HEAD: PK_WORKTREE.txt head column; postsim). postsim holds: 0.
- purity: wl/purity.py classify, HEAD (orig/) / new (rows/): 0069e980 genuine/genuine 0048f50c genuine/genuine 00499d90 genuine/genuine 009ead60 genuine/genuine 009e2330 genuine/genuine 009e22c0 genuine/genuine 009e20f0 genuine/genuine 009e1f50 genuine/genuine 009e2240 genuine/genuine 009e1e70 genuine/genuine
- passchk: passchk: 2 bad; ppcheck: 10 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'reproduced': 35, 'reproduced_leaf': 35, 'table_lines': 35}; missing pairs: 0.
- Tracker (main, fresh before): 013961e8 split_fixable -> agree_pdb; 013961f0 split_fixable -> agree_pdb.
