# MC2_UI_1: NUISystem::CSpellContainerList::AddChildAndSetOffsets 0x005453D0 gets its missing body

Gated KIT_MC2_UI_1_GATES_PASS on origin/FullDecomp 745e45466d (logs/land_check.log).

- 0x005453D0, 456 B, RELOCATION_MATCH, test PASS. Its only reference is CSpellContainerList vtable 0x012475C4 slot 147, between
  HideSpellSelectionChild (146) and InitialiseOffsets (148). The shared header already declares the slots in that order. Ego_r.pdb and
  FableWin.pdb both name it ?AddChildAndSetOffsets@CSpellContainerList@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z.
- Model: engine/NUISystem_CSpellContainerList.h (VIRTUALS + OFFSETS opt-ins) over STLport's map with operator[]'s body visible
  (FABLE_RETAIL_STLP_MAP). This is the same as the landed AddTextLine 0x00546320, whose note says VC7.1 then stores each 0 key after its
  argument push, as retail does. The visible body emits three map pick-any copies (operator[] 0x0042D5B1, insert 0x0042D4D3,
  pair ctor 0x0042AA96). They are NEQ against retail but object-identical to AddTextLine's copies, so they go in PK_DEBT.tsv with
  emitter 00546320 (EXTRA_RULES 2026-11-24).
- Lever: the stepped alpha is clamped (`if (alpha >= 1.0f) alpha = 1.0f;`) and then tested `!(alpha >= 1.0f)`. Retail's two
  `fcom 1.0 / test ah,1 / je` tests are that clamp and that test, merged. Folded spellings gave 443-445 B.
- Tracker: 005453d0 - -> agree_pdb (EXPECTED_MOVES).

## Landing
- Queue subject: `land: MC2_UI_1, the spell container list gets its AddChildAndSetOffsets body, 1 row (missing-code kit MC2_UI_1)`
- Body: `Adds NUISystem::CSpellContainerList::AddChildAndSetOffsets 0x005453D0 (vtable 0x012475C4 slot 147; named in both PDBs), RELOCATION_MATCH with a passing test, on the shared CSpellContainerList header. The three STLport map pick-any copies it emits are booked as PK_DEBT, being object-identical to the landed AddTextLine 0x00546320's. Move: 005453d0 -> agree_pdb.`
