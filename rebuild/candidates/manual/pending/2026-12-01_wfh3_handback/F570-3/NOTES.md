# WH3E: F570-3 (engine/CSphere.h, row 0x00814D10)

- Verdict: ready. UNITS/wh3e_f570_3 (README has every gate). The first probe passed: vland RELOCATION_MATCH on both sides, leaf
  raw-equal 127/127.
- Header: engine/CSphere.h gains the add-only opt-in FABLE_RETAIL_CSPHERE_INLINE_CTOR (6 lines after the pinned assert). It gives the
  declared `CSphere(const C3DVector& base, float radius)` an out-of-class inline body `: Radius(radius), Base(base) { }`.
  - The body is out of class because the in-class declaration already exists (line 20). Wrapping that line would be a body change.
  - The constructor name is in one PDB set: FableWin.pdb ??0CSphere@NBBBMaths@@QAE@ABVC3DVector@@M@Z.
- Row: it drops its local NBBBMaths::CSphere view, includes the header under the macro, and calls `sphere(centre, GetRadius(thing))`.
  - The self, the leaf bytes, the relocations and the undefined symbols are unchanged.
  - One NOADDR pick-any ctor is respelled to the PDB order, a spelling landed 0x00815070 already emits.
- Tracker: 0 moves, 0 new splits. Table: no lines. T3: restore nf420 3202 (0x0129BA3C named in column 4 only).
- Includers: closure 25, token 5 flag, real 0. objeq 5/5 equal.
- Process note: one recursive grep for HOLDS files fell back to the working directory (an empty `find` result) and also scanned
  .git/index. Nothing from it was used and no git command was run; noted for the record.
- Lock 00814d10 released.
