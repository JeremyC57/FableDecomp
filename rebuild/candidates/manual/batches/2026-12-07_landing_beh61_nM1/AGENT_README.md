# BEH61 run nM1 (batch form, R56-2): new tier-1 0x0090236E CAIStateGroup_MeleeCombatNearby2::Alloc (lands AFTER rM1)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x0090236E | ?Alloc@CAIStateGroup_MeleeCombatNearby2@@SIPAVCAIStateGroupBase@@XZ | 0x20 | R1 implicit: ??0CAIStateGroup_MeleeCombatNearbyBase 0x008FF94E (out of line) + vptr | 0x0128B99C |
- Form: the landed sibling Allocs 0x00902DB9 / 0x00902392 (base on its R1_DECLS branch), with rM1's header opt-in (same file, HEADERS/).
- Slot 15 binds the landed self ?OnReadyToAttack@CAIStateGroup_MeleeCombatNearbyBase@@UAEXXZ, as both siblings do. Ego_r + FableWin spell it MAEXXZ (protected):
  NAME_FIXES line (a unit: 0x0093D720 + the base header's R1_DECLS access + the two sibling Allocs; not in this run). Its derived slot line is skipped.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN. relocsym2 OK; objcheck9 bad 0 of 1 (with rM1's self).
- vtgate2: our ??_7CAIStateGroup_MeleeCombatNearby2@@6B@ is OK on all 16 slots once rM1 is applied (at HEAD only slot 8, rM1's spelling, is BAD).
  The tool still prints GATE2 BAD for one reason only: ??_7CAIStateGroup_MeleeCombatNearbyBase@@6B@ "retail vftable ambiguous 0128b954,01449880". HEAD's
  sibling objects 0x00902392 / 0x00902DB9 print the same line (logs/vtgate2_sibling_parity.txt). Our base table equals 0x0128B954 slot for slot (0..15).
  At 0x01449880 none of the 16 dwords equals a 0x0128B954 slot target (vtq.py side by side), so it is not this class table.
- pk_all: EQ 3, NEQ 0.
- Tracker + witness on HEAD + rM1 + nM1 (work/sim_M1): moves = rM1's 1 only; 2 / 2 graded; 0 missing pairs.
- Derived lines: 6 proposed after slotscreen (all FableWin spellings, 5 also Ego_r). Skipped: 2 ??_E lines and the UAE OnReadyToAttack line (not a PDB spelling).
- Link (evidence/LINK_R52.txt): LNK2005 ??0CAIStateGroup_MeleeCombatNearbyBase@@QAE@XZ against the landed out-of-line 0x008FF94E object. HEAD's sibling Alloc
  0x00902392 gives the same LNK2005 against it. Option S: the Alloc and the base ctor are both in FableWin ai_brain_tables.obj (evidence/OPTION_S_fablewin.tsv).
  Linked with the two sibling Allocs: 0 LNK2005.
- R1: R1_CTOR_FLAGS.tsv (landing beh2) marks the default ctor compiler-generated in both Ego_r and FableWin.
