# Agent C (PLAN5 lane C) pause state, round 3, 2026-12-17

Round-2 note: PAUSE_STATE_round2.md (round 1: PAUSE_STATE_round1.md). Owner rule: agents never commit or push; kits go to $S/p4c/kits/<KIT>/ + SendMessage "main".
Round-3 scripts: gate3.sh / dry3.sh / dry_check3.sh / reset3.sh (worktree $S/wt_p4c3; recreate with
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4c3 origin/FullDecomp`). Run them under $S/gate_slot.sh.

## Round 3 kits
| kit | base gated | rows | moves | coordinator commit |
|---|---|---|---|---|
| P5C_C3_1 | 17c9baf044 | 16 binders | 13: 01375749/01375cdc split_unknown->agree_pdb (Ego_d one-PDB, ruled proven); 11 split_unknown->agree_descriptive | 6e36f9af68 |
| P5C_EP_3 | e06eb499d9 | 8 rows (5 staged + 3 header-driven owners) | 6: 013b89a0/013bad44 ->agree_pdb; 01228bf0/01229a20 split_unknown->agree_std; 0121a3b0/0121ed70 standin->agree_std | (handed to coordinator) |

## Rulings (round 3)
- RD_2: kPi / kMinusPi NOT built alone (T3 line carried in P5C_C3_1; 12/15 binders are Codex RESERVED). 0x00B314E0 probe failed
  (VC7.1 folds literal / inline-helper chains); FINDINGS in FINDINGS_LOG 4d96450766. RD_2 is closed for lane C.
- Ego_d one-PDB names: a binder relocation that pins the address + matching behaviour is enough (no initializer datum needed).
- Put any FINDINGS note in the kit as FINDINGS.md; the coordinator copies it to FINDINGS_LOG.

## P5C_EP_3 (handed over, gated at e06eb499d9, 6 moves)
- Hand pairs 0121a3b0/01228bf0 (CGameJoystickManager::PClass 0V) and 0121ed70/01229a20 (CTCCreatureModeManager::RegisteredModes 0V):
  real types in the init TUs, thunks -> Option S thin rows, binders 0049bb90 / 0073b130 / 0073a8e0 / 0073ae10 respelt 2V->0V through
  guarded header opt-ins (CGameJoystickManager.h PCLASS; CTCCreatureModeManager.h REGISTRY block private).
- LEFT (T3_ADD in the kit): 0122ac70/ac90/acb0 (thin rows gain ??_G heap copies whose vftable-slot homes 00af8a40/8a70/8ca0 bind ??_E);
  0122ad00/ad20/ad40 (lighting init TUs emit a 10-byte _$E2 v retail 30).
- Lessons: a changed init row is proven by LEAFEQ (`_$E1 _$E1`), not objeq; check every includer that defines an opt-in macro
  (git grep -l over rebuild/src, no head cut) before editing a guarded block; ep_build_c's LEAFEQ map_old / head_leaf can be empty
  or bare (fill the HEAD datum spelling, the mangled self); keep the Option S parents as owners (with HDR_AS_HEAD if their HEAD text
  fails strict headers), or the thin row's copies count as gained.

## Queue after EP_3
1. C3 respells: remaining C3 records (non-identifier: literals, statics) not screened; C1 / D1 rows that close through them.
2. Header rounds by unit (OWNER_UNITS lane C, CDefinitionManager 69 first), B7 record per class, Phase P per closed unit.
3. Lane C NGlobalConsole lead: ~70 Ego_d NGlobalConsole names are not yet bound (list via egod_carved_names minus data_vas);
   bools cluster 0x013756EC..0x01375756 and 0x013B86C9..; C3 / D3 records in those ranges may pin by behaviour (one-PDB).
## Lessons
- Census cache keeps several hashes per row; use only <addr>.<sha1sum of current source>.tsv. Inline COMDAT copies (DoRender's
  EndScreenFadeOut) are not census pairs: respell by hand + owner + RENAME line; respell_batch LEFTs and reverts such rows.
- respell_batch build reverts LEFT rows in the worktree; re-apply hand edits after it, then recompute FILES.tsv sha1.
- A row whose leaf came from a renamed global needs a `// Leaf: _$E1` line (strict leaf).
- decisions_check COVERAGE uses the assigned target's rows_touched: on a tie take the assigned target.
