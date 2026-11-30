# NF533 landing (2026-11-30): nine CPlayer mode handlers (C1), nine CThingFilter operators and four single-member ports (C2)

The hand-back is in `pending/2026-11-30_nf533_handback/`, and rulings NF533-1..4 are in BRIEF_NF_BATCH.md. `../2026-11-30_landing_nf533_c2/`
is the same landing.
- **Result:** 22 rows. agree_pdb 32,156 -> 32,178. Landed with `land_all.sh`. Every name is in Ego_r and FableWin.

## The rows
- **C1 (9 rows):** CPlayer's mode handlers 0x00633D80, 0x00633F10, 0x00633FF0, 0x006355D0, 0x00635840, 0x00635A50, 0x00635BF0,
  0x00636480 and 0x006366B0, from `QAEXJ` to the PDB's `AAEXW4EPlayerMode@@`.
  - Each uses the landed 0x00635B30 form: the carrier class includes `engine/EPlayerMode.h` and the self moves under `private:`.
  - `engine/CPlayer.h` already declares all nine `private:` with `EPlayerMode` (NF533-1).
  - No NAME_FIXES line names them; land1123nf286 names only the held 0x00633BF0 / 0x00633CB0.
- **C2 (13 rows):**
  - **Nine CThingFilter `operator()` rows** move onto their engine headers, `(CThing*)` -> `(const CThing&)`, const where the PDB has it:
    0x006A6F50, 0x006A7410, 0x006A7640, 0x006A7780, 0x006A7AB0, 0x006A8300, 0x006A84F0, 0x006A8560 and 0x007FD830.
  - **0x0090C870** CThingFilter_IsValidGossipee ctor, `(CThingAICreature*)` -> `(const CThingAICreature&)`. It emits no vftable.
  - **0x00A422C0** CPlane::GetIntersectionWithLine, under the existing `FABLE_RETAIL_CPLANE_LINE`.
  - **0x00A66B60** CMouse::GetEventFromStore, on CMouse's existing retail branch. The view grows to the asserted 0x3414 bytes
    (NF531-2), and nothing uses `sizeof`.
  - **0x009F2310** `~CMemoryAllocator` becomes protected (`IAE`), as the header declares (NF533-4). The table already binds `IAE` (from
    0x009F2B20). The only other public declaration, in 0x00A02610's local model, is never called.
- **Held:**
  - 0x00633BF0 / 0x00633CB0: inline GetCurrentMode duplicates the landed strong 0x00633BE0.
  - 0x0050EF30: four NEQ pick-any emitters.
  - 0x00A5C5C0: 0x00A5C570 emits the self.
  - The two pairs and 0x00A5C5C0 are NF535's item 2.

## Checks
- **land_all.sh:** pre OK on both runs; land 9 + 13, 0 held; multi-target 21 -> 21; no TABLE or HAND lines.
- **Tracker:** against NF532's run-2 post rec dump. Exactly the 22 expected moves (split_fixable -> agree_pdb), giving agree_pdb 32,178.
- **pk:** 0 NEQ in all 22 objects. No gained copy has a table address (the new NF532-4 rule).
- **Re-witness (slot reader):** 0 missing pairs; control C1 9 of 9, C2 5 of 5.
- **T3:** none.
- **Tests:** HEAD tests are self-contained models; DEBT line.
