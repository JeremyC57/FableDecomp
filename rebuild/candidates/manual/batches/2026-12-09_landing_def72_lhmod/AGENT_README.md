# run lhmod (agent DEF72, 2026-12-09): 0x00840070 LHHttp2::Close and 0x00563410 CTCHeroOnlineScoreboard::AbortWithMessage off their row-local models (DEF71 DEBT `00840070 00563410`)

**HAND_TABLE_CHANGES is NOT empty: 1 add with an out-of-run witness (the second half of a witness move). Apply it with the run.**
**Land after run sbclan: HEADERS/engine/CTCHeroOnlineScoreboard.h is stacked on sbclan's copy (it holds sbclan's opt-in plus this run's).**
One header change (add-only opt-in). No self, relabel, catalog, test or descriptive change. No tracker move. No T3 pull. Base wt_T1B2 at 0f5fed3ff6.
HEADERS/ grades through the plain overlay (the changed header includes its siblings as `engine/...`; no GRADE_OVERLAY needed).
Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no T3 line, no claim line): 00840070 00563410.

| row | self (old = new) | what |
|---|---|---|
| 0x00840070 | `?Close@LHHttp2@LHNetworkLib@@QAE?AW4LH_RETURN@2@XZ` | engine/LHHttp2.h (`FABLE_RETAIL_LHHTTP2` + `_DTOR` + `_RESET`) and engine/LSocket.h, the form of the landed 0x008410D0; `return LH_OK` |
| 0x00563410 | `?AbortWithMessage@CTCHeroOnlineScoreboard@@QAEXABVCCharString@@@Z` (descriptive, unchanged) | engine/CTCHeroOnlineScoreboard.h (`_MEMBERS` + `_NETWORK`), boost/scoped_ptr.h (`_BOOL`), engine/CMainGameComponent.h (`GetTextBank()`), engine/NGameText_CDataBank.h |

Header (HEADERS/engine/CTCHeroOnlineScoreboard.h, +5 lines over sbclan's copy, after DisplayErrorMessage in the public part of the _MEMBERS block, nothing
moved): **new macro `FABLE_RETAIL_CTCHEROONLINESCOREBOARD_ABORTWITHMESSAGE`** declares `void AbortWithMessage(const CCharString& textSymbol);`.
ppid (logs/ppid.txt = evidence/PPID_includers.txt; the header with BOTH opt-ins against the worktree's): 35 landed includers same; control 00563410 DIFF,
00840070 same (it does not include the header).

## Binding changes (llvm-nm diff head v new)
- 0x00840070: `??1LSocket@@QAE@XZ` -> `??1LSocket@LHNetworkLib@@QAE@XZ`, `?Close@LSocket@@QAE_NXZ` -> `?Close@LSocket@LHNetworkLib@@QAE_NXZ` (Ego_r.pdb +
  FableWin.pdb; both pairs are already in the table, witness 0x0090AA40). The deleting-destructor copy follows (`??_GLSocket@LHNetworkLib@@QAEPAXI@Z`, NOADDR).
- 0x00563410: `?get@CHttpScopedPtr@@QBEPAVLHHttp2@LHNetworkLib@@XZ` -> `?get@?$scoped_ptr@VLHHttp2@LHNetworkLib@@@boost@@QBEPAVLHHttp2@LHNetworkLib@@XZ` at 0x00564B80.

## Table
- TABLE_CHANGES: delete `?get@CHttpScopedPtr@@...` -> 00564b80 (census: only binder) and add the boost spelling (witness 00563410).
- `??1LSocket@@QAE@XZ` -> 008f9780 (witness 00840070) is **not deleted**: census (evidence/CENSUS_only_binder.txt, compile + nm over the 71 landed sources
  that mention CHttpScopedPtr or LSocket) shows the landed 0x0090B080 also binds it. Witness move: TABLE_CHANGES deletes (witness 00840070),
  HAND_TABLE_CHANGES adds the same line with witness 0090b080. The global spelling is still the self of 0x008F9780 (T3 nf308, LSocket family unit: open, not mine).
- `?Close@LSocket@@QAE_NXZ` -> 008f8c70 is witnessed by 008f9780: untouched.

## Evidence / inference
- LSocket members: Ego_r.pdb + FableWin.pdb S_PUB32 `??1LSocket@LHNetworkLib@@QAE@XZ`, `?Close@LSocket@LHNetworkLib@@QAE_NXZ`. Proven.
- **Inferred:** the scoped_ptr `get` spelling at 0x00564B80. No PDB names this instance (FableWin names `get` of other instances, e.g.
  `?get@?$scoped_ptr@VCCombatManager@@@boost@@...`; its `??B?$scoped_ptr@VLHHttp2@...` is the data-member form `PQ01@`, while retail tests
  `offset get`, the member-function form the landed 0x009C1220 / 0x009BEF80 pair already uses). 0x00564B80 is a `mov eax,[ecx] ; ret` body; the instance
  type comes from this caller only. It has no self line. If you want a DESCRIPTIVE_NAMES line for a binding-only spelling, basis: "template spelling,
  instance type from the caller 0x00563410".
- AbortWithMessage stays the descriptive name of rebuild/oracles/descriptive_names.tsv (line 00563410); nothing new.
- Tests unchanged (the 00563410 test still models the old CHttpScopedPtr; it compiles on its own, as F-DEF70-14).

## Gates (evidence/)
- Non-strict: 2 x RELOCATION_MATCH PASS at head, new and after. Strict: head = SHARED_HEADER_AVAILABLE warnings (2 + 3), no match line; new and after =
  2 x RELOCATION_MATCH PASS, no warning.
- relsym 0 problems (head and after). pk (worktree; main + run): 00840070 1 NOADDR; 00563410 1 EQ, 4 NOADDR (head 3; the gained copy is the inline
  `?GetTextBank@CMainGameComponent@@QBEABVCDataBank@NGameText@@XZ`); 0 NEQ.
- postsim 0 holds; purity genuine x2; passchk 0 bad; ppcheck 2 same; vtgate2 / vtmi OK; witness: 2 table lines + 2 leaves reproduced; the 2 `other_spelling`
  pairs are 0x00840070's LSocket callees (bound spelling = both PDBs, self lines = the global stand-ins of T3 nf308; the state 0x0090AA40 is already in).
- land_check pre PASS, rest PASS (after the claim check). Tracker (main): no move.

## Not done
- The self respell of 0x008F8C70 / 0x008F9780 (and 0x0090B080's binder) onto LHNetworkLib::LSocket: T3 nf308 family unit, all-or-nothing, 11 rows.
- F-DEF71-4 (the stale `SetConnectionDetails // 0x0083FB20` comment in engine/LHHttp2.h): not edited, see FLAGS (B's 0x0055F710 still uses the declaration).
