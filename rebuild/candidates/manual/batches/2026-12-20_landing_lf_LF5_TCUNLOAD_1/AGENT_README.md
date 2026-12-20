# LF5_TCUNLOAD_1: CTCPerceiveThing::OnLevelUnload and CTCKraken::OnDie define their PDB names instead of a made-up Dest_val

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_TCUNLOAD_1.tsv`, `logs/edits.patch`). Built at ec92f02b9f. Gated at ec92f02b9f: `KIT_LF5_TCUNLOAD_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00744F80 `?OnLevelUnload@CTCPerceiveThing@@UAEXXZ` (was `?dv_h2_00686900@@YIXPAX@Z`), 0x007FB230 `?OnDie@CTCKraken@@UAEXXZ` (was `?dv_h1_007fb1c0@@YIXPAX@Z`).

**Headers.** None changed (engine/CTCPerceiveThing.h AWARENESS + RADII and engine/CTCKraken.h already declare the overrides and their callees).

**Rows.** 0x00744F80 `ResetPerceptionVariables(); CTCBase::OnLevelUnload();` (0x00744DB0, tail jump 0x00686900) on the shared header with the landed 0x00744ED0 defines; 0x007FB230 `KillTentacles(); EndHeadEffects();` (0x007FB1C0, tail jump 0x007FB150) on engine/CTCKraken.h with the landed 0x007FB120 defines. Both RELOCATION_MATCH; the callees are landed under these PDB spellings.
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).

**Link items cleared (2).** group-1 collision: the made-up `?Dest_val@@YIXPAX@Z` has three definers (0x005FE830, 0x00744F80, 0x007FB230); two of them leave it for their PDB spellings (0x005FE830, OPEN in the symbol map, keeps it alone, so the collision clears).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (6).** 00686900 split_fixable -> agree_pdb; 00744f80 standin -> agree_pdb; 007fb150 split_fixable -> agree_pdb; 007fb1c0 split_fixable -> agree_pdb; 007fb230 standin -> agree_pdb; 005fe830 standin -> agree_unverified.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCPerceiveThing::OnLevelUnload and CTCKraken::OnDie define their PDB names instead of a made-up Dest_val, 2 rows, 6 tracker moves (LF3 kit LF5_TCUNLOAD_1)`
- Body: `CTCPerceiveThing::OnLevelUnload and CTCKraken::OnDie take their PDB names on their shared headers and leave a made-up Dest_val spelling three rows defined. Built at ec92f02b9f: 6 tracker moves expected (EXPECTED_MOVES.tsv).`
