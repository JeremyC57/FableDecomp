# Agent BEH67 (2026-12-08): BEH naming / re-port lane (PRIORITY beh67), worktree wt_BEH67
Tools: agent_kits/beh66 + earlier copied to tools/, repointed (new scratchpad, agentBEH67 / wt_BEH67 / BEH67). Git: agents run none; `nogit/git` is the def56
read-only shim (git show HEAD:<p> / ls-files answered from wt_BEH67) and stays on PATH for land_check too (the lc*.sh PATH-strip lines are neutralised).
Every grade / compile / land_check waits on $S/LANDING_IN_PROGRESS (tools/env.sh).

## Running count
| state | n | rows |
|---|---:|---|
| landed-ready (runs) | 14 rows / 5 runs | uHV 00743d40 (port+respell) + 00744130 + 007441a0 (thin ??_G respells); uPC 0073d9a0 (port+respell) + 0073fc10 (port) + 0073fcb0 (thin ??_G respell, ex beh66 uPS); uLR 0091e4b0 (port) + 0091e660 (thin instance respell); uDC 00ee90f0 (re-port) + 00ee9480 + 00cdd310 (thin ??_G); uNM 00ee9f00 + 00eeb730 + 00eed060 (Alloc re-ports) |
| ready pending a ruling | 2 (in the 14) | uLR 0091e4b0 + 0091e660: every gate passes except s_unit_check, which FAILs only on the ?A0x hash (RN67-5) |
| held | 0 | |
| not attempted | 9+ | the 8 nB1 Allocs (0x00EE90A0 +7), 0x00743DB0 (new row), optional 0x008E3720, the older beh66..beh60 lines (context) |

## Landing order
1. uHV (land_scripted; 3 rows; TABLE_CHANGES 1 replace + 2 delete + 1 add; DERIVED 5 slot lines; relabel.tsv 2; no header; RN67-1..3).
2. uPC (land_scripted; 3 rows; TABLE_CHANGES 1 add (OnDeactivate 008d8960); DERIVED 5 slot lines; relabel 1; no header; independent of uHV; resolves beh66 RN66-5 / held uPS).
3. uLR (land_scripted; 2 rows; T3PORT="0091e4b0:nf322 0091e4b0:nF325"; HEADERS overlay (ExitPoint opt-in); TABLE_CHANGES 1 delete; RN67-5 (s_unit_check ?A0x)).
4. uDC (land_scripted; 3 rows; no table line; independent; closes BEH66 DEBT 00ee90f0/00ee9480 and 00cdd310).
5. uNM (land_scripted; 3 rows; HEADERS overlay (CExpression_FishScript NOMASTERBASE opt-in); no table line; independent; closes BEH66 DEBT 00ee9f00/00eeb730/00eed060).

## Findings
- Implicit members and `#pragma inline_depth`: VC7.1 defines an implicit member (here ~CModeHoverBase) at its first use and compiles it under the inline_depth in
  force at that point. The NF542 emitter therefore needs an unreferenced `inline` use before the `inline_depth(0)` region when the implicit body itself must
  expand inline members (uHB: 43 B call chain under an EH frame -> 111 B EQ). uAF's 0x00739DB0 did not show it (one call only). GOTCHAS candidate.
- ~CModeHoverBase / ~CModeHoverNormal / ~CModeWalkInAllDirections / ~CModeCarryingPlateStand are all `public virtual compiler-generated` in both PDBs (R1).
- Follow-up (not in scope): 0x008EC050's self is the made-up ?CModeHoverBase_scalar_deleting_destructor@@YIPAXPAUCModeHoverBase@@HI@Z (Ego_r ??_ECModeHoverBase
  0x00912040; the ??_G thin-row form needs an owner whose TU stores the CModeHoverBase vptr: the ctor 0x008EAC40, still a row-local model).
- CModeCarryingStandBase has a 13th virtual: protected pure GetHoldingAnimIndex (slot 12, _purecall in 0x01267400); CModeCarryingPlateStand overrides it (0x008D6540).
- uDC probe: a user-defined inline constructor (0x00EE90F0) needs no define-first use under the NF542 emitter; the RN67-1 variant is for implicit members only.
- uLR land_check needs T3PORT="0091e4b0:nf322 0091e4b0:nF325" (the two T3 body-port lines; this run removes the last row-local alias views).
- Header overlays (runs/uLR/HEADERS, runs/uNM/HEADERS): add-only opt-ins; moved default-path asserts pinned with FABLE_STATIC_ASSERT_AT(old line); every landed
  includer preprocesses identically with and without the overlay (logs/header_includers.txt: 5 / 0 differing, 2 / 0 differing).
- Final sweep: no row source, base header or self of the 14 rows drifted from main; none is in UNMATCHED_ROWS.tsv or descriptive_names.tsv.
