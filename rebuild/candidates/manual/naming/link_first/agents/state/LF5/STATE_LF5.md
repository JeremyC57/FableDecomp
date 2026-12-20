# STATE_LF5: link-first producer, group 1 (collisions), all addresses. Merges stopped LF1 (<0x00900000) and LF3 (>=0x00900000).

Started 2026-12-19 21:20 in the new container. S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad.

## Setup (done)
- Env overlays: `$S/p9_lf5_1.env` (sources p9_lf1.env) and `$S/p9_lf5_3.env` (sources p9_lf3.env, HPORT_KIT_PREFIX=LF5_). Both set
  INFLIGHT=$S/p7_inflight/LF1.txt and FABLE_PAUSE_FILES = hp_samples/active.txt + LF2.txt + CX1.txt + CX1_owned.txt + MCH.txt.
- LF3.txt in-flight addresses moved into LF1.txt; LF3.txt is empty. LF1.txt = all inherited kit addresses (52).
- Restored: $S/p9_lf1/{tools,kits,hdr,k49,STATE_LF1*}, $S/p9_lf3/{tools,hdr,kits,STATE_LF3*}. The restored tools source the LF5 overlays.
  mk_lf1.sh / mk_lf3.sh now use `patch --no-backup-if-mismatch` (a .orig left by an offset patch broke the next prep).
  mkproot.sh (LF3) exports rebuild/include from git HEAD (not the possibly dirty tree).
- Worktree: $S/wt_p3_root (= wt_lf3). One job at a time: every chain runs under `$S/p9_lf5/tools/lf5lock.sh` (flock) and the gate slot.
- LF5 tools ($S/p9_lf5/tools): build_kits.sh LANE KIT... (build only, no gate), gate_kits.sh LANE KIT... (appends KD/RELABEL.tsv ->
  MANIFEST_RELABEL, KD/MOVES_ADD.tsv -> EXPECTED_MOVES, then finish + gd_gate + post_gate), lf5lock.sh, pdbev.py (PDB set lookup),
  hdrpol3.py (hdrpol for LF3 kits), ../metas.py (writes every inherited kit's META.json; evidence regenerated from the PDB sets),
  ../splitpatch.py, ../mkhdrpatch.py, ../macchk.py.

## Reconstructed (not LF1's originals; the hdr patches and META.json were never committed)
- hdr patches written by LF5 (decl-only guarded opt-ins, same macro names the kit sources use):
  CDisplayEngine.patch (ISINITIALFADEACTIVE_DECL, only when DORENDER_BODY is not defined), CQuestManager.patch (ISQUESTFAILED, last in class),
  CTCInventoryMap.patch (FAKECLOSINGSCREENPC, public), NThingShot_CTCShotDefinitionBase.patch (CANBEHITBYMELEESTRIKE).
- hdr patches split out of the kits' edits.patch: CThingCreatureBase, CThingGameObject, CUserProfileManager, NAnimationEvents_CManager.
- HDRS.txt for every kit; META.json for every kit (metas.py).
- LF1_HITLOCS_1/RELABEL.tsv (catalog stand-in GetMember_dword0x18_00814be0 -> CTCHitLocations::GetPDefaultHitLocation; the build's
  tracker check predicted catalog_standin).
- LF3_RENDER_2 0x00B9D650: ported off the local CEnginePrimitiveHandle view onto engine/CEnginePrimitiveHandle.h
  (FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DATA) + CEngineInternalPrimitiveBase.h (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLASS): MATCH.
  The header now exists (Codex pass 11), and hdrpol flagged the gain. Old file: $S/p9_lf5/00b9d650.orig.cpp.

## Kits (order of the prompt)
| kit | build | gate | note |
|---|---|---|---|
| LF1_HITLOCS_1 | built 2754d84571, 1 row | - | RELABEL added; RESIDUAL_OK text must be re-proved at HEAD before gating |
| LF1_EVTMGR_1 | built 2754d84571, 2 rows | - | headers 9 includers, 2 differ; RESIDUAL_OK re-prove |
| LF1_VIEWBASE_1 | built 2754d84571, 5 rows | - | tracker: 00640010 agree_unverified->split_fixable predicted before POST_BUILD's table delete; watch step 8 |
| others | building (build_r2.log) | - | |

## Gate
Not before main sends LANE PROVEN and `grep -q FINAL_OK $S/census/final_refresh17.log`.

## Pending rule 3 homes (for the owner)
(none yet beyond LF1's note: CTCHitLocations::SetPDefaultHitLocation, same shape as HITLOCS, not requested)

## NAME_FIXES
- EVTMGR data: Ego_d carved PGameEventManager / PSoundEventManager vs header GameEventManager / SoundEventManager (LF1 note, main decides).

## Rulings received (main)
- 2026-12-19 night: rule 3 home changes approved at scale (pilot closed at 19; EXTRA_RULES "2026-12-19 night owner decision", 9d39a2b21c).
  Approved: inline + address-of scaffolding pick-any home (r16 / ET_1), Option S thin home, PeekTC / selection-fix forms. gthin (??_G thin)
  NOT approved (CX1d mini-pilot): hold. Guardrails: each home passes the full gate alone; README lists each home change (address, class, form,
  copies retired); a shape failing the gate on two homes in a row stops for that family -> main with residue.
- AMENDMENT: prepare home-change kits, but do not gate any new one until main sends "RULE 3 CONFIRMED". HITLOCS_1, EVTMGR_1, DISPFADE_1
  (granted slots) may gate after "LANE PROVEN".
- Gate order: no gate before "LANE PROVEN" (and census FINAL_OK).

## New kits
- LF5_HITEV_1 ($S/p9_lf1/kits/LF5_HITEV_1, LF1-shaped): 0x00810F60 CIsHitEventHitByExplosion::operator() + 0x00810F70 CIsHitEventHitByShot::operator()
  (both were `Cons_val`, a strong duplicate); hdr NEntityEvents_EventFilters.patch (FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITBYEXPLOSION).
  Binder 0x0094E530 binds ??RCIsHitEventHitByExplosion@NEntityEvents@@QBE_NABUCEventBase@@@Z (wrong signature): fold next.
- LF5_HITEV_1 sources probed: 00810F60 / 00810F70 RELOCATION_MATCH (CHitParameters needs CThing.h + DEF_CLASS_BASE first), 0094E530 fold
  RELOCATION_MATCH (filters take the event by pointer; local CEventHitBy : CEventHitBase). HAND.in respells the binder. Tests rewritten (*Model).
- LF5_PERSISTVEC_1 ($S/p9_lf3/kits, LF3-shaped): 9 rows, explicit instantiations from the shared CPersistContext_Transferable* headers,
  all MATCH / RELOCATION_MATCH: Size<T> 0049b060 00566320 00614420 006144b0 0074cd90 007b4010; Component TransferOut 004aa410 004cbd30 007b41a0.
  Remaining family rows (not yet done, callee spellings vary at HEAD, some callees are pointer-form stand-ins): Vector TransferIn/Out/Resize
  0040f9d0 00411250 0049b070 0049b0b0 0049b860 0057f754 00580159 005c0e41 005c20d8 00614000 00614230 00615e10 00614430 00614450 0074cda0
  0074cdd0 007b5310.

## Finding (tooling)
- A VC7.1 fatal `#error` (e.g. engine/CDefPointer.h without FABLE_RETAIL_DEF_CLASS_BASE) makes cl.exe under Wine hang instead of exiting:
  probes then spin for minutes. Kill orphan cl.exe by cmdline (p9_lf5/p9_lf3 paths) after a timeout.
- Census: builds before FINAL_OK fail with "owner source has no census cache entry at HEAD" (TREEFILER_1, MESHVOL_1, RENDER_2); rebuild after.

## Build/gate queue after FINAL_OK + LANE PROVEN
1. Rebuild all inherited kits at the new HEAD (census fresh), then gate HITLOCS_1, EVTMGR_1, DISPFADE_1 first (main asked: early), then the rest.
2. New: LF5_HITEV_1 (lane 1), LF5_PERSISTVEC_1 (lane 3).
- LF5_PERSISTVEC_1 grew to 16 rows (+00411250 0049b070 00615e10 0049b0b0 00614230 00614430 00614450); all MATCH / RELOCATION_MATCH.
  Not done: 0040f9d0 (CPersistTraits<CActionInputControl>::TransferOut takes T& non-const in the PDB; the header's takes const T&),
  CItem 005c0e41 / 005c20d8 (NInventory::CItem default ctor / dtor needs header work), CHeroMarriageInfo / CDefIndex (callee rows have
  pointer-form stand-in selves: a binding fix in LF6's area), Resize rows 0049b860 007b5310, 00614000.
- LF5_TCMSG_1 ($S/p9_lf3/kits): 5 NTCMessages::CMessage*::GetType (004cb770 005d8cb0 0071b820 007e8330 007a6670), local decls, MATCH.
- LF5_CMODE_1: 00741fd0 (header) 008c36a0 008c37b0 008e3600, MATCH.
- LF5_GAPPCLEAR_1: OnAppearanceClear 0077b240 0077b9a0 0077be30 0077c350 007a6690, MATCH; 3 hdr patches in $S/p9_lf3/hdr.
- Tools: $S/p9_lf5/tools/vtslot.py (retail vftables holding an address, RTTI class + slot), crefs.py (census refs / definers).
- ?Get@T@@QAEHXZ: 118 of 133 have no map name; most are not in any vftable (direct-call constant returns): need caller analysis.
- LF5_HITEV_1 grew: + 00810f00 IsKnockDown / 00810f10 IsDecapitate (hdr NEntityEvents_CEventHitBase.patch, HITFLAGS opt-in), MATCH. 4 rows + binder.
- LF5_PERSISTVEC_1: + 0040f9d0 (hdr CPersistTraits.patch, TRANSFEROUT_NONCONST opt-in) -> 17 rows.
- LF5_PGUI_1 ($S/p9_lf3/kits): CPlayerGui::ForceMiniMapToBeNotCentered 004378e0 / ClearTargetingHighlight 00437ff0 (hdr CPlayerGui.patch), RELOCATION_MATCH.
- Next candidates: 007022e0 CTCQuestCard::IsVignette (also defines ?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@UAEEXZ), dragon modes
  008d69d0/008d69f0/008d6aa0 (CThing +0x10 member name needed), other g1_mapcls.tsv rows.

## New kits (cont., 22:40-23:10)
- LF5_QCARD_1 ($S/p9_lf3/kits): 007022e0 CTCQuestCard::IsVignette on engine/CTCQuestCard.h (ISVIGNETTE opt-in, 007022f0 define set). MATCH. 7 landed callers resolve.
  Not in lane (bindings/unresolved, for LF6): 00702280 IsCore (defines ?CTCQuestCard_IsCore@@YI..., 8 callers want ?IsCore@CTCQuestCard@@QBE_NXZ), 007022a0 -> IsExclusive by Ego_r order.
- LF5_DRAGONMODE_1 ($S/p9_lf3/kits): 008d69f0 CModeDragonRearUp::OnActivate, 008d69d0 CModeDragonGetHit::OnDeactivate, 008d6aa0 CModeHitByEpicSpell::OnDeactivate,
  local classes over CModeStandBase (008e7cf0 define set). All RELOCATION_MATCH. Stand-in ?OnActivate@CModeDragonRearUp@@QAEXXZ (3 definers) gone.
- Standing procedure (main, 23:00): RESERVED_HIT on a plan5 parked row (D4/D6 parked lists) needed by a kit -> do not drop; collect per kit (kit, addresses, parked file) and send main ONE batched request; keep working.
- LF5_GAPPCLEAR_1 + 0077c3d0 Sprite::GetMeshesUsed (GETMESHESUSED opt-in added to the Sprite patch). MATCH.
- LF5_VSTUB_1 ($S/p9_lf3/kits): 0069e830 CViewBase::OnUninit, 007a5440 CTCForcePushPower::OnKill, 007a6160 ::HasFrameUpdate, 00404940 CIMEFont::SetHeight, 007898f0 CTCMoneyReceiver::GetDefaultAmountOfMoneyWanted. All MATCH.
  Dropped 0084fbf0 / 0084fd10 (camera Reset/GetType, MATCH sources kept in $S/p9_lf5/dropped/): LF6 put them in LF2.txt after my pause snapshot. LESSON: re-read live pause files before claiming, pause_all.txt is stale.
- LF5_TCUNLOAD_1 ($S/p9_lf3/kits): 00744f80 CTCPerceiveThing::OnLevelUnload, 007fb230 CTCKraken::OnDie, shared headers, both RELOCATION_MATCH. ?Dest_val@@YIXPAX@Z left with 005fe830 alone.
  Skipped (callee spelled made-up, fixing it is binding-lane work): 0070d510 CAnimateThing::ClearCombinationAnims (calls 0070b8a0 ?Clear@CRetailList_0070b8a0@@ = std::list<CAnimSet>::clear CAND), 00697b60 CGameCameraManager::SetLeftStickLookAroundVector (jmp 0084cf60, made-up callee name).
  Rule-3 home candidate (pending RULE 3 CONFIRMED): 0077c860 CWorldMap::CThingFilterBase::operator() (header inline virtual, retail out of line; FableWin only).
- LF5_VSTUB_1 + 00bca100 CEngineDynamic3DResourceManager<..>::GetTotalBytesAllocated (shared CEngineVertexBufferPool.h + explicit inst.), MATCH.
- LF5_LDCACHE_1 ($S/p9_lf3/kits, hdr CLocalDetailCacheMap.patch GETCACHEDOBJECTCOUNT opt-in): 00bddd90 GetCachedObjectCount return 0, MATCH.
  Skipped: 00aad110 ??0CWaveLoader (header has inline ctor; out-of-line retail copy = rule-3 home candidate, pending RULE 3 CONFIRMED).
- LF5_VSTUB_1 + 006571f0 CDrawAbilityButtonsPC::Draw (local PC class over shared CDrawAbilityButtons header), RELOCATION_MATCH. Held: 00a5ee40/00a632f0 Set (nested CStateBlock members unrecovered).
- Families looked at and left (finding): def implicit destructors on made-up ?CTCInventoryItem_OnDie@@YI.. (14 definers) / ?CPatchTesselationEdgeStrip_dtor@@YI.. (12) = compiler-generated ??1XDef COMDATs (pick-any homes: rule-3 territory, pending RULE 3 CONFIRMED);
  morphed-mesh Update 00b9e570 / 00bd2b70 / 00bd2d50 (stand-in ?U@C@@QAEXAAUP@@K@Z) need their callees 00becba0 / 00bebe90 respelled first (both define made-up spellings; nobody defines the PDB names).
- Census FINAL_OK 5eb979f7b7 (22:59) then refresh18 FINAL_OK a1bfaed539. Rebuild chain started 23:03 ($S/p9_lf5/build_r2.log), BASE d8f3355b8f.
- Rule-3 pilot homes comdat_cmp (tools/homecmp2.sh, logs p9_lf5/homecmp_a.log / homecmp_b.log): every TU that includes the header opt-in or names the
  function was compiled; copies: HITLOCS 00816390, 00816ac0 IDENTICAL; DISPFADE 00435530 IDENTICAL; EVTMGR Game/Sound 006f9ee0, 006fabf0 IDENTICAL.
  Others only reference the out-of-line copy (no definition). homes.tsv + metas.py add the README home-change notes.
- LANE PROVEN received ~23:12; pilot gate chain queued on lf5lock (gate_pilot.log)
- LF5_SELFFIX_1 ($S/p9_lf3/kits): 00533cc0 CComponent::AddChildDynamically (shared header, RELOCATION_MATCH; now emits a pick-any _M_insert_overflow copy like 6 other objs; old ref was made-up CCountedVector unresolved), 00a62960 CCriticalSectionLock::Release (shared header PASS32), RELOCATION_MATCH.
  Left: 004e0a05 vs 00c5d550 both ??0CFireEffectCreationSet (P1 each); 006a75d0 vs 006c4560 both ??RCThingFilter_AICreatureHasProperty (P1 each) — duplicate retail bodies, need a ruling on which keeps the name. 004b7980 vs 006aeb10 both ??8CDefString@@QBE_NABVCCharString@@@Z (006aeb10 map CAND GetStringAsCharArray is wrong: that is 009d49f0).
- 23:19-23:22 GATES_PASS: LF1_HITLOCS_1, LF1_EVTMGR_1, LF1_DISPFADE_1 (reported to main). Main: EVTMGR not queued; data globals must be PGameEventManager / PSoundEventManager (3 sources).
  Fixed: hdr patch declares P names; kit src adds 006f9ee0 / 006fabf0 / 006faa90 + tests 006f9ee0 / 006faa90 (word renames); HAND.in 8 lines; metas.py note. Rebuild+regate queued (evt_r3.log).
- LF5_HITEV_1: LEFT 1 (00810f70 objeq: callee made-up cons_helper_008688c0 -> IsShotStrike), HAND.in line added; rebuilt in evt_r3 chain.
- LF3_DATABANK_2 LEFT 1 fix: 00a635d0 owner_rows += 009e2b40 (map lacked the CFontBank_009e2b40 -> CFontDataBank::GetFontInfo line); rebuild queued
- HOLD LF3_RENDER_2 (BUILD_FAILED at b3128e99cd): binders 00bf9cc0 / 00bfa8a0 now (correctly, on the shared headers) reference the PDB
  ?SetupPrimitiveDesc@CLocalDetailPrimitiveRepeatedMesh@@AAE?AUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@XZ / ..MeshZSpriteBatch..AAE..ZSprites@@XZ.
  ZSprite callee 00bf9fa0 already defines its PDB spelling (old refs from 00bfa8a0 / 00bfacc0 are unresolved today) -> fixable with a HAND line.
  RepeatedMesh callee 00bf9bc0 defines made-up ?SetupPrimitiveDesc@RepeatedMeshView@@QAE?AUCAddMeshDesc@@XZ (CAND, 2 PDBs agree on the name), also called by 00bfaba0:
  the kit must widen to 00bf9bc0 (self respell onto the shared header) + 00bfaba0 / 00bfacc0 binders. Not done this session.
- RESERVED_HIT (plan5 parked D6_shared_other.part1.tsv): LF5_TCMSG_1 all 5 rows (004cb770 005d8cb0 0071b820 007a6670 007e8330). Batch request to main pending other builds.
- LF5_PGUI_1 BUILD_FAILED: 00437ff0 callee made-up ?Run_00646709@Sub -> ?Clear@CDrawHighlightingTargetingCursor@NPlayerGui (00646709 defines it); HAND_ADD added, rebuild pending
- 23:40 chain4 queued (rebuild 7 lane-3 kits with HAND_ADD fixes; gate L1B + RESERVED_OK lane-3 kits). Reserved batch sent to main.
- 23:45 main released plan6 P1.tsv lines 88-94 (1c7b4db096) for the 7 reserved kits; chain5 queued to gate them after chain4.
- LANDED: LF1_HITLOCS_1 (2a894bd15e), LF1_DISPFADE_1 (ddc7f1217f). EVTMGR_1 regated PASS at 1c7b4db096 with P names (home copies re-verified IDENTICAL with ?PGame/PSoundEventManager relocs). CDisplayEngine.patch moved to hdr_landed.
- VSTUB: dropped 006571f0 (its callee 00651b04 is in LF6's LF2.txt; source kept in p9_lf5/dropped). DRAGONMODE: 008d69d0 / 008d6aa0 now RESERVED_HIT (parked D6) -> second request to main.
- main widened P1 line 91 to 008d69d0 008d69f0 008d6aa0; DRAGONMODE added to chain5 gates.
- TCUNLOAD 00744f80/007fb230 now parked hits -> third request sent. SELFFIX 00533cc0 LEFT (insert_overflow callee) -> HAND_ADD; rebuild in chain5.
- main released P1 line 95 TCUNLOAD (9afac5a859); added to chain5 gates.
- SELFFIX 00533cc0: added FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY -> no NEQ pick-any copies (insert_overflow external). Definer counts corrected in VSTUB/GAPPCLEAR/LDCACHE/TCUNLOAD (crefs word-count bug, +2); RELABEL MESHVOL(2)/LDCACHE, MOVES_ADD PGUI/TCUNLOAD/VSTUB.
- LF3_RENDER_2 split: kept 00b31ff0/00b9d650/00b32000/00baa780/00bfa8a0 (+HAND_ADD 00bfa8a0 SetupPrimitiveDesc -> 00bf9fa0); repeated-static-mesh trio 00b31fe0/00b991d0/00bf9cc0 held in kits/HELD_RENDER_REPEATED (needs 00bf9bc0 port + 00bfaba0 binder). Rebuild+gate in chain5.

## Pending rule-3 homes (await RULE 3 CONFIRMED; none prepared as kits yet)
- 0077c860 CWorldMap::CThingFilterBase::operator() (FableWin 0x0263EC40; header inline virtual `{return true;}`; retail out-of-line copy = vtable slot).
- 00aad110 ??0CWaveLoader@@QAE@XZ (Ego_r 0x00C194F0 + FableWin; header inline empty ctor; retail out-of-line `mov eax,ecx; ret`, called by ref).
- def implicit destructors on ?CTCInventoryItem_OnDie@@YI.. (14 definers) / ?CPatchTesselationEdgeStrip_dtor@@YI.. (12 definers): ??1CDegradableDef / CMaterialDef / CHeroAbilityDef / COpinionSourceDef / ... COMDATs.
- rtti_conflict ??_G rows (CCombatAbility*Data, CReactionMatch_*, CSB*, CBankStateBlock*, CIVCountedPointeeBase-derived engine primitives): gthin form, NOT approved -> holds.
- HITEV gate stop: 00810f10 HEAD test called the old free function (LINK_FAIL); new 00810f10_test.cpp (model); chain6 rebuild+gate. VIEWBASE_1, SHOTDEF_2 GATES_PASS.
- DATABANK_2 gate stop step 8: stale inherited MOVES_ADD (split_fixable) contradicted the better agree_pdb; MOVES_ADD dropped, EXPECTED_MOVES cleaned; regate in chain5.
- main queued TREEFILER_1, DDFIX_1, MESHVOL_1 (TREEFILER confirmed not rule 3).
- QCARD_1 GATES_PASS (reported). SELFFIX stale gate stop step 8 -> MOVES_ADD 00a62960 split_pdb_multi->split_fixable (alias left: 009d5b60 ?Unlock@CCriticalSectionLock_Retail). TCUNLOAD stale pass ignored (chain5 regates).
- TCMSG gate stop 6b: 007e8310/007e8590 local views define GetType inline (pick-any) v strong row 007e8330 -> declaration edits added to kit; chain7 rebuild+gate.
- 00:46 status: GATES_PASS reported: HITLOCS, EVTMGR(regated), DISPFADE, SCROLLMAX, QFAIL, DMGFX, INVMAP, PMODE, PROFVID, VIEWBASE, SHOTDEF_2, LF3_MISC, DDFIX, TREEFILER, MESHVOL, QCARD, PGUI, CMODE, GAPPCLEAR, LDCACHE, VSTUB, SELFFIX.
  Pending chains: chain5 (TCUNLOAD, RENDER_2, DATABANK_2 gates), chain6 (HITEV), chain7 (TCMSG), chain8 (PERSISTVEC, DRAGONMODE rebuild+gate).
- HITEV: census stop (residual text hit of old CanBeHitByMeleeStrike stand-in, 0 binders) -> POST_BUILD.sh RESIDUAL_OK; chain6b.
- 01:25 chain6b running (HITEV). chain8 never ran (empty log) -> folded into chain10. RENDER_2 gate stop step 8: 00baa780 split_unknown->split_fixable is honest
  (2nd spelling ?UpdateRepeatedZSprite@CEnginePrimitiveManagerRepeatedZSpritesMethods@@QAEXABUCEnginePrimitiveHandleNative@@ABUCRepeatedSpriteDescription@@@Z bound by
  native view 00baba70 = binding-lane respell, LF6) -> MOVES_ADD. TCMSG LEFT 007e8310/007e8590 ("no kit pair") -> HAND_ADD identity lines (GetType, target 007e8330).
  chain10: gate RENDER_2; build+gate TCMSG; build+gate PERSISTVEC, DRAGONMODE.
- 01:28 GATES_PASS LF3_RENDER_2 (d66c45e117), LF5_TCMSG_1 (8f3ef180dc) -> reported to main.
- HITEV regrade FAIL: test printed "00810f10_TEST PASS" but the row's PassPattern is OK_00810f10 (build_candidates.ps1) -> fixed; chain12 rebuild+gate.
- PERSISTVEC_1 RESERVED_HIT: 00614230 / 00615e10 (parked D6) are not in plan6 P1 line 94 (15 addrs) -> ask main to widen (batched with PV2).
- NEW KIT LF5_PERSISTVEC_2 ($S/p9_lf3/kits): 13 TransferableVector slots, all RELOCATION_MATCH:
  Resize 0049b860 (CCharString), 006c9de0 (pair<long,COpinionDeed*>), 006d4aa0 (pair<CCharString,long>), 007b5310 (CCrimeWaitingForBribe);
  TransferOut 0057f754 / 005c0e41 / 00614000 / 006d3810 / 0074cdd0; TransferIn 00580159 / 005c20d8 / 006d4180 / 0074cda0.
  hdr patches (new): CPersistTraits_pair.patch (applies after CPersistTraits.patch; HDRS syntax name=patch, mk_lf3.sh line 13 extended),
  NInventory_CTCInventoryBase.patch (CITEM_DEFAULT_CTOR), CCrimeWaitingForBribe.patch (DEFAULT_CTOR), fable_containers.patch (stlport/, RESIZE_BOTH_FORCEINLINE).
  Left: 00f349b0 (T unnamed, OPEN). All 13 addresses parked D6 -> release request needed. chain11 = build only.
  DEPENDS on PERSISTVEC_1 (shared CPersistTraits.patch): land PV1 first, then move CPersistTraits.patch to hdr_landed and drop it from PV2 HDRS.
- NEW KIT LF5_AISTATE_1 ($S/p9_lf3/kits): 008302c0/d0/e0 CThingAICreature IsStateGroupPresentAndEnabled / SetStateGroupEnabled / SetAllStateGroupsEnabled (PBrain forwarders, off ?Run@T),
  hdr CThingAICreature.patch (ISSTATEGROUPPRESENTANDENABLED) + CAIBrain.patch (STATEGROUPENABLED). Not parked. chain13 build+gate.
- NEW KIT LF5_PMESHOBJ_1: 00a11750 / 00a11800 CPhysicsMeshObject::GetNoHelperPoints / GetNoDummyObjects (off ?Run@T), hdr CPhysicsMesh.patch + CPhysicsMeshObject.patch. Parked D6.
  Left 00a11810 GetAllDummyObjectNames (callee 00a6d090 made-up local-model spelling; needs its port first).
- 01:55 batched release request sent to main: PV1 widen (00614230 00615e10), PV2 (13), PMESHOBJ (2). Gate PV2/PMESHOBJ only after release.
- 01:50 main released P1 line 94 (+00614230 00615e10), line 96 PV2, line 97 PMESHOBJ (4d61d2689b). PV2 gate only after PV1 lands.
- GATES_PASS LF5_PERSISTVEC_1 (af6783159b) reported. Reserved recheck pending a tree at/after 4d61d2689b.
- DRAGONMODE regrade 2/3: HEAD test of 008d69f0 linked old made-up name -> new model test src/008d69f0_test.cpp (REARUP_OK); mk_lf3.sh now copies kit tests (rebuild/tests). chain15.
- NEW KIT LF5_CLOTHBONES_1: 00ac3ae0 C3DClothPrimitive::GetUsedBones (off ?Run@T), hdr CParticleProgram.patch + C3DClothPrimitive.patch, not parked. chain14 (with PMESHOBJ).
- NEW KIT LF5_GATHERPT_1: 007ffd40 CTCGatherPointBuilding::IsPointInside (vftable slot 28; off ?Run@T), local class over CTCGatherPointBase.h. Parked D6 -> next batch request. chain16 build only.
  Finding: 007ffd50 = CTCGatherPointBuilding::Init, 007ffd60 = CTCGatherPointRadialArea::IsPointInside (placeholder vfunc names; NAME_FIXES).
- 02:10 disk cleanup per main: landed kits' _work + gate dirs removed (landq.done); p9_lf3 1.2G, p9_lf1 180M. Clean each kit after landing.
- 02:15 main: hold new gates until census final_refresh19 FINAL_OK -> gate_kits.sh now waits for it (line 3).
- Surveyed, not kitted (order-only evidence, scripts have no RTTI vftables): 00d9f1a0 likely CQ_MinionCampScript::CMC_Minion::OnPredicateFail (FableWin/Ego_r order Init, OnPredicateFail),
  00e82940 likely CV_FisticuffsClubScript::CFisticuffsClubRing::OnPredicateFail (order GetParentScript, OnPredicateFail, Main); both forward to the parent script (+0x14).
- 02:30 PV2 BUILT (0 LEFT, 25929 includers / 8 differ, all proven). MOVES_ADD 7 (callee traits rows split_fixable; 00580194 agree_unverified->split_fixable; 00f349b0 standin->agree_unverified).
  Gate PV2 ONLY after PV1 lands (then move CPersistTraits.patch to hdr_landed, drop from HDRS, rebuild, gate). NAME_FIXES follow-up: 6 callee traits rows to respell.
- 02:31 GATES_PASS LF5_HITEV_1 (1621355589) reported.
- 02:40 main ship check: HITEV not queued — 0094e530 had local CEventBase/CEventHitBase/CEventHitBy. Ported onto shared headers (00738a80 form:
  NEntityEvents_CEventHitBase.h, NEntityEvents_CEventHitBy.h (CEVENTHITBY_TYPE StatGetType), EventFilters.h (+CISHITEVENTHITBYEXPLOSION opt-in), CFilter_Bind2.h,
  CTCEntityEvents.h list; inline body for CIsEventCreatedAfter::operator() in the TU). RELOCATION_MATCH. chain17 rebuild+gate.
  Moved landed LF1 hdr patches (CQuestManager, CTCInventoryMap, CThingCreatureBase, CThingGameObject, CUserProfileManager, NAnimationEvents_CManager, NThingShot) to p9_lf1/hdr_landed.
- AISTATE gate stop step 8: 008302d0/e0 split_fixable->catalog_standin (manifest names Forward_..._via0x1a8_<addr>) -> RELABEL 3 lines; 008302c0 split_unknown->split_fixable
  honest (008508b0 TargetCreatureLikelyToReactToDeed binds made-up ?IsInScriptGroup@CThingAICreature@@QBE_NABVCCharString@@@Z at 008302c0: binding lane) -> MOVES_ADD. chain18 regate.
  Pre-emptive RELABEL added: PMESHOBJ (sub_ names), CLOTHBONES (Forward_GetUsedBones_via0x4), GATHERPT (vfunc_28 / CTCGatherPointBuilding).
- 02:50 main: ?MakeOne@@YAPAXXZ collision. Survey: 210 landed rows define an external MakeOne (204 `void* MakeOne()` = ?MakeOne@@YAPAXXZ, 6 typed NUISystem ones unique).
  Fix proven on 0065ed59: anonymous namespace keeps vtable/??_G (static drops them: leaf gone); objeq_rename PASS with map ?MakeOne@@YAPAXXZ -> ?MakeOne@?A0x..@@YAPAXXZ (normalised).
  KIT LF5_MAKEONE_1: 196 rows (204 minus 11 whose tests call MakeOne: 0041c500 0041c88f 0041c8c5 0047ce87 0047cebd 0047cef3 00493ff8 0054a480 009fbd00 00a37b50 00c3c840 — wait 8 of those are void*; held: tests need rewriting).
  None paused / in-flight / parked. chain19 build only.
- 02:45 GATES_PASS LF5_PMESHOBJ_1 (0341fc64ff) reported. CLOTHBONES tracker stop: 00a8fcf0 binds made-up ?GetUsedBones@C3DClothPrimitive@@QAEXAAUCBoolArray@@@Z -> MOVES_ADD; chain20 regate.
- 02:50 GATES_PASS LF5_DRAGONMODE_1 (50b02d0f54) reported.
- 03:00 RULE 3 CONFIRMED (f7887154cc): (a) inline+address-of helper, (b) guarded header opt-in body + helper; in-class/unit/no-helper and Option S thin allowed but first three kits of each to main first. MAKEONE_1 approved.
- New group-1 items from main (resume2/r3v_evidence/preexisting_lnk2005.txt). Survey:
  ?Compare_00411570@@YIJPBD0@Z: 34 rows define it strongly (not 7): 0047547d 004754c6 00475861 004758e3 004759ad 00475d07 00475d50 004affa0 004b0030 004b2fe0 004b3060
    004b3260 004b33e0 004b35e0 004b91f0 006b9460 00702b10 0075d2b0 00787f29 008d04e0 008d19a0 008d1fd0 008d29c0 008d2bb0 008d2d90 008d2f80 00a26530 00cbf9de 00e32080
    00e569d0 00e5f2b0 00e6a000 00ec2240 00ee07e0. They define the body under `#pragma auto_inline(off)` as a same-TU stand-in so VC7.1 sees the callee (writes no memory).
    Retail name of 0x00411570 is ?Compare@?$CBasicString@D@@KIJPBD0@Z (landed, explicit instantiation; fable_string.h BODY opt-in FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
    gives the in-class template body; 0x00D21B40 emits it pick-any EQ). Fix = rule-3 (b): each row includes fable_string.h with the BODY opt-in instead of a local
    Compare copy (the call binds the PDB name; the copy becomes pick-any). Needs a per-row port off local CBasicString/CCharString models. NOT STARTED (context budget).
  anon namespace would NOT do for Compare: the call must bind the 0x00411570 symbol, not a per-TU copy.
- 03:10 advisor: PV2 HAND lines broke callee links (callee selves made-up pointer spellings -> PDB spelling unresolved). Checked each: 8 rows break
  (0057f754 00580159 006c9de0 006d3810 006d4180 0074cda0 0074cdd0 007b5310) -> moved to kits/HELD_PERSISTVEC_3 (need callee respells in same kit).
  PV2 trimmed to 5 rows (0049b860 005c0e41 005c20d8 00614000 006d4aa0), HDRS = CPersistTraits=CPersistTraits_pair + NInventory_CTCInventoryBase
  (no fable_containers / CCrimeWaitingForBribe patch; independent of PV1). chain21 rebuild. Main released line 96 for the 13; the 5 are a subset.
- MAKEONE held list corrected: 0041c500 0041c88f 0041c8c5 0047ce87 0047cebd 0047cef3 0054a480 00c3c840 (not 00493ff8). 0065dd4a is in the kit.
  Further MakeOne collisions: 37 rows `void* MakeOne(CThing&)` (?MakeOne@@YAPAXAAVCThing@@@Z), 4 rows `MakeOne(CThing*, CThing*)`; list p9_lf5/makeone_thing.txt -> follow-up kit.
- 03:15 GATES_PASS HITEV_1 (50b8726183, regated) and AISTATE_1 (ce3bcca617) reported; PV2 trim, MAKEONE held-list correction, GATHERPT release request, Compare plan sent.
- 03:20 main queued HITEV_1 (b4618ba049), AISTATE_1 (f099cb78a5); released GATHERPT (P1 line 98). chain22: gate GATHERPT, PV2, MAKEONE (after their builds).
- 03:30 MAKEONE_1 built (196 proven, 0 LEFT); META written.

## RESUME POINT (03:20, LF5 handback)
Running detached (lf5lock): chain20 = regate LF5_CLOTHBONES_1 (waiting on gate_slot); chain21 = rebuild LF5_PERSISTVEC_2 (5 rows);
chain22w = waits for chain19+chain21 BUILD_ALL_DONE, then gates GATHERPT_1, PERSISTVEC_2, MAKEONE_1 (chain22.sh). Logs: $S/p9_lf5/chain2*.log.
Gated, not yet queued by main: LF5_TCMSG_1, LF3_RENDER_2, LF3_DATABANK_2, LF5_PERSISTVEC_1 (reserved recheck after a tree at 4d61d2689b), LF5_PMESHOBJ_1, LF5_DRAGONMODE_1.
Queued by main: HITEV_1 (b4618ba049), AISTATE_1 (f099cb78a5). Landed: see landq.done.
Next work (approved): (1) Compare_00411570 pilot — one row (e.g. 008d04e0) onto fable_string.h FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (0x00D21B40 form),
  comdat_cmp the copy v home 00411570, send main the row + its 6b line + a LEAFEQ on a caller before scaling to the 34; 00787f29 also fixes ??8CBasicString<char> v 00523cf0.
  (2) MAKEONE_2: 37 `MakeOne(CThing&)` + 4 `MakeOne(CThing*,CThing*)` rows (p9_lf5/makeone_thing.txt), same anon-namespace recipe (check tests that call them).
  (3) MAKEONE tests follow-up for the 8 held rows. (4) HELD_PERSISTVEC_3 (8 rows + 8 callee respells). (5) HELD_RENDER_REPEATED. (6) other link-test singles:
  IS_THING_ALIVE<CIntelligentPointer<CThing>> (0065b854), ??0CActiveEntityScriptBase (00ce1200 v 00ce1110), CSpawnedFuncPhase3/Ambush ctors (00d16bb0, 00f08c30), CThingCreatureBase::IsBlocking (0085bd70 v 00664d00).
