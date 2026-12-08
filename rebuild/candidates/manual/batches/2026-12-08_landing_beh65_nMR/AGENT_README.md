# BEH65 run nMR (batch form, R56-2): new tier-1 0x00900D9E ?Alloc@CAIStateGroup_MinionLeaveRegion@@SIPAVCAIStateGroupBase@@XZ (lands AFTER uMR)
- 36 bytes /Os, the nS2 AvoidRegionExit 0x00901E45 form: the R1 implicit default ctor inlined (CAIStateGroupBase ctor 0x008FD255, vftable 0x0128A380), on the
  class header's existing VIRTUAL_MODEL + GETNAME_ALLOC opt-ins. No header edited, no table change (its three relocations are bound by other witnesses).
- New files (NEWFILES.tsv); catalog line $S/batch/BEH65_nMR_oracle.tsv (outside the run dir).
- DERIVED_TABLE_CHANGES_proposed.tsv: slot 11 IsRunnable / slot 12 Update (witness 00900d9e); slotscreen ok 1 / 2 at HEAD (Update conflicts with HEAD's Adapter
  self), ok 2 / 2 with uMR's self applied. The ??_E slot-0 line is not proposed (0x00900DC2's self is a made-up free function: NAME_FIXES).
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN. relocsym2 OK; objcheck9 bad 0 of 1.
- vtgate2: with uMR applied (vtsim) ??_7CAIStateGroup_MinionLeaveRegion@@6B@ 14 / 14 OK, slot 0 ??_G bytes EQ (28), GATE2 OK (logs/vtgate2.txt); at HEAD bindings slot 12
  is BAD (wants the Adapter spelling: logs/vtgate2_head.txt), hence uMR first.
- pk_all (main HEAD bindings and post uMR + nMR tables): EQ 2 / NEQ 0 / NOADDR 1 (??1CAIStateGroupBase EQ 0x008FD288; the implicit ctor COMDAT
  ??0CAIStateGroup_MinionLeaveRegion@@QAE@XZ EQ 0x008FE202).
- Tracker with uMR (+ derived lines): no extra move. Witness with uMR: 2 / 2, 0 miss, control 2 / 2.
