# PLAN5 agent A: state, round 18 (2026-12-17; handback)

S=/tmp/claude-0/s/998039617953/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round17.md .. _round2.
Worktree wt_p4a18 is removed at handback. To resume: fetch; `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a19 origin/FullDecomp`;
`sed s/wt_p4a18/wt_p4a19/g` gate18.sh -> gate19.sh, vft2/env18.sh -> env19.sh, W= in r11b2/proof.py, r11b5/proof.py.
The gate leaves the kit applied in the worktree: `git checkout -- rebuild` before any gencfg / stage (stage reads HEAD sha1s from the tree).
Kit dir must sit inside the worktree (pending/2026-12-15_plan3/<KIT>) for land_check.sh; copy to $S/p4a/kits/<KIT> after PASS and add
logs/{land_check.log (gate log), GATED_AT.txt, TRACKER_DRY.txt (= <out>/tracker.txt)}.

## Round 18 kits
- P4A_CPU2 PASSED (base 2dc52d646d, 3 moves: 004cbc70 004cbd50 005d8185 split_fixable -> agree_pdb), handed to main. Lane $S/p4a/cpu2
  (new/, cfg/, gencfg.py [header-redefinition check relaxed to subset], stage.py, g1 = run 1 stop, g2 = pass).
  Header opt-ins added: FABLE_RETAIL_CPERSISTTRAITS_NARROW_BINARYIN, FABLE_RETAIL_CPERSISTTRAITS_ULONG_TRANSFEROUT_SIZE (rulings granted 2026-12-17).
  Bool copies of 0045df5e / 0045e37f / 0045ec72 fixed in the kit (speed-mode pragma reset around the non-template member).

## Rulings received this round
- _K (0044b890) + binder 00619130 held as T3 (S2_SELFIX-5, caller port 0057f9e9 = replace its whole stream model); 004c84b0 keeps strong _K.
- TransferOut<K>: ULONG_TRANSFEROUT_SIZE opt-in approved (done in CPU2).

## Next items
1. 0x0054E4F0: source ready, $S/p4a/cup/new/ (CCountedPointer.h include at global scope; LEAFEQ PASS old->new self). 1 move: ride in the next kit.
   Gate will compare the new ::CCountedPointer<NUISystem::CAction> ??4 / ReleaseData / ShareData pick-any copies (agent B family).
2. U228 (0045228f, ruling route (a)): HEAD home is a pad/stand-in model (CShadowSceneB::Put, PrepShadow, local CPersistContext). Needs a
   real-shape Transfer<CDefString>(CDefString&) body (CheckCRC(""), MODE_LOAD_BINARY -> traits TransferBinaryIn, MODE_SAVE_BINARY ->
   WriteSLONG) as a guarded add-only CPersistContext.h inline, home pick-any via helper, 007e1e30 drops its local model (copy 60 v 55 B),
   binders 00463bff 00458d6f 004e5d08 (lane $S/p4a/u228). One build round; else T3 + FINDINGS.
3. Unit leftovers: 007e3820 / 007e3930 (binders 00f33480 / 00f334a0 define strong same-TU stand-in reader bodies: need header body);
   004b85d0 (binder 00569b30 in-class noinline stand-in); 0040fe60 (28 definers) / 00452335 (004e89f7): pick-any home route + copy census.
   Held sources in $S/p4a/cpu2/left/ and mix16/held/.
4. 0x0040EFB0 / 0x00464D23 and 0x005CC6C0 stay T3. Then E1 thin rows, E3, F1, C7, B2 / B6a. D4 waits for assign/a/PILOT_D4.tsv.

## Coordinator rulings after CPU2 (P4A_CPU2 committed e7b321ef8f, queued; under-five size accepted)
- (b) 007e3820/007e3930, (c) 004b85d0, (e) U228: T3 lines only, written into the NEXT kit's T3_ADD (drafted: $S/p4a/cup/t3_next.tsv;
  set the source column to the real kit name). No build round on them.
- (d) 0040fe60 / 00452335: build only if the pick-any home route + copy census fit one round (as CPT1); else T3 the same way.
- (f) 0x0054E4F0 rides in the first E1 kit.
- Then E1 thin rows (500), largest unit first; volume is the priority. Items 2-3 of "Next items" above are superseded by this.

## Open questions
- None pending with main.
