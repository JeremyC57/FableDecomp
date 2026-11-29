# nf506 F2 (2026-11-29): 0x00B7EEC0 as an Option S thin row on its FORCEINLINE definer, with the s_unit_check rule (R506-1)

CEngineWaterRenderer::SetupForegroundShaderConstantsAndFog goes Q -> A (private). Respelled in place, its PDB name was also defined
by the FABLE_FORCEINLINE out-of-line copy in 0x00B761D0 (RenderForeground): a definer-link duplicate (R505-4). Now 0x00B7EEC0 is a thin
row of 0x00B761D0's file. Hand-back: `pending/2026-11-29_nf506_handback/batches/F2`. 0x00B7F3B0, the other F2 row, stays held
(R506-1b: its owner's `vector<CPreTransposedBoneMatrix>::resize` copy is NEQ and leaf-referenced).

## s_unit_check (coordinator/s_unit_check.py)
A member the owner defines inline / FABLE_FORCEINLINE is a pick-any COMDAT the compiler places, not a text-order body. So it is
implicit, and only its DEF in the unit object verifies it (`--objdir`). Without `--objdir`, such a unit prints UNCHK, never OK; the
summary counts it as unchecked, and the exit status is unchanged.

The coordinator's checks:
- **Today's tree before F2:** stock and patched both report 239 units, 0 failed.
- **With F2:**
  - patched with `--objdir` (owner and thin compiled at the landed tree): OK, DEF verified; 240 units, 0 failed;
  - patched without `--objdir`: UNCHK;
  - the stock tool: FAIL on text order.
- **Plant:** the thin row's Leaf changed to a member the owner's object does not emit (`...@@AAEXH@Z`): FAIL ("leaf not defined in
  the unit object"). The row was then restored.

## Gates
- vland: owner and thin both RELOCATION_MATCH.
- pk_all on the thin object: 0 NEQ (4 EQ, 60 NOADDR, 2 NOREAD). The row is not strict debt: no SHARED_HEADER_AVAILABLE warning.
- NF506's: definer link 0 duplicates over HEAD, the plant as stated; objgate per R503-1.
- Tracker (against the same tree before F2): exactly 0x00B7EEC0 agree_unverified -> agree_pdb.
