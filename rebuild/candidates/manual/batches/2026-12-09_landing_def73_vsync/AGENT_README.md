# run vsync (agent DEF73, 2026-12-09): 0x009C0E50 CDisplayManager::Init off the made-up CDynamicTextureList onto CVsyncCallbackTimer (F-DEF72-3: 0x009F7330 bound under two spellings)

**HELD by land_check pre: `009c0e50 T3 nf297` (the line of unit 0x009BF7E0 names this row as a stand-in binder of CreateDevice; this run does not resolve it). Ruling RN73-1 asks
for a release (the gates below were run with REL=nf297; lcrest PASS).** HAND_TABLE_CHANGES is empty. One header changed (2 new opt-in macros). No test, catalog or
descriptive change; relabel.tsv empty. 2 tracker moves (both side effects). T3_PULL: 2 lines. Base wt_T1B2 at 67fc937ca2.
Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0; T3 column 3: nf297 0x009BF7E0; claim: the done 2026-11-24 A header claim): 009c0e50.

| row | self | change |
|---|---|---|
| 0x009C0E50 | `?Init@CDisplayManager@@QAEXABVCDisplayManagerInit@@_N@Z` (unchanged) | the row-local `struct CDynamicTextureList` (ctor 0x009F70E0, dtor 0x009F7330) is deleted; the member at +0x294 is `CAutoPtr<CVsyncCallbackTimer> VsyncCallbackTimer` on engine/CVsyncCallbackTimer.h |

Which spelling is right (the brief's "prove one"): `??1CVsyncCallbackTimer@@QAE@XZ`. Ego_r.pdb + FableWin.pdb hold `??0CVsyncCallbackTimer@@QAE@XZ` / `??1CVsyncCallbackTimer@@QAE@XZ` and no
CDynamicTextureList symbol of any kind; the landed rows 0x009F70E0 / 0x009F7330 carry those leaves (link order ClearAllQueries / dtor / OnPreDeviceReset equals Ego_r's); the
landed CreateDevice 0x009BF7E0 reads the same +0x294 member as CVsyncCallbackTimer (SetDevice). So run chkdel's T for 0x009C1E70 stands.

## Header (HEADERS/engine/CVsyncCallbackTimer.h, add-only, default off; logs/ppid.txt: 30 includers same, the run row the only DIFF)
- `FABLE_RETAIL_CVSYNCCALLBACKTIMER_CTOR`: declares `CVsyncCallbackTimer();` (0x009F70E0).
- `FABLE_RETAIL_CVSYNCCALLBACKTIMER_SIZE`: 0x10 opaque bytes after Device, so sizeof is retail's 0x14 (`push 14h` at 0x009C0EB5). Opaque on purpose: the header's own note says the
  lists are not modelled; the two list words and two frame counters stay in the landed ctor / dtor rows' models.

## Table (TABLE_CHANGES, 3 lines)
- delete `??0CDynamicTextureList@@QAE@XZ` -> 009f70e0 and `??1CDynamicTextureList@@QAE@XZ` -> 009f7330 (witness 009c0e50). Census (evidence/CENSUS_only_binder.txt): only this row
  names the class in code (0x009C1E70 mentions it in a comment).
- add `??0CVsyncCallbackTimer@@QAE@XZ` -> 009f70e0 (witness 009c0e50, the ctor's only retail caller). `??1CVsyncCallbackTimer@@QAE@XZ` -> 009f7330 is already bound (witness 009c01c0).
- T3_PULL: nf303 0x009F70E0 and nf303 0x009F7330 (the stand-in lines those entries describe are the two deleted here).

## Not done / inherited
- 0x009F70E0 and 0x009F7330 still have no self_symbols line (not rows of this run).
- The row keeps its other row-local models and its stand-in CreateDevice / CRenderManager2D / CRenderManagerCore spellings (T3 nf297; witness other-spelling pairs are HEAD's).
- pk: 1 NEQ `??1CRenderManager2D@@UAE@XZ` 009c2fd0, the same at HEAD (postsim: debt also in HEAD). vtgate2 / vtmi BAD at HEAD and new alike (RN67-2: inherited).
- Gained NOADDR copies: `??4?$CAutoPtr@VCVsyncCallbackTimer@@@@...` and `??_GCVsyncCallbackTimer@@QAEPAXI@Z` (renamed twins of HEAD's CDynamicTextureList copies).
- Test unchanged, not shipped.

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head, new, after. Strict: the same five SHARED_HEADER_AVAILABLE warnings at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym 0 problems; pk 1 NEQ + 10 NOADDR at head and new; postsim 0 holds; purity genuine; passchk 0 bad; ppcheck 1 same; witness 8 table lines + 8 leaves reproduced, 0 missing.
- land_check pre: FAIL holds (T3 nf297, see top); rest PASS with REL=nf297. Tracker (main, fresh before): 009f70e0 split_fixable -> agree_pdb, 009f7330 split_fixable -> agree_pdb.
