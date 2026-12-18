# HP_DEV2P2_1: 3 self rows move onto their shared class headers with their PDB spellings and 2 binder rows call the PDB member declaration instead of a stand-in, 5 rows, 4 tracker moves

Built by the combined pipeline (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/pipeline.py, lane P2; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/HP_DEV2P2_1.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at 48e4c0771e. Gated at f164ee5f52 (re-gated at the current FullDecomp tip; no staged file changed since the build): `KIT_HP_DEV2P2_1_GATES_PASS`, 148 s (`logs/gate_HP_DEV2P2_1.log`).

**Autoport rows (3).** 0x0048A1A0 `?InitPlayerHeroLogBook@CPlayer@@AAEXXZ`, 0x005DAA00 `?IsMeleeWeapon@CTCWeapon@@QBE_NXZ`, 0x0088BBB0 `?InitCreaturePosition@CAIBrain@@QAEXXZ`.

**Binder declaration ports (2 records).** 0x00437CE0 `?GetMiniMap@CPlayerGui@@QAEAAVCMiniMapDisplay@@XZ` (binder rows 0x00891FA0), 0x00A55A30 `?ToC2DBoxI@C2DBoxF@@QBE?AVC2DBoxI@@XZ` (binder rows 0x00730F90). Edit (hport/brebind.py): each binder row calls the class member through its PDB declaration (shared header, a guarded add-only opt-in where the header lacked it, or the row's own class where no shared header exists) instead of a stand-in; whole object equal under the rename (objeq_rename), log `logs/brebind.jsonl`.

**Header opt-ins (3): the proof of each added declaration** (full records: `logs/autoport/<address>.json`).
- 0x0048A1A0 `?InitPlayerHeroLogBook@CPlayer@@AAEXXZ` in rebuild/include/engine/CPlayer.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 556 / 556 (unchanged); non-virtual declaration: no vftable slot, no layout change.
- 0x005DAA00 `?IsMeleeWeapon@CTCWeapon@@QBE_NXZ` in rebuild/include/engine/CTCWeapon.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 40 / 40 (unchanged); non-virtual declaration: no vftable slot, no layout change.
- 0x0088BBB0 `?InitCreaturePosition@CAIBrain@@QAEXXZ` in rebuild/include/engine/CAIBrain.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 168 / 168 (unchanged); non-virtual declaration: no vftable slot, no layout change.

**Other owners (2).** 00730f90 00891fa0 (includers or binders respell_batch carried).

**Headers.** Guarded add-only opt-in declarations added to rebuild/include/engine/C2DBoxF.h, rebuild/include/engine/CAIBrain.h, rebuild/include/engine/CPlayer.h, rebuild/include/engine/CPlayerGui.h, rebuild/include/engine/CTCWeapon.h.

**Addresses taken.** 0048a1a0 005daa00 00730f90 0088bbb0 00891fa0.

**Reservation check.** `reserved.py --kit` (producer P2): no address of the kit belongs to another producer (plan6/queue, else plan5/assign) or plan5/assign/parked, is a plan5 RESERVED.tsv line of another lane, a SHARED_ROWS.tsv row without this lane, or a row of an unlanded pending or gated kit.

**Moves (4).** 00437ce0 split_fixable -> agree_pdb; 0048a1a0 split_fixable -> agree_pdb; 005daa00 split_fixable -> agree_pdb; 00a55a30 split_fixable -> agree_pdb.

**0x0088BBB0 gates but does not move.** Its self row takes the PDB spelling (leaf RELOCATION_MATCH, OBJEQ_RENAME PASS), but its tracker record stays split_fixable (tier T3 -> T1 at f164ee5f52): the landed binder row 0x006D5AC0 still calls it through the stand-in `?Run_0088bbb0@Sub@@QAEXXZ`. It is not one of the 4 moves and is not in EXPECTED_MOVES.tsv; the record moves when that binder is ported.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 3 self rows move onto their shared class headers with their PDB spellings and 2 binder rows call the PDB member declaration instead of a stand-in, 5 rows, 4 tracker moves (pipeline kit HP_DEV2P2_1)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). Autoport self rows: 0x0048A1A0 CPlayer::InitPlayerHeroLogBook, 0x005DAA00 CTCWeapon::IsMeleeWeapon, 0x0088BBB0 CAIBrain::InitCreaturePosition. Opt-in declarations (each add-only, guarded, sizeof unchanged; a virtual one proven an override of a base slot): 0x0048A1A0, 0x005DAA00, 0x0088BBB0. Guarded add-only opt-in declarations added to rebuild/include/engine/C2DBoxF.h, rebuild/include/engine/CAIBrain.h, rebuild/include/engine/CPlayer.h, rebuild/include/engine/CPlayerGui.h, rebuild/include/engine/CTCWeapon.h. Built at 48e4c0771e: 4 moves expected (split_fixable -> agree_pdb).`
