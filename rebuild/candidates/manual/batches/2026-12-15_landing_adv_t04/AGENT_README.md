# Advisor kit t04: 0x00A66C20 CMouse::UpdateMaintainedEvents binds Middle / Right mouse-held setters by their right names (respell)

Staged and gated; nothing landed. In-place respell of one landed row (OWNERS.tsv); no new row, no table change. Kit form of the pass 33
row kits (g62's `land_check.sh`, plus step 7c: rename equality). Callee-identity audit line: `../t03/CALLEE_IDENTITY_AUDIT.tsv`.

## Finding (RULINGS A3.3, swapped pair 1)
The census found 0x00A66C20 binding `?SetAsMiddleMouseButtonHeld@CInputEvent@@...` at 0x00A03E70 and `?SetAsRightMouseButtonHeld@...` at
0x00A03DC0, the reverse of the table (witness 0x00A66FD0) and of the two landed setter rows. Retail decides it, two sources:
- **Bodies:** the CInputEvent::SetAs* bodies store their event type at +0x28 in address order Left 4/5/6 (0x00A03C80, 0x00A03D10,
  0x00A03D60), Middle 7/8/9 (0x00A03D90, **0x00A03DC0 = 8**, 0x00A03E10), Right 10/11/12 (0x00A03E40, **0x00A03E70 = 0xB**, 0x00A03EC0).
- **PDB order:** Ego_r.pdb lists the same members Left, Middle, Right (Held: 0x00B6E7E0, 0x00B6E8A0, 0x00B6E960).

So 0x00A03DC0 is SetAsMiddleMouseButtonHeld and 0x00A03E70 SetAsRightMouseButtonHeld, as the landed selves, the table, the sibling row
0x00A66FD0 and `engine/CInputEvent.h` already say. 0x00A66C20's local model had the enum names (8 / 11) and the two declarations crossed;
the call bytes are relocation-masked, so the row matched while calling the wrong function by name.

## Change
The row's enum names (`INPUT_EVENT_MMB_HELD = 8`, `INPUT_EVENT_RMB_HELD = 11`), the two declarations' address comments and the two case
arms' calls (case 8 calls SetAsMiddleMouseButtonHeld, case 11 SetAsRightMouseButtonHeld; the arms stay in source order), plus an identity
comment. Bytes unchanged; the object's two call relocations swap names (`RENAME.tsv`, one simultaneous swap map).

## Gates (`land_check.sh`, last line `T04_GATES_PASS`)
Regrade of the owner with its test under strict leaf; the owner is listed in `HDR_AS_HEAD.txt`, so it regrades with plain headers as at HEAD (its local models of CInputEvent / CMouse / C2DVector / CMaintainedEvent are the landed row's, and a port onto `engine/*.h` is a separate job; the strict-headers run reports HEADER_POLICY for HEAD and the kit alike), byte purity, pk_all (owner: none gained over HEAD), vtgate2, owner link (7b),
**7c rename equality: the recompiled owner equals its HEAD object under RENAME.tsv (symbol table, section bytes, relocations)**, tracker
moves == `EXPECTED_MOVES.tsv` (none: the crossed pairs were never in the table) and no address gains a spelling, booking. Measured before
staging: `objeq_rename.py` HEAD v new object PASS with the map, FAIL without it (the two relocations at +0x167 / +0x1DD differ).
Results: `logs/land_check.log`.

## Landing
Independent of t01 / t02 (no table line). Land with the follow-on lander:

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv TITLE="callee identity respell" \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh t04 \
      "land: 0x00A66C20 CMouse::UpdateMaintainedEvents calls SetAsMiddle/RightMouseButtonHeld by their retail names (advisor kit t04)" \
      "Callee-identity audit: the two held-button setters were crossed in the row's model; bytes unchanged, relocations equal under the swap."
