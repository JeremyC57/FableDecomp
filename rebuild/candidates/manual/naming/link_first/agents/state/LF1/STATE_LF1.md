# LF1 state: handback 2026-12-19 08:05 (owner STOP order)

LF1 is the link-first producer for group 1 (collisions) below 0x00900000.
- Kit sources: /tmp/claude-0/s/998039617953/scratchpad/p9_lf1/kits/<KIT>/ (KIT.tsv, src/, HDRS.txt, HAND.in, META.json, optional POST_BUILD.sh).
- Built outputs: /tmp/claude-0/s/998039617953/scratchpad/codex_review/kits/<KIT>/.
- Gate logs: /tmp/claude-0/s/998039617953/scratchpad/p9_lf1/gate/<KIT>.log.
- Driver: /tmp/claude-0/s/998039617953/scratchpad/p9_lf1/tools/run_kits.sh KIT... Run it detached (setsid nohup ... &); run_in_background kills it at 30 min, which is how run9 died.
- Tools: /tmp/claude-0/s/998039617953/scratchpad/p9_lf1/TOOLS_LF1.txt.
- Older notes: /tmp/claude-0/s/998039617953/scratchpad/p9_lf1/STATE_LF1.history.md.
- No LF1 process is running. I stopped run14 (it was gating PMODE_1, which had 0 rows proven because of header policy) and the run15 waiter.

## Committed by main (done)
NOHDR_2, BOSS_1, GIFT_1, THINGBANK_1, NOHDR_1, and earlier INVTRADE_1, INVSTR_1, CMANAGER_1, HITLOC_1, XMV_1, BERSERK_1, SHOTDEF_1 and the HP_ hport kits.

## In progress: built, not yet GATES_PASS. Next step for each: re-gate with run_kits.sh. All are free in reserved.py.
Before gating, run `cd $FABLE_ROOT; python3 /tmp/claude-0/s/998039617953/scratchpad/p9_lf1/tools/hdrpol.py <KITS>`. It must print nothing (test files count too).

1. **LF1_HITLOCS_1**
   - Row: 0x00814BE0 CTCHitLocations::GetPDefaultHitLocation. Rule 3 pilot home 2 of 20.
   - Last gate: CHAIN_STOP census on the generic stand-in ?DrawGetEnvironment@@YIHPBE@Z. That symbol is D-only in coff.tsv, at 11 other addresses, with no U/R anywhere.
   - Fixed: POST_BUILD.sh adds the RESIDUAL_OK line (coordinator ruling (c)) and drops the residual LEFT line.
   - Watch for a possible tracker mismatch (FINDINGS: split_fixable->catalog_standin, predicted agree_pdb). If 6b stops on it, set EXPECTED_MOVES by hand as for BOSS_1, or ask main.
   - The earlier PassPattern fix is in.
2. **LF1_EVTMGR_1**
   - Rows: 0x006F90B0 / 0x006F90C0 NAnimationEvents::GetGameEventManager / GetSoundEventManager. Rule 3 pilot homes 16 and 17.
   - HDRS: NAnimationEvents_CManager.
   - Both RELOCATION_MATCH, IDENTICAL to 006f9ee0 / 006fabf0.
   - Last gate: CHAIN_STOP census on the generic stand-in _GetGlobal (D-only, no U/R).
   - Fixed: POST_BUILD.sh adds the RESIDUAL_OK line and drops the LEFT lines.
   - HAND.in respells the data symbols g_value_013babb4/bc to GameEventManager / SoundEventManager.
3. **LF1_VIEWBASE_1**
   - Rows: 0x00640000..30 NDisplayView::CViewBase GetWorld / PeekWorld / PeekDisplayEngine / GetDisplayEngine (Ego_r order = retail; [+24h] vs [+28h] split them into two pairs).
   - Folded binder: 0x0069E8F0 CView3DThirdPerson::GetCamera -> PeekWorld().GetCurrentRenderCamera(info) on the shared CWorld.h, RELOCATION_MATCH.
   - POST_BUILD.sh adds RESIDUAL_OK and the table delete (ruling (c)).
   - Last build reverted 0x0069E8F0 because of header policy (its test defined class CWorld). Fixed: the test's stand-in is now CRenderWorldStandIn.
4. **LF1_PROFVID_1**
   - Rows: 0x00548670 / 0x005486F0 CUserProfileManager::GetAntialiasing / GetScreenAspectRatio. FableWin only, one PDB, so no descriptive line. Both MATCH.
   - HDRS: CUserProfileManager (new VIDEOGETTERS opt-in).
   - Last build reverted both because of header policy (test-local class CUserProfileManager). Fixed: the tests use CUserProfileManagerModel.
5. **LF1_PMODE_1**
   - Rows: 0x006334F0 / 0x00633510 CPlayer::UninitModeClickPastText / UninitModeCutScene (Ego_r 0x00553AA0 / AC0 + FableWin). RELOCATION_MATCH. No header change.
   - Last build reverted both because of header policy (test-local CPlayer / CAInputProcess). Fixed: *Model names.
6. **LF1_SCROLLMAX_1**
   - Row: 0x0041CF2C NUISystem::CManager::GetDescriptionScrollingToMax (MATCH; opt-in already landed by CMANAGER_1).
   - Folded binder: 0x0053EDA0 CScrollingViewport::ScrollChildren, fully ported onto the shared NUISystem headers as the coordinator asked. RELOCATION_MATCH (probe k48).
   - The port showed that retail's slot-33 call (+0x84) is CComponent::ChangeTargetPositionDelta, not ChangePositionDelta as the old local view named it.
   - Test: CManagerModel. Never gated.
7. **LF1_QFAIL_1**
   - Rows: 0x004AF280 CQuestManager::IsQuestFailed and 0x006A73E0 CThingFilter_IsUnconscious::operator(). Both MATCH, both always-false stubs (a design choice, not a retail bug, per main).
   - HDRS: CQuestManager (ISQUESTFAILED decl-only opt-in at the end of the class, public, nothing after it).
   - Tests use *Model names. Never gated.
8. **LF1_DMGFX_1**
   - Rows: 0x00661EE0 GetDamageEffect, 0x00838A30 CThingGameObject::IsVulnerableToMelee, 0x008444A0 (KickCreature, full shared-header port).
   - HDRS: CThingCreatureBase, CThingGameObject.
   - Released from Codex by the owner (07:30). Its gate was stopped mid-run (run6), so it needs a fresh gate on HEAD.
9. **LF1_INVMAP_1**
   - Row: 0x005FAD30 CTCInventoryMap::FakeClosingScreenPC, with binder 0x00584FE3 folded. HDRS: CTCInventoryMap.
   - Released from Codex; never gated on HEAD.
10. **LF1_DISPFADE_1**
    - Row: 0x004349E0 CDisplayEngine::IsInitialFadeActive. Rule 3 pilot home 7 (re-granted after the Codex release).
    - Binders 0x00488A80 / 0x00488AB0 folded. HDRS: CDisplayEngine.
    - Released from Codex; never gated on HEAD.
11. **LF1_SHOTDEF_2**
    - Row: 0x007BEFA0 CTCShotDefinitionBase::CanBeHitByMeleeStrike, with binder 0x00857250 folded. HDRS: NThingShot_CTCShotDefinitionBase.
    - Released from Codex; never gated on HEAD.

## Planned (no kit yet)
- 0x00810F60 / 0x00810F70 NEntityEvents::CIsHitEventHitByExplosion / CIsHitEventHitByShot::operator()(const CEventHitBase*) const (Ego_r 0x00807080/90 + FableWin; 0x10 apart, as in retail). Probe in /tmp/claude-0/s/998039617953/scratchpad/p9_lf1/k49.
  - The probe compile hung or timed out twice under load. Retry it.
  - proot has a new EventFilters.h opt-in FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITBYEXPLOSION.
  - The callee 0x008688C0 is CHitParameters::IsShotStrike (tracker); 0x00810F70 currently calls the undefined cons_helper_008688c0.
  - The binder 0x0094E530 binds a wrong spelling, ??RCIsHitEventHitByExplosion@NEntityEvents@@QBE_NABUCEventBase@@@Z. Fold it (fold rule; the family's lowest address is LF1's).
- Rule 3 pilot candidate, not requested: CTCHitLocations::SetPDefaultHitLocation, the same shape as HITLOCS. Ask main for a slot first. The coordinator said to wait for 20 before scaling rule 3.
- Other candidates: /tmp/claude-0/s/998039617953/scratchpad/p9_lf1/cand_strong.tsv (strong collision families below 0x900000). Exclude CX1_owned.txt and reserved.py hits. Only link-breaking items are in scope.

## Holds
None outstanding. 0x006F90B0/C0 were dropped from NOHDR_1 and redone as EVTMGR_1 under pilot slots. The HITLOCS route took 3 attempts (an includer declaration changed the leaf; __forceinline still emitted a copy; the friend/field read was refused by main) before rule 3 pilot slot 2.

## Pilot slots held by LF1
2 (HITLOCS_1, 0x00814BE0), 7 (DISPFADE_1, 0x004349E0), 16 and 17 (EVTMGR_1, 0x006F90B0 / 0x006F90C0).

## NAME_FIXES (to hand to main)
- ?GameEventManager@NAnimationEvents@@3V?$CCountedPointer@VCManager@NAnimationEvents@@@@A / ?SoundEventManager@... (013BABB4 / 013BABBC): Ego_d carved names PGameEventManager / PSoundEventManager (one PDB). EVTMGR_1 uses the shorter spelling from the existing header; main should decide which one stands.
- XMV data LeftAlignText / NoHangulWordWrap (main has already noted it).

## Things only in my head (now written down)
- 0x00633670 defines ?UninitModeClickPastText@CPlayer_Methods@@...; the tracker and 0x0121AF20 say UninitModeYesNoQuestion. Forwarded to LF4 by main.
- respell_batch's header policy compares each kit src AND test against HEAD. A test that newly defines a class with a shared header (CWorld, CPlayer, CThing, CQuestManager, CUserProfileManager, CManager...) reverts the row. Use *Model names in tests (tools/hdrpol.py checks this).
- The census 3b grep for a stand-in with no '::' is the bare mangled name or a substring (for example _GetGlobal), so other collision definers and substrings hit it. Answer it with a RESIDUAL_OK line (POST_BUILD.sh) after proving the symbol has no U/R in coff.tsv.
- reserved.py --kit on an unbuilt out dir prints RESERVED_OK trivially. Use address mode (reserved.py ADDR...) when planning.
- proot is based on the old $T (cd3365ecef). Header patches apply by context on the HEAD that p5_reset fetches.
