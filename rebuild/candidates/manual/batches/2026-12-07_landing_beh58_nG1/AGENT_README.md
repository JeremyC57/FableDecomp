# BEH58 run nG1 (batch form, R56-2): 2 new tier-1 CAIStateGroup Allocs (lands AFTER rG1); ready pending RULINGS_NEEDED 1 (Option S) and 2 (T3 set-aside)
| address | self (Ego_r + FableWin, bound) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x008FEE09 | ?Alloc@CAIStateGroup_MinionGossip@@SIPAVCAIStateGroupBase@@XZ | 0x24 | R1 implicit: ??0CAIStateGroupBase 0x008FD255 + vptr | 0x01288E34 |
| 0x008FEE49 | ?Alloc@CAIStateGroup_BanditGossip@@SIPAVCAIStateGroupBase@@XZ | 0x28 | R1 implicit (class and base MinionGossip): 0x008FD255 + vptr | 0x01288E94 |
- Form: the landing beh39 pP form (BEH7 drafts, agentBEH7/scratch/nf/src): the shared header with the R1 implicit-ctor opt-in (both PDBs mark both ctors
  compiler-generated, R1_CTOR_FLAGS.tsv), `return new <Class>;`, /Os. 0x008FEE49 also defines the MinionGossip R1 macro (its base), else the base ctor stays
  out of line (RELOC_NAME warning on the first grade).
- Blocker cleared: vftable slot 5 0x0090CB80 was bound to the made-up UAE spelling; run rG1 respells it to the PDB MBE form the header emits.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS 2 / 2, no WARN (logs/vland_strict.log). Relocation symbols (relocsym2): operator new, the base
  ctor and the own vftable, all bound (logs/relocs.txt). objcheck9: bad 0 of 2 (with rG1's self).
- vtgate2 with rG1 applied (tools/vtsim.sh): GATE2 OK, every slot of both tables (slot 0 ??_G bytes EQ). At HEAD only slot 5 is BAD (the rG1 spelling).
- pk_all (--row-length): NEQ 0. The gained pick-any copies: ??0CAIStateGroup_MinionGossip / ??0..BanditGossip / ??1CAIStateGroupBase EQ at their
  addresses; symeq (logs/symeq.txt): the ??0 copies hash-equal the landed ctor rows' objects; the ??_G member copies and ??1CAIStateGroup_MinionGossip
  have no address (the landed ??_G rows are free stand-in spellings), no landed object carries them, and vtgate2 checks the ??_G bytes against retail.
- hdrcheck2: both CHANGED headers default=same and =same for every existing macro; includer proof 13 / 13 SAME.
- Link (logs/LINK_R52.txt): with the landed objects of the two classes' own rows (ctors 0x008FD3C7 / 0x008FD3F8, ??_G 0x008FEE2D / 0x008FEE6D,
  UseLineOfSight 0x008FD3D9 / 0x008FD40A; not the base rows 0x008FD255 / 0x008FD288, whose ??1CAIStateGroupBase copy the new objects carry EQ), LNK2005 on ??0CAIStateGroup_MinionGossip / ..BanditGossip against the ctor
  rows 0x008FD3C7 / 0x008FD3F8. Option S (R48-1 / R57-1): FableWin's module stream puts Alloc, GetName, the ctor, UseLineOfSight, IsTimingCritical,
  ??_E and the dtor of both classes in one compiland, ai_brain_tables.obj (ghidra_out/fablewin_obj_functions.tsv), and HEAD already shows the same
  pair failing for that compiland's landed StandStill Alloc 0x00900460 vs its ctor row 0x008FDE1B (logs/LINK_HEAD_precedent_00900460.txt).
  RULINGS_NEEDED line 1 asks the coordinator to confirm.
- Tracker + witness on HEAD + rG1 + nG1 (logs/sim_G1): moves = rG1's 1 only; 3 / 3 RELOCATION_MATCH, 0 rows miss a pair, 0 NOT_REPRODUCED.
  Derived slot lines: 14 proposed in DERIVED_TABLE_CHANGES_proposed.tsv (each symbol = the target's landed self, or a PDB name for an unlanded
  target; none multi-target); the 2 ??_E lines are skipped (DERIVED_skipped.tsv), not landed.
