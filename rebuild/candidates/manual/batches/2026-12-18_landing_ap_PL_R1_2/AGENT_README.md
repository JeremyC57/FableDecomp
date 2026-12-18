# PL_R1_2: 1 self rows take their PDB spellings by a plain token respell, 1 rows, 1 tracker moves

Built by the combined pipeline (codex_review/pipeline/pipeline.py; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/PL_R1_2.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at d120534d97. Gated at d120534d97: `KIT_PL_R1_2_GATES_PASS`, 39 s (`logs/gate_PL_R1_2.log`).

**Plain token respells (1).** 0x007A7D10 `?CancelMove@CTCBattleCharge@@QAEXXZ`. Edit: the differing name tokens renamed as whole identifiers in the row's own source and test only (`logs/redit.tsv`, plan5 apply_tokens.py); proof: objeq_rename of the whole object.

**Best-guess lines deleted (1).** 0x007A7D10 `?CancelMove@CTCBattleCharge@@QAEXXZ` (was `?CancelCharge@CTCBattleCharge@@QAEXXZ`): the PDB name replaces a descriptive_names.tsv line (DESCRIPTIVE.tsv `delete`).

**Headers.** No shared header changes.

**Addresses taken.** 007a7d10.

**Reservation check.** `reserved.py --kit`: no address of the kit is in plan5 RESERVED.tsv, assign/codex, assign/b, assign/c or a lane PAUSE_STATE.

**Moves (1).** 007a7d10 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 1 self rows take their PDB spellings by a plain token respell, 1 rows, 1 tracker moves (pipeline kit PL_R1_2)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). Plain token respells (the row's own source only, objeq_rename): 0x007A7D10 CTCBattleCharge::CancelMove. No shared header changes. Built at d120534d97: 1 moves expected (split_fixable -> agree_pdb).`
