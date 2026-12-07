# BEH61 run nJ1 (batch form, R56-2): new tier-1 0x009032BC CAIStateGroup_JackOfBladesStage3::Alloc (standalone; R60-1)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x009032BC | ?Alloc@CAIStateGroup_JackOfBladesStage3@@SIPAVCAIStateGroupBase@@XZ | 0x4C | R1 implicit: ??0CAIStateGroup_JackOfBladesBase 0x00902FE8 (out of line) + vptr | 0x0128D404 |
- Source: BEH60's held draft (runs/HELD_nJ1, landing beh60_nK1 held_nJ1) with ONE change: `#pragma optimize("", on)` after the leaf, so optimize("s") covers the
  leaf only (the DEF46 / R45-1 pick-any form; Fidelity: scaffolding, not retail). Header: BEH60's add-only opt-in, unchanged (hdrcheck2 default=same; includer proof 1 / 1 SAME).
## R60-1 (evidence/)
1. Census of the copies landed objects already emit (evidence/CENSUS_SUMMARY.tsv, SYMEQ_census_vec1.txt): 187 + 486 HEAD objects compiled. 32 define
   ??1?$vector@V?$CIntelligentPointer@VCThing@@@@...@std@@QAE@XZ: 31 are symeq 5137f1727e42 (26 insns, the 0x004406D0 shape; the row 0x004406D0's own object among them),
   1 is db3f2f0d60f9 (0x006C3E80's object). None equals the held draft's copy c44b6c0afac1.
2. Cause: the shared model is already right. The 0x004406D0 source compiled with `#pragma optimize("s",on)` prepended gives c44b6c0afac1, the draft's copy. The
   draft's copy was the STLport model under the row's TU-wide optimize("s"). So there is nothing in stlport/fable_containers.h (3,014 includers) to port.
3. With optimize("s") scoped to the leaf, the gained copy is generated at the end of the TU under /O2: symeq 5137f1727e42 = 004406d0.obj (relocations included);
   pk_all EQ at 0x004406D0. The leaf stays /Os (RELOCATION_MATCH); pk_all EQ 8, NEQ 0 (the 20 NOADDR copies are not compared).
4. RULINGS_NEEDED 1: confirm the scoped pragma (DEBT.tsv lists it, as R60-1 asks). Otherwise the alternative is the old draft plus an NF532-4 waiver.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN. relocsym2 OK; objcheck9 bad 0 of 1.
- vtgate2 at HEAD: GATE2 OK, every slot of both tables. ngates.sh prints "1 BAD slots" only because it counts a NOTE line whose text contains "BAD", the
  ??_E?$CIntelligentPointer note.
- pk_all: EQ 8, NEQ 0, NOADDR 20.
- Tracker + witness (work/sim_J1): moves 0; 1 / 1 graded; 0 rows miss a pair. Derived: 8 proposed (all FableWin; 6 also Ego_r), 2 ??_E skipped.
- Link (evidence/LINK_R52.txt): against the landed 0x00902FE8 / 0x009030B9 / 0x00903046 / 0x004406D0 objects, LNK2005 on ??0CAIStateGroup_JackOfBladesBase@@QAE@XZ
  and ??0CAIStateGroup_JackOfBladesStage3@@QAE@XZ (the implicit ctor COMDATs v their landed out-of-line rows). This is the shape of HEAD's 0x00902392 v 0x008FF94E
  (runs/nM1/evidence/LINK_R52.txt). Option S: the Alloc and both ctors are in FableWin ai_brain_tables.obj (evidence/OPTION_S_fablewin.tsv). There is no LNK2005 on
  the ~vector copy.
- R1: R1_CTOR_FLAGS.tsv (landing beh2) marks the default ctor compiler-generated in both Ego_r and FableWin.
