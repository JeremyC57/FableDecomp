# Landing nf497 (2026-11-29): 8 rows in 6 units (b1 Option S, b2 thunks, b3 access)

Hand-back: `pending/2026-11-29_nf497_handback/` (NOTES, STATUS, RULINGS, FOLLOWUPS, SAL_ROUND.md, OWNERS35.tsv).

- **b3** (`_nf497_b3`): 4 access-only rows UAE -> EAE (0x00E15830, 0x00ECD390, 0x00EF49A0, 0x00EF5CB0; R496-4). The coordinator compiled the
  seven Alloc / scalar-deleting-destructor rows that emit these classes' vftables; all bind the EAE spelling already.
- **b2** (`_nf497_b2`): the GInkeyBuffer-style thunks 0x01228930 / 0x0122A9F0, as one unit. The datums become GGame /
  GScratchBuffer, and the callee becomes `??1CInitBaseClass@@UAE@XZ`.
  - Table: the Invoke_0099a410 stand-in lines are deleted, and GScratchBuffer is added.
  - No `Invoke_0099a410` is left outside comments. 0x013CB498 reads split_fixable.
- **b1** (`_nf497_b1`): the Option S unit owned by 0x00557EB0. 0x00557960 becomes
  `?IsRedefinableKey@CKeyRedefiner@NUISystem@@ABE_NW4EInputKey@@@Z`: both PDB sets, the same object and size (175), and the neighbour
  order agrees (R497-1).
  - 0x00557960's descriptive line is removed, and its Module is now NUISystem::CKeyRedefiner.
  - nf415 was pulled for the run and restored without 0x00557960 (R497-3). The datum 0x013B864F is left; 0x00557EB0's
    g_KeyRedefinerFlag binding was added as a hand line, so the datum reads split_fixable (it is also bound as GDisableCapsLock, a lead).
- **Result:** 8 landed, 0 held; every table run had 0 misses.
- **Tracker** (after HP3): agree_pdb 31,473 -> 31,478, 0 new splits. s_unit_check: 209 units, 0 failed.
- **Held:** b4 (the R496-3 pilot: 0x00D80CC0, 0x00D83470, 0x00E5D1F0) until the owner ctors are retyped (R497-2). sal_round is research
  only (SAL_ROUND.md).
- **R497-4:** the planted control for the scoped census was not run. The vftable-binding risk it guards was covered by compiling the seven emitter rows (all bind EAE).
