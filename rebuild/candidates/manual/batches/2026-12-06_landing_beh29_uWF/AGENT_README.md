# runs/uWF (agent BEH29, 2026-12-06): 0x00415FD3 respelt to CMainGameComponent::ConvertWFToSeconds with all five binders -- READY (ruled)

BEH28's held uWF, re-measured at worktree HEAD 712c26e952 under the landing_beh28_uTF ruling: 0x0074BAA0 and 0x00957A20 land respelt in place as
R522-7 renames. All six orig/ sources and engine/CMainGameComponent.h equal HEAD (the same as BEH28's base 061edc849f); rows/ and tests/ are BEH28's
drafts unchanged; head/payload.json refreshed at HEAD (mkrun.sh / recheck.py).

| address | role | old self | new self | grade (overlay = HEADERS/) |
|---|---|---|---|---|
| 0x00415FD3 | port + self respell | `?DivideByGameSpeed@@YGMM@Z` (made up) | `?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z` (Ego_r 0x00415179 + FableWin 0x018A6649) | RELOCATION_MATCH PASS, strict headers + strict leaf |
| 0x00702C60 | port | `?DrawIsDrawable@CThingObject@@UBE_NXZ` | same | RELOCATION_MATCH PASS, strict |
| 0x0096F570 | port | `?UpdateLeaf@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@UAEXXZ` | same | RELOCATION_MATCH PASS, strict |
| 0x006FDD60 | callee respell (already on shared headers) | `?Update@CGameCameraBase@@UAEXXZ` | same | RELOCATION_MATCH PASS, strict |
| 0x0074BAA0 | R522-7 rename (ruling) | `?UpdateCreatureTrigger@CTCCreatureGenerator@@IAEXJ@Z` | same | RELOCATION_MATCH PASS, non-strict headers + strict leaf (= HEAD's grade) |
| 0x00957A20 | R522-7 rename (ruling) | `?UpdateEmote@CAIStateGroupBehaviourBaseMethods@@QAE_NXZ` | same (self respell queued with the full port) | RELOCATION_MATCH PASS, non-strict (= HEAD's grade) |

Logs: `logs/vland_s4.log` (the four strict rows), `logs/vland_ns2.log` (the two ruled rows, LANDVERIFY_STRICT_HEADERS unset, as HEAD). Registered
PassPatterns: `OK_0x00415fd3 `, `00702c60_TEST PASS`, `0096f570_TEST PASS` (run tests); the other three keep HEAD's tests.

Ruling conditions (landing_beh28_uTF README): (1) the 0x0074BAA0 / 0x00957A20 diffs against HEAD (`diff orig/ rows/`) touch only the callee's
declaration: the local `float __stdcall DivideByGameSpeed(float)` resp. `class CDisplayEngine { static float __stdcall DivideByGameSpeed(float); }`
is replaced by `#define FABLE_RETAIL_CMAINGAMECOMPONENT_CONVERTWFTOSECONDS` + `#include "engine/CMainGameComponent.h"`, the one call respelt
`CMainGameComponent::ConvertWFToSeconds(..)`, and the callee comment line; no layout, member, base or `virtual` change in either row. (2) grade =
HEAD's (self_symbols.tsv at HEAD: RELOCATION_MATCH for both; HEAD grades them non-strict). (3) the full ports are queued: BEH29 scope 3 (0x00957A20
with its self `?UpdateEmote@CAIStateGroupBehaviourBase@@IAE_NXZ`; 0x0074BAA0 onto CTCCreatureGenerator.h / CThingCreatureBase.h).

Checks: relocation symbols (`logs/relocs.txt`, xcheck.py with the hint ConvertWFToSeconds=0x00415FD3): every symbol is a PDB name bound to its
target's landed self/leaf, a literal, a data global, or the template `CVectorMap::LowerBound` (0x0040F020's landed leaf); ConvertWFToSeconds reads
"landed" at 0x00415FD3 only through this run. pk_all (`PK_post.tsv`): 0 NEQ on all six. vtgate2 (`logs/vtgate2.txt`): GATE2 OK x6. land_check pre
(no-claim copy, `logs/land_check_pre_noclaim.log`, `logs/REPORT_pre_noclaim.md`): PASS (screen, holds, results, stale, HEAD graded + pk_head); the
real land_check stops at holds only because no COORDINATION_CLAIMS line starts with BEH29 (as for BEH28). holds: no T3 line names the rows.

Header: engine/CMainGameComponent.h (BEH28's opt-in, unchanged): add-only `FABLE_RETAIL_CMAINGAMECOMPONENT_CONVERTWFTOSECONDS` (the static
declaration; no layout change; the one size assert stays pinned AT(343)). hdrcheck2 at HEAD (`logs/hdrcheck2.txt`): default and all 45 existing
macros `=same`, the new macro DIFF. Includer proof (`logs/ppid.txt`, shared ppid.py at HEAD): 1,645 includers, 8 level-1 headers, 0 differ, 0
overlay preprocess errors. Diff: `logs/CMainGameComponent.h.diff`. CMainGameComponent.h is in BEH29's set and not in BRIEF_DEF23's.

Tables: TABLE_CHANGES.tsv deletes the two made-up 0x00415FD3 binder lines (`?DivideByGameSpeed@CDisplayEngine@@SGMM@Z` witness 0x00702C60;
`?DivideByGameSpeed@@YGMM@Z` witness 0x0096F570). BEH28's third delete (`?GetDisplayEngine@CThing@@QBEPAVCDisplayEngine@@XZ` -> 0x004C7A70, witness
0x00702C60) is dropped here: three other landed rows still emit that pair (0x0083B9F0 CThingHolySite, 0x0083BE50 CThingSwitch, 0x0083D100
CThingMarker DrawIsDrawable, local `class CThing { CDisplayEngine* GetDisplayEngine() const; }` models; callsites.py on 0x004C7A70); the
delete moves to runs/uDD, which ports those three. 0x006FDD60 / 0x0074BAA0 /
0x00957A20 had no table line (NF501 gap; logs/callsites_00415fd3.txt). DERIVED_TABLE_CHANGES.tsv: the one NF501 add the leaves derive
(ConvertWFToSeconds -> 0x00415FD3, witness 0x00702C60). relabel.tsv: 0x00415FD3 -> CMainGameComponent ConvertWFToSeconds.
EXPECTED_MOVES (trksim2 at HEAD after relabel, TABLE_CHANGES and the derived add): 0x00415FD3 split_unknown -> agree_pdb; nothing else moves.
0x004C7A70 stays split_fixable on its other made-up binders: the GetDisplayEngine@CThing pair (until uDD), 0x00833010 (until uSB), 0x00849700 /
0x00849380 (HELD.tsv).
