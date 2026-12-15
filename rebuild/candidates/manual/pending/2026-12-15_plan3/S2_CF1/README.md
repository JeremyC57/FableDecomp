# Plan 3 kit S2_CF1: the one caller-first GetDef copy, CNewFrontendGameComponent::InitialiseEngine's GetDef<CEngineDef>, takes its home's body

Staged and gated; nothing landed. Work item 2 of the N2 round 8 brief: the only pair where the caller links before its home, so an
address-ordered link keeps the wrong body (rank 2 of the 2026-12-15 ruling on referenced pick-any copies that predate PLAN3).
- 1 landed row changes, source only: 0x0042E204 CNewFrontendGameComponent::InitialiseEngine (below 0x00840000; GetDef family claim). It is not
  in `excl10.txt`.
- No shared header, table or tracker change (0 moves). One catalog block is re-indented (CATALOG_REINDENT.txt, keys and values unchanged).

## The change (FINDINGS -1, -2)
- Cause: the row's local CDefPointer model and local GetDef template emitted a 108 B copy. The home 0x00430096 is the 101 B size-mode body with
  the re-reading SetDynamicCast.
- The row's def side moves onto the shared models that 0x00435190 (already IDENTICAL) uses:
  - the existing opt-in `FABLE_RETAIL_CDEFINITIONMANAGER_ENGINE_GETDEF_PASS27`, which carries the home's statements under its size pragmas;
  - engine/CDefPointer.h with `FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD`; its ENullDef constructor clears the row's old header-debt note;
  - the engine/CDefinitionManager.h and engine/CStartupDefinitionManager.h retail branches;
  - fable_string.h's CCharString / CWideString.
- The local CDefPointer, CDefinitionManager, CStartupDefinitionManager and string models are dropped. `init.EngineDef` reads
  `const_cast<CEngineDef*>(engine_def.Get())`. The row's `#pragma optimize("s", on)` follows the includes, as the opt-in requires.
- Leaf `?InitialiseEngine@CNewFrontendGameComponent@@AAEXXZ`: bytes and relocations unchanged (LEAFEQ; comdat_cmp IDENTICAL to HEAD).
- Other COMDATs of the object (`logs/COMDATS_0042e204_head_v_kit.tsv`): only the unreferenced inline CDefPointer copies change (SetDynamicCast,
  Assign gone, Get added, CIVCountedPointeeBase::Release gone).

## comdat_cmp before -> after (`logs/COPIES_BEFORE_AFTER.tsv`)
| home | copy | before | after |
|---|---|---|---|
| 0x00430096 GetDef<CEngineDef> | 0x0042E204 (caller-first) | DIFFERENT 108 B | IDENTICAL 101 B |
| | 0x00435190 | IDENTICAL | IDENTICAL |
| | 0x00B26360 (home-first) | DIFFERENT 113 B | DIFFERENT, kit S2_CF2 |

The census is round 8's full-definer census: every object N1's full-link census lists as a definer, compiled at the tip. 0x00B26360 is one of the
pairs a census built from binders misses.

## T3
S2_K002's `0x00430096 open copy defect (pick-any)` line lists only 0x0042E204. Its pair is fixed here, but the census adds 0x00B26360. Strike the
line when S2_CF2 lands, or now with 0x00B26360 recorded in it.

## Gates (`logs/land_check.log`, FABLE_ROOT on the agent worktree in its first line)
- step 1d re-indents the 0x0042E204 catalog block (CATALOG_REINDENT.txt);
- header policy 0 gained warnings; regrade 1 / 1 RELOCATION_MATCH with test PASS (strict headers + strict leaf);
- LEAFEQ 1 / 1 (458 bytes, 29 relocations);
- pk_all 0 NEQ gained; 6b 0 clashes, 0 selection changes;
- owner link 7b (row + 4 definers): 2 -> 2 LNK2005 lines, 0 symbols gained;
- tracker 0 moves.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`), after S2_SELFIX5 and S2_TBD1's commit. The run ends with `KIT_S2_CF1_GATES_PASS`.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_CF1 \
      "fix: CNewFrontendGameComponent::InitialiseEngine takes GetDef<CEngineDef> from the shared size-mode opt-in, so the one caller copy that links before its home is the home's body (PLAN3 kit S2_CF1)" \
      "PLAN3 N2 S2_CF1: the only caller-first GetDef copy DIFFERENT -> IDENTICAL (0x0042E204 v 0x00430096), local def models dropped for the shared headers, leaf unchanged, 1 catalog block re-indented, 0 moves."
