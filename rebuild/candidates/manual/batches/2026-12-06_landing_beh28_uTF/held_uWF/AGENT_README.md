# runs/uWF (agent BEH28, 2026-12-06): 0x00415FD3 respelt to CMainGameComponent::ConvertWFToSeconds with its binders -- HELD (unit incomplete)

**Status: HELD, do not land.** A retail call-site scan (tools/callsites.py) after the first grade found five callers of 0x00415FD3, not two: besides
0x00702C60 and 0x0096F570, the landed 0x006FDD60 CGameCameraBase::Update, 0x0074BAA0 CTCCreatureGenerator::UpdateCreatureTrigger and 0x00957A20
(UpdateEmote) relocate to the made-up `?DivideByGameSpeed@@YGMM@Z` / `CDisplayEngine::DivideByGameSpeed` (no table line names them: an NF501 gap).
Respelling 0x00415FD3 without them splits it again. The run now carries all five binders (six rows; second grade, `logs/vland_new.log`, strict):
0x00415FD3, 0x00702C60, 0x0096F570 and 0x006FDD60 RELOCATION_MATCH + PASS (0x006FDD60 already on the shared headers: a two-line respell, EQ 1659);
0x0074BAA0 and 0x00957A20 are row-local models that strict headers rejects (HEADER_POLICY: SHARED_HEADER_AVAILABLE for CThingCreatureBase /
CTCCreatureGenerator / C2DVector, resp. CTCTalk / CSoundPair / CCreatureActionBase / CCreatureAction_PlayAnimation / CAIBrain / CWorld / CAIStateGroupBase),
although both respelt drafts are EQ (373, 339). Each needs a full port first: 0x00957A20 the same recipe as 0x0096F570 here, plus its own self respell
`?UpdateEmote@CAIStateGroupBehaviourBaseMethods@@QAE_NXZ` (made up) -> `?UpdateEmote@CAIStateGroupBehaviourBase@@IAE_NXZ` (Ego_r 0x0097C610 + FableWin
0x02C03F10; binder 0x0096F050 already binds it; needs an add-only UpdateEmote declaration in CAIStateGroupBehaviourBase.h); 0x0074BAA0 onto
CTCCreatureGenerator.h / CThingCreatureBase.h. The land_check pre PASS and the EXPECTED_MOVES / pk / ppid below are from the first, three-row grade.


Worktree HEAD 061edc849f. Grade: vland strict headers + strict leaf, `--recheck-landed`, overlay = this run's HEADERS/ (`logs/vland_new.log`):
RELOCATION_MATCH x3, every test PASS (registered PassPatterns: `OK_0x00415fd3 `, `00702c60_TEST PASS`, `0096f570_TEST PASS`). WARNs: STANDIN_LEAF on
0x00415FD3 and RELOC_NAME on its two binders, all the catalog name `DivideByGameSpeed` that relabel.tsv replaces.

| address | role | old self | new self | grade |
|---|---|---|---|---|
| 0x00415FD3 | respell + port | `?DivideByGameSpeed@@YGMM@Z` (made up, `_global`) | `?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z` (Ego_r 0x00415179 + FableWin 0x018A6649) | RELOCATION_MATCH (EQ 13 trial) |
| 0x00702C60 | port (slot 27 of ??_7CThingObject) | `?DrawIsDrawable@CThingObject@@UBE_NXZ` | same | RELOCATION_MATCH (EQ 75) |
| 0x0096F570 | port (slot 15) | `?UpdateLeaf@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@UAEXXZ` | same | RELOCATION_MATCH (EQ 383) |

Name proof for 0x00415FD3: both PDB sets name `?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z` (public static __fastcall float(float): the float goes
on the stack, hence `ret 4` with ecx unread) right after `?ConvertSecondsToWF@CMainGameComponent@@SIJM@Z` (Ego_r 0x00415167 -> 0x00415179,
FableWin 0x018A662F -> 0x018A6649); retail has the landed ConvertSecondsToWF at 0x00415FC1 (`fild [ConstantFPS] ; fmul [esp+4]`) immediately before
0x00415FD3 (`fild [ConstantFPS] ; fdivr [esp+4]`), the inverse conversion. The made-up name is in no PDB set.

Header: engine/CMainGameComponent.h (in my set), add-only `FABLE_RETAIL_CMAINGAMECOMPONENT_CONVERTWFTOSECONDS` (the static declaration, placed after
GetConstantFPS in the public section; no layout change; the one size assert is already pinned AT(343)). hdrcheck2 (`logs/hdrcheck2.txt`): default and
all 45 existing macros `=same`, the new macro DIFF. Includer proof (`logs/ppid.txt`, shared ppid.py): 1,645 includers (8 level-1 headers), 0 differ,
0 overlay preprocess errors. Diff: `logs/CMainGameComponent.h.diff`.

Checks: relocation symbols (`logs/relocs.txt`) all agree with the targets' self / landed leaves (0x004C7A70 PeekComponent, 0x004C7790, 0x008FCFC0
GetWorld, 0x0049D870 GetFrame, 0x0040F020, 0x006E2840, 0x008FCFD0, 0x00497890, 0x008424F0, 0x0097DB70, 0x00693EF0, CCharString). pk_all 0 NEQ
(PK_post.tsv); vtgate2 GATE2 OK x3; land_check pre (`logs/`): see the run's REPORT_pre_noclaim.md. holds: no T3 line names the rows.

Tables: TABLE_CHANGES.tsv deletes three made-up binder lines (`?DivideByGameSpeed@CDisplayEngine@@SGMM@Z` and `?GetDisplayEngine@CThing@@QBEPAVCDisplayEngine@@XZ`
witness 0x00702C60; `?DivideByGameSpeed@@YGMM@Z` witness 0x0096F570). DERIVED_TABLE_CHANGES.tsv (my own hand-written prediction of the NF501 witness pass, not witness501s output; for the EXPECTED_MOVES measurement only): the one NF501 add the leaves derive
(ConvertWFToSeconds -> 0x00415FD3, witness 0x00702C60; the 0x0096F570 twin is a dup). relabel.tsv: 0x00415FD3 -> CMainGameComponent ConvertWFToSeconds.
EXPECTED_MOVES (after relabel, with the derived add): 0x00415FD3 split_unknown -> agree_pdb. 0x004C7A70 stays split on its three other made-up
binders (0x00849700, 0x00849380, 0x00833010; HELD.tsv).
