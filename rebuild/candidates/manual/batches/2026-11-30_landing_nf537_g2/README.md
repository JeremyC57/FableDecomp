# NF537 landing (2026-11-30): 0x0050EF30's unit, the InputEvent / GameTime respells, and NF537's P6 singles (G2, R3, S4)

The hand-back is in `pending/2026-11-30_nf537_handback/`, and rulings NF537-1..3 are in BRIEF_NF_BATCH.md. The batches are
`_g2/` (this one), `../2026-11-30_landing_nf537_r3/` and `../2026-11-30_landing_nf537_s4/`.
- **Result:** 22 rows. agree_pdb 32,226 -> 32,241. Landed with `land_all.sh`.

## The runs
- **G2 (5 rows, one unit, NF537-3):** 0x0050EF30 `??RCThingFilter_OverlappingArea@@QBE_NABVCThing@@@Z` in NF535-1's row-carried pick-any
  form, with its four NEQ emitters 0x005115E0, 0x00511A10, 0x00516200 and 0x00516830.
  - The four emitters take the if-wrapped inline body their six landed siblings use. Their pick-any copy goes from 238 B NEQ to 242 B EQ.
  - All ten emitters now read EQ at 0x0050EF30. A strong owner would add exactly the self as a duplicate (NF537's control 2).
  - Closes HOLDS line 143 (NF533 C2h).
- **R3 (11 rows):**
  - 0x0071A810 moves onto `engine/CThingMapManager.h` (F535-5).
  - The GameTime respells 0x006BB1E0 / 0x006BB790 (IsDaySounds, IsNightSounds).
  - The CInputEvent setters 0x00A03BF0 / 0x00A03C20 (a swapped pair, one unit), 0x00A04000 and 0x00A040D0.
  - 0x004FA7F0 ConvertFromOld.
  - The 0x007F6170 unit: IsThingValidTarget, with binders 0x007F61B0 and 0x0093C4E0. TABLE_CHANGES deletes
    `?IsThingAttackable@CTCTargetingAI@@QBE_NPBVCThing@@@Z -> 007f6170`; no landed source names the old spelling outside the unit.
- **S4 (6 rows):** 0x005DA4D0, 0x006A8450, 0x009EA080, 0x00A03C50, 0x00A6A540 and 0x00AB96B0.
  - 0x00A6A540 also respells its AddResource callee to the PDB reference form, already bound at 0x009FBFE0.

## Before landing
- **Census re-run:** both agents gated while the disk was at 0 MB. The coordinator re-ran the censuses by source text, not by compile:
  - `IsThingAttackable` is named only by the unit's three rows.
  - `CThingFilter_OverlappingArea` is named by 15 sources: G2's five rows, the six siblings NF537 pk'd (each pk file complete, EQ), and
    0x0050A650, 0x00642AA0 (the header), 0x006437D0 and 0x006A7C60, which only declare `operator()` or mention it in a comment. The header
    only declares it. (A first grep for `\bOverlappingArea\b` missed the class token; corrected after the landing.)
  - After the landing, every new self in NF537 and NF538 was checked the same way (33 rows, class and member text outside the runs):
    no outside source defines one. The hits are declarations, calls, the camera `CTrack` (another class) or destructors.
- **T3:** T3_PORT_QUEUE lines 349, 376 and 1199 name 0x0093C4E0 in column 2 or 3 (nf295 / nf311: the flat StealthSeekEnemy header
  port). The unit only respells a callee, so they were pulled for the landing and restored byte-for-byte (R505-1).

## Checks
- **land_all.sh:** pre OK on all three runs; land 5 + 11 + 6, 0 held; multi-target 21 -> 21.
- **Tracker:** against NF536's post rec dump. Exactly the 15 expected moves (split_fixable -> agree_pdb), giving agree_pdb 32,241.
- **pk:** 0 leaf-referenced NEQ. Debt: two reach-only NEQ copies of `?IsIncludedInThingScans@CThing@@QBE_NXZ` (0x0048BC40) in 0x00516200 /
  0x00516830, NEQ in HEAD's objects too.
- **Re-witness (slot reader):** 0 missing pairs; controls 0 of 0, 6 of 6 and 2 of 2.
- **Derived slot adds:** S4's two CManagedTextureData pairs are other-spelling pairs and stay unapplied (RHP25-5).
- **self_symbols.tsv:** changes only where a self changed; 0x0050EF30 gains its line.
