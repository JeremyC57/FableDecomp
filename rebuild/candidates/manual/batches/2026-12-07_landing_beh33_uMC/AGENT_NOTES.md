# Agent BEH33 (2026-12-07): behaviour lane after BEH32 (worktree wt_BEH33)

Tools: BEH32's tools/ copied and repointed (agentBEH33 / wt_BEH33 / claim tag BEH33). git: none run (naming_status under the `nogit` shim;
lcnc.sh drops the shim only for land_check's own read-only `git show`). Every compile / grade / land_check / tracker call waited on
$S/LANDING_IN_PROGRESS. land_check_noclaim.py differs from the worktree's coordinator/land_check.py only in the claim hunk and the T3PORT skip.

## Landing order (each run stands on HEAD alone; disjoint rows; uMC / uCG change no header; uSH and uWB carry add-only overlays in their own
## runs/<run>/HEADERS/ (authoritative; $A/HEADERS is empty), on different headers)
1. **runs/uMC** (ACCEPT x1) -- 0x0093E2D0 full port onto the shared headers. TABLE_CHANGES 2 deletes (made-up `?GetCombatManager@CThing@@...`
   -> 0x00661ED0 and `?IsInCombatMode@CThing@@QAE_NXZ` -> 0x006621A0, both witnessed only by 0x0093E2D0). Move: 0x00661ED0 split_fixable -> agree_pdb.
   Hand step: close T3 nf305 (line 907; T3_PORTED.tsv). land_check needed no T3PORT (the line names 0x00661ED0, not the row).
2. **runs/uCG** (ACCEPT x1) -- 0x0074BAA0 full port onto CTCCreatureGenerator.h's retail branch. No table change, no move.
3. **runs/uSH** (ACCEPT x2, one unit) -- 0x00849700 / 0x00849380 shop PerformAction full ports. Add-only opt-ins CTCInventoryItem.h
   `_GETMAXNUMBEROFITEMS_MEMBER`, CTCStockItem.h `_GETPRICE` (overlay runs/uSH/HEADERS). TABLE_CHANGES 3 deletes + 1 replace. Moves: 0x004C7A70
   split_fixable -> agree_pdb, 0x0084AF30 split_unknown -> split_fixable.
4. **runs/uWB** (ACCEPT x1) -- 0x0082FD90 WorldUpdateBulletTime full port (uUA debt). Add-only opt-in CThingAICreature.h
   `_WORLDUPDATEBULLETTIME` (overlay runs/uWB/HEADERS; hdrcheck2 52 `=same`, includer proof 649 / 649 SAME). One gained NEQ pick-any copy
   (GetMagnitude) is symeq-identical to the landed 0x00986210 / 0x008E5D40 copies. No table change, no move.
   uSH and uWB overlays touch different headers; any order works.

## Gates per run
strict headers + strict leaf RELOCATION_MATCH PASS (HEAD tests); relocation-symbol check (logs/relocs.txt: every symbol DEF at its landed row or an
existing reloc_bindings line, or a line the run's TABLE_CHANGES adds); pk_all (PK_post.tsv): no NEQ in uMC / uCG / uSH; uWB gains one NEQ pick-any
copy, `?GetMagnitude@C3DVector@@QBEMXZ` (leaf=n reach=n; retail self 0x00C25970; gained because HEAD's row used a local GetLength), symeq-identical
to the copies the landed rows 0x00986210 / 0x008E5D40 emit (runs/uWB/logs/symeq_GetMagnitude.txt); vtgate2 GATE2 OK (uMC drops HEAD's GATE2-BAD local `??_7CIntelligentPointer@@6B@`);
land_check pre (no-claim copy) PASS. hdrcheck2 / includer proof: uMC / uCG change no header; uSH: hdrcheck2 default + 50 macro checks `=same`, includer proof 183 / 183 SAME;
uWB: default + 52 `=same`, includer proof 649 / 649 SAME.
ppcheck: not applicable (no Alloc row in these runs).

## Header notes
- uMC reuses CThingCreatureBase.h `FABLE_RETAIL_GROUP_ACTION_FACING` only for its `IsAbleToStrafe() const` declaration (0x006621A0); the macro also
  declares the const GetCombatManager overload (unused: the row's creature is non-const) and changes CIntelligentPointer::SetPointer only under
  CTCTARGETINGAI_ATTACK / _ORIGINAL_SETPTR_PASS22 (not defined in the row).
- uMC: CTCPerceiveThing slot 9 (`call [eax+24h]`) is CTCBase::FrameUpdate (CTCBase.h slot list); HEAD's `Refresh` was a row-local stand-in name.
- uCG reuses `FABLE_RETAIL_GENERATOR_FRAME_PASS29` (the landed caller FrameUpdate 0x0074C130's set) for the protected UpdateCreatureTrigger declaration.

## Leads
- 0x006621A0: pick-any shared body, self `?M@S@@QAEDXZ`, PDB `?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ` (Ego_r + FableWin; bound by 0x0097E140
  and now 0x0093E2D0). NAME_FIXES lead only.
- uSH headers outside BEH's named set: CTCInventoryItem.h and CTCStockItem.h. Neither is in BRIEF_DEF27's set (DEF26's: CDefClassBase.h,
  CSubDefClassBase.h, *Def.h, C2DVector.h, COpinionReactionManager.h, CReactionFrequencyTraitsArray.h, CSmallVector.h, CThingComponentSet.h).
- uSH: `CTCStockItem::GetPrice` is FableWin-only (one PDB set: used as proven, noted). NEntityEvents::CEventSoldItem has no engine header; it is
  declared in 0x00849380 on NEntityEvents_CEventHitBase.h's default CEventBase (the precedent rule for a class with no header). A shared
  NEntityEvents_CEventSoldItem.h (the CEventReceivedItem twin) would be the next step if another row needs it.
- 0x0084AF30 / 0x005D9050: stand-in selves with PDB binders now (NAME_FIXES leads).

## Recipe notes
- The shop rows match on the first compile once each lookup is the header's: PeekTC (const LowerBound) for the item's own interfaces, GetTC for
  the creature / copy / owner; the non-constant inventory-type GetTC gives retail's STLport bitset range check (`cmp edi,112h ; jb` + puts/abort).
- CPlayerGui::Get().GetSubtitleRenderer() (CPlayerGui.h retail) and CMainGameComponent::PeekCutSceneMainFont() under `_TEXTBANK` without
  `_MAINFONT` (the reinterpret form) reproduce `mov ecx,[13B8790h] ... add ecx,18h` and `mov edx,[eax+1614Ch]`.
- dd.sh strips every bare number, including x87 `st(n)` indices: a dd.sh "match" can hide an operand-order DIFFER (0x0082FD90: same length,
  x² / y² swapped). cmp.sh (byte compare) is the check; vland caught it.

## Base check (read-only cmp with /home/user/FableDecomp, after the last grade)
The five orig/ sources (0x0093E2D0, 0x0074BAA0, 0x00849700, 0x00849380, 0x0082FD90), the three overlay header bases (CTCInventoryItem.h,
CTCStockItem.h, CThingAICreature.h) and the six reloc_bindings lines uMC / uSH delete or replace are unchanged in main.
