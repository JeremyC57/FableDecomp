# PLAN5 agent A: state, round 20 (2026-12-17; handback)

S=/tmp/claude-0/s/998039617953/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round19.md .. _round2.
Worktree wt_p4a20 was removed at handback. To resume: fetch; `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a21 origin/FullDecomp`;
`sed s/wt_p4a20/wt_p4a21/g` gate20.sh -> gate21.sh, vft2/env20.sh -> env21.sh, the W= lines of r11b2/proof.py and r11b5/proof.py, and the
env line of e3t/cmpall.sh, e3f/cmpall.sh, e3g/cmpall.sh (they source vft2/env20.sh). The gate leaves the kit applied: `git checkout -- .` after.

## Round 20 kits (all handed to main)
- P4A_CIE1 (gated 5bf322957d, g4 PASS, committed + queued by main): 7 moves. CIEngine Initialise/ClipSphere/ClipBox, 0099a350 (C's record riding),
  00739a50, 008e4540, 008b85d0 (full PDB spelling AAV + W4EUnsheatheWeaponType; binder 006ebdd0 owner port). CInitBaseClass.h opt-in
  FABLE_RETAIL_CINITBASECLASS_INITIALISE.
- P4A_E3_2 (gated a78406c6c9, g1 PASS, committed + queued): 7 moves, constant-return predicates on local models (no headers).
- P4A_E3_3 (gated a78406c6c9, g4 PASS, handed over): 8 moves (0074db90 008b76a0 0074dd70 0066a6d0 008c3910 009ff580 009ff440 008b7640);
  four header opt-ins (RiseUp, UndeadIdleUnderground, GenericResponseToDrain [STATIC_ASSERT_AT(9) pin], WillForcePushInto).

## Lessons (gate)
- Rows with no `// Leaf:` line fail strict leaf: add one. Rows keeping HEAD's local models where headers exist: HDR_AS_HEAD.txt.
- Self-contained host tests (own copy of the model) are census text hits: RESIDUAL_OK.
- A header opt-in block placed above a plain FABLE_STATIC_ASSERT shifts its __LINE__ typedef: pin it with FABLE_STATIC_ASSERT_AT(old line).
- Removing a ForwardTarget alias line can move the target's B3 binder-alias record: check assign for the target address.
- Row sources that include CCombatActionBase-derived headers compile with the define/include prefix of 0x00739D80 (BlockBroken Clone).

## Lane tools
- e3t/build20.py (kit builder with EVID / TO / custom table lines / HDRS / LEAFEQ maps), e3g/build.py (the latest variant; edit its HDRS,
  EVID, tch, MAP), e3f/build.py (plain). cmpall.sh in each of e3t / e3f / e3g (LIST "addr old new"; sources in <dir>/new).

## Next items
1. E3 remainder (scr0.tsv; open list e3t/open2.txt minus the 21 landed this round):
   - Def Transfer / Copy family: 00453178 CExplosiveTrailDef::Transfer (HDI), 004de0bd CStealthDef::Transfer, 00463bdb / 00456244 Copy.
     004de772 / 004e39a2 are 3-byte thin fragments (Option S).
   - state-block Set 00a5ee40 / 00a632f0 (opaque State), 009ff8b0 NotifyBankSize (opaque StateBlock +0x1E0).
   - engine primitive Update / bounding rows (00bd2d50 00bd2b70 00b9e570 00bb6980 00b98d70 00baa430 00bbbe10 00ba80e0 00ba8010 00b8fd90).
   - mesh / anim chunk rows (00aa49d0 00aaeab0 00aaa0c0 00ac29c0 00abd150 00aa5b30 00aa6a60 00aa59c0), CGameScriptInterface rows,
     memory allocator rows, 0085baf0 HeroJump::FinishAction, 0090313b, 00731aa0, 00433fd0.
   - LEFT with reasons (see P4A_E3_3 README): 008ec210, 00900216, 00a39dc0, 00a17590, 008b6520, 0085b8a0 (CCreatureActionBase round).
2. 006ebdd0 self respell (B6b, CCombatManager unit): AAV + W4EUnsheatheWeaponType with binders 00890ba0 / 0092b3e0, in that unit's kit.
3. Then F1, C7, B2 / B6a by unit size. 0x0040EFB0 / 0x00464D23 / 0x005CC6C0 stay T3. D4 waits for assign/a/PILOT_D4.tsv.

## Open questions
- None pending.
