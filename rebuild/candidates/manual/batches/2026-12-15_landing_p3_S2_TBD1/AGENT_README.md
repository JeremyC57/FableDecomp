# Plan 3 kit S2_TBD1: fourteen GetDef<CThingBaseDef> caller copies take their size-mode home's body through NF349's existing opt-in

Staged and gated; nothing landed. Work item 3 of the N2 round 8 brief: the open copy defects on the already pick-any home 0x0042AF3C
GetDef<CThingBaseDef> (98 B, size mode), in the S2_SIZE1 pattern, plus the one pair on 0x005F81BE GetDef<CExpressionDef> that the same change
fixes.
- 14 landed rows change, sources only. All are below 0x00840000 and covered by the GetDef / GetSubDef family claim; none is in `excl9.txt`.
  - 5 rows already on GETDEF_GLOBAL_BODY add the two defines: 0x00591B7F, 0x005D9AA0, 0x00774D20, 0x007EAC10, 0x00801920.
  - 9 rows drop their same-TU copy of the GetDef(long, CDefPointer<const T>*) template for GETDEF_GLOBAL_BODY and add the two defines:
    0x005B48A2, 0x005C47D5, 0x005C4F42, 0x005C574E, 0x005C5F11, 0x005C66B2, 0x005C8176, 0x005B0AAC, 0x005F4C8F.
- No shared header, table, catalog or tracker change (0 moves). Tests are untouched.

## The change
- `FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY` (NF349, engine/CDefinitionManager.h; `Fidelity: scaffolding, not retail`)
  with `FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD`, which the opt-in requires. It gives the TU the home's explicit specialization under
  optimize("y", off) / ("s", on), so the TU's pick-any copy is the home's 98 B body.
- The opt-in ends with optimize("", on). The ten size TUs (FINDINGS -2) restate their leading optimize pragmas after the includes; 0x005C47D5
  restates them right after engine/CGameDefinitionManager.h, where its NUISystem ??_G copies stay unchanged.
- Leaves are unchanged: regrade under strict leaf, and comdats.py of each new object against its HEAD object shows the leaf hash equal.
  Only the GetDef copies and the unreferenced inline CDefPointer SetDynamicCast / Assign / Get / IsNull copies change.

## comdat_cmp before -> after (`logs/COPIES_BEFORE_AFTER.tsv`)
- 0x0042AF3C: 14 pairs DIFFERENT -> IDENTICAL (8 at 101 B, 2 at 105 B, 4 at 116 B before), all home-first, selection 2/2.
- 0x005F81BE: 0x005F4C8F DIFFERENT (105 B) -> IDENTICAL, its only pair.
- The census (`logs/CENSUS_0042af3c.tsv`) is the full-definer census of round 8: every object N1's full-link census lists as a definer,
  compiled at the tip, not only the binders.

## T3
- Strike S2_K002 `0x005F81BE open copy defect (pick-any)`: its only pair is fixed.
- S2_K002 `0x0042AF3C` stays open (FINDINGS -5): 0x0041E6D3 (released by excl10, tried and held: its leaf changes, FINDINGS -6), 0x005AF64E (held, FINDINGS -4), 0x005CBC36 and eight 116 B rows with
  condensed row-local models (a def-side port, next kit), 12 stand-in bodies (family c) and the strong copies (item 6).

## Gates (`logs/land_check.log`, FABLE_ROOT on the agent worktree in its first line)
- regrade 14 / 14 RELOCATION_MATCH with test PASS (strict headers + strict leaf; 0x005B0AAC in HDR_AS_HEAD, as at HEAD);
- LEAFEQ 14 / 14;
- pk_all 0 NEQ gained (41 NEQ copies the HEAD objects also have);
- 6b 0 clashes, 0 selection changes;
- owner link 7b (14 rows + 16 definers): 22 -> 22 LNK2005 lines, 0 symbols gained;
- tracker 0 moves.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`). The run ends with `KIT_S2_TBD1_GATES_PASS`.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_TBD1 \
      "fix: fourteen GetDef<CThingBaseDef> caller copies compile their size-mode home's body through NF349's shared opt-in, one of them also the GetDef<CExpressionDef> home's (PLAN3 kit S2_TBD1)" \
      "PLAN3 N2 S2_TBD1: 15 copies DIFFERENT -> IDENTICAL (14 on 0x0042AF3C, 1 on 0x005F81BE), 9 same-TU GetDef templates dropped for GETDEF_GLOBAL_BODY, 0 moves; strike T3 S2_K002 0x005F81BE."
