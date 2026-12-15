# Plan 3 kit S2_SPLIT26E: CTCEnemy::OnInitialActivate takes its PDB self on the shared header and calls CTCBase::OnInitialActivate by name

Staged and gated; nothing landed. This extends S2_SPLIT26S (coordinator, N2 round 9): 0x0076C830 is the last stand-in binder of CTCBase::OnInitialActivate 0x00686870. It is assigned to this family although it sits below 0x00840000.
- 1 landed row changes (source and test): 0x0076C830. No shared header change. No catalog or manifest edit; the file name is already right.
- Tables:
  - self_symbols: 1 replaced (SELF_SYMBOLS / RENAMED);
  - reloc_bindings: 1 delete, the free stand-in `?CTCEnemy_base_OnInitialActivate@@YIXPAVCTCEnemy@@@Z` at 0x00686870. Its PDB name is bound already, witness 0x005D9C90.
- 2 tracker moves:
  - 0x0076C830 agree_unverified -> agree_pdb;
  - 0x00686870 split_fixable -> agree_pdb. Its other two stand-in binders, 0x004DC83E and 0x007B2A90, go in S2_SPLIT26S, so this kit lands after S2_SPLIT26S.
- Not in TWO_HOMES_TRIAGE.tsv. No excl10 / N1 address.
- Gated on origin/FullDecomp cae3eac7ce (S2_SPLIT26S landed); the run ends with `KIT_S2_SPLIT26E_GATES_PASS`.

| row | was | now | evidence |
|---|---|---|---|
| 0x0076C830 self | `?CTCEnemy_OnInitialActivate@@YIXPAVCTCEnemy@@@Z` (free __fastcall stand-in) | `?OnInitialActivate@CTCEnemy@@UAEXXZ`, declared by the shared engine/CTCEnemy.h | Ego_r release tc_enemy.obj (24 B) and FableWin; ??_7CTCEnemy@@6B@ 0x0126A47C slot 6 = 0x0076C830 (rtti-vtables-full.tsv) |
| tail call 0x00686870 | `?CTCEnemy_base_OnInitialActivate@@YIXPAVCTCEnemy@@@Z` | `?OnInitialActivate@CTCBase@@UAEXXZ` | the PDB self of 0x00686870 (bound, witness 0x005D9C90); CTCBase slot 6 |

Call shape: the __fastcall `this` in ecx is the thiscall `this`. There are no stack arguments, and the base is a tail `jmp`. The bytes are unchanged (LEAFEQ: 24 bytes, 3 relocations, map 2 lines). The singleton / CPlayerGui local models stay as landed (HDR_AS_HEAD). The test is now a mangled-name model of the virtual member, called non-virtually.

## Gates
regrade 1 / 1 RELOCATION_MATCH with test PASS (strict leaf); header policy 0 gained; 3c 0 widened; residual census 0; pk_all 0 NEQ gained;
LEAFEQ 1 / 1; owner link (7b, with 0x00686870 and 0x004378C0) 0 LNK2005 both sides; tracker == EXPECTED_MOVES (`logs/land_check.log`).

## Landing
After S2_SPLIT26S.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SPLIT26E \
      "land: CTCEnemy::OnInitialActivate takes its PDB self on the shared header and tail-calls CTCBase::OnInitialActivate by name (PLAN3 kit S2_SPLIT26E)" \
      "PLAN3 N2 S2_SPLIT26E: 1 self and 1 base respell (LEAFEQ 1 / 1), 2 tracker moves to agree_pdb, 1 table delete."
