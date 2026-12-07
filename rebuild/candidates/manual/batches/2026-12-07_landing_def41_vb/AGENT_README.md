# runs/vb (DEF41 scope 1c, nf303 binder): CCountedPointer<vector<NInventory::CItem> >::DeleteData 0x005C281C -- READY

| row | old self | new self | grade |
|---|---|---|---|
| 0x005C281C (21) | `?OnDie@CTCMapwho@@QAEXXZ` (made up; the "CTCMapwho OnDie row" of nf303) | `?DeleteData@?$CCountedPointer@V?$vector@VCItem@NInventory@@...@@SIXPAX@Z` (Ego_r + FableWin) | strict RM PASS (HEAD: strict HEADER_POLICY) |

- Retail stores the address in the CCPPointerInfo block (Reset 0x005C29CE, `mov [eax+4],0x5C281C`); the landed Reset row already binds this
  PDB spelling at 0x005C281C. The landed 0x00BB6330 recipe (engine/CCountedPointer.h `delete static_cast<T*>(data)`); ~vector out of line
  through an explicit-specialization declaration.
- **TABLE_CHANGES.tsv:** 1 delete (`@FableH1_5c281c_005c1e30@4`, witness 005c281c, only emitter). **relabel.tsv**: 0x005C281C.
- The object also carries a pick-any `??_G?$vector@VCItem@...` copy (NOADDR until runs/vg lands; symeq-identical to vg's leaf, 11 insns).
- Gates: relsym 0; pk no NEQ; vtgate none; ppcheck same. Census: 0x005C29CE / 0x005BF9E3 carry DeleteData copies already NEQ at
  0x005C281C at HEAD (FLAGS F41-1, pre-existing; unchanged by this run). Independent of nf303's key (0x005C1F03): lands on its own.
