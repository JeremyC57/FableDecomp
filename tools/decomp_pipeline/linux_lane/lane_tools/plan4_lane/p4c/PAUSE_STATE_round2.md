# Agent C (PLAN5 lane C) pause state, round 2, 2026-12-17

Round-1 note: PAUSE_STATE_round1.md. Owner rule: agents never commit or push; kits go to $S/p4c/kits/<KIT>/ and a SendMessage to "main".

## Round 2 kits (all handed to the coordinator)
| kit | base gated | rows | moves | coordinator commit |
|---|---|---|---|---|
| P5C_MT_1 | 7bfbbe6f27 | 007daef0 | 1: 01383c98 agree_descriptive->agree_pdb | (committed + queued by coordinator) |
| P5C_EP_2 | d6292b8771 | 01229b40, 0121ef70, 0122aad0 + 5 rewitness | 8: 0121ea20/0121eba0/0121ebc0/01223fc0/01224c50/0122aad0 standin->agree_std, 01229b40 split_unknown->standin, 013badd8 split_unknown->agree_descriptive | f9a25a7adb |
| P5C_HEAP_1 | f9a25a7adb | 11 binders | 6: 013d2e38/01437450 ->agree_pdb, 013d7e50/01427e20 ->agree_descriptive, 012244f0/01224780 standin->agree_std | 27fa9f7daf |

## Rulings received (round 2)
- B7: no pilot. Each class's B7 vftable record rides in that class's header-round kit. 0x012B37FC went to Codex (3 of 5 binders RESERVED); dropped from lane C.
- 013badd8 `_$S2` descriptive line: the coordinator fixes it after EP_2 lands.
- RD_2: wait for the coordinator's message (census delta after RD_1).

## Queue (coordinator order)
1. **EP thin-row kit (next, P5C_EP_3)**, after P5C_HEAP_1 lands (it changes 0122ac70 / 0122acb0):
   - the ClearCachedDefs stand-in thunks 0122ac70 / 0122ac90 / 0122acb0 (`?ClearCachedDefs@@YIXXZ`, 3 addresses, HEAD LNK2005)
     -> Option S thin rows of 012244f0 / 01224540 / 01224590 (Leaf `_$E2`, test = self-contained model, the P5C_EP_1 / ep_build_c.py form)
     + a DATUM_WITNESSES line for 0122ac70 -> 013d2e38 (agree_pdb, so it closes); the other two go to standin (datums agree_descriptive).
     Screen the emitted `_$E2` against retail first (ep/tools/ep0_screen_n.py). Delete `?ClearCachedDefs@@YIXXZ` table/self lines if it is the last binder.
   - hand thunks 01228bf0 (`?Release_013b89a0@@YAXXZ`, init 0121a3b0, CGameJoystickManager::PClass, CStatic stand-in) and
     01229a20 (`?DisplayProgress@@YIXXZ`, init 0121ed70, CTCCreatureModeManager::RegisteredModes): ruling R2 work (real type in the init TU first);
     a probe per pair; under the efficiency rule one round each, else T3 + FINDINGS.
   - also open from round 1: 0121a040 / 0121a360 / 0121ed80 (CStatic_<addr> stand-in types), 0121e260 (datum 013bab40 three spellings,
     PDB `?WifeAppearanceDialogueGroupStemNames@CTCWife@@0QBVCCharString@@B`, rows bind `2PAV`: a type change), deferred 0122a680 / 01229ba8 (kits_deferred/).
2. **C3 respells.** Screens in $S/p4c/c3/ (cand2.tsv: 14 identifier-only records; binders.tsv from the census cache).
   - Naming caution: several target_or_best picks are weak (013b89c0 picks g_ProgressBlackScreenB, 1 binder, over g_bSaveLoadFailed, 5 binders).
     Ego_d-only candidates worth checking for address evidence: ?GEnableSIMD@@3_NA (0143bc7c?), ?AllowSneakAtAnySpeed@NGlobalConsole@@3_NA
     (01375749?), ?GInitialFadeAllowedToBeActive@@3_NA (01375cdc?). Retail globals use G<Name> style (GGame, GSkipConfigDetection).
   - **FAILED (one round, P5C_EP_3 prep at 27fa9f7daf): 01375550 ConstantFPS** (binders 0057cb7e, 006d8580, 0075aec0, 008c6db0 spell
     g_framesPerSecond / g_FramesPerSecond). Including engine/CMainGameComponent.h and reading CMainGameComponent::GetConstantFPS() emits
     the accessor out of line (`?GetConstantFPS@CMainGameComponent@@SIJXZ` COMDAT + a call), so objeq_rename fails on all 4 (lane
     $S/p4c/fps/out/LEFT.tsv). ConstantFPS is protected, so a free read needs a friend / member context. Needs a T3_ADD line + FINDINGS
     note (send to coordinator). If 01375550 closes, rewitness 013bae70 -> 0121f260 and 013bafe8 -> 0121f7e0 (both then close), and
     17 standin `_$E1` inits bind ConstantFPS (most have no witnessed datum, so they stay open).
3. **Header rounds by unit**, largest first (plan5/OWNER_UNITS.tsv lane C; CDefinitionManager 69 first), one header per kit; each class's
   B7 vftable record rides along (B7 screen: $S/p4c/b7/SCREEN.tsv). Phase P per closed unit.
4. RD_2 when told.

## Lane notes
- Round-2 scripts: gate2.sh / dry2.sh / dry_check2.sh / reset2.sh (worktree $S/wt_p4c2; removed at pause, recreate with
  `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4c2 origin/FullDecomp`). Run them under $S/gate_slot.sh.
- respell_batch prep only takes the owner rows you list: find all binders with `grep -r -F -f pats.txt $S/census/cache` (the table keeps one witness per pair).
- The tracker's R498-2 sees only datums the row WITNESSES in reloc_bindings. A rewitness (TABLE_CHANGES `rewitness`) from a binder to the initializer
  closes an `_$E1` whose datum is agree_pdb. Do not rewitness away from an init whose closure depends on it (012243d0 case). Use DATUM_WITNESSES for thin rows.
- A parent row with local models fails the strict regrade as an owner: list only the thin row as owner.
- Heredocs with backticks: quote the delimiter ('EOF') or the shell runs them.
