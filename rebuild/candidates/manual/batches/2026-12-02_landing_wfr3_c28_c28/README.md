# wfr3 landing (2026-12-02): closure pool C28, 2 binder rows, 4 naming moves (last pool of the round)

Hand-back: `pending/2026-12-01_wfr3_handback/C28/` (14 units: 2 ported, 2 header_lane, 10 held). Rulings C28-R1 / C28-R2 are in COORDINATOR_RULING.md there.

## Rows

- 0x00485B44 `CPersistContext::Transfer<C3DVector>` (u2): the row-local CPersistContext model gives way to engine/CPersistContext.h (FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS, GETDEFAULTVAL_BODY with engine/CPersistTraits.h), explicitly instantiated; the self becomes the PDB `??$Transfer@VC3DVector@@@CPersistContext@@QAEXPBDAAVC3DVector@@@Z` (target 0x004859AD).
- 0x00800D30 `CPersistContext::Transfer<C2DVector>` (u4): the same recipe with engine/C2DVector.h and the FableWin-proven CPersistTraits<C2DVector> zero default (as landed 0x008008B0); self `??$Transfer@VC2DVector@@@CPersistContext@@...` (target 0x00800B90). Its descriptive_names line is removed (the self is now a PDB name).

Gates: lander 2 landed; tracker exactly the 4 expected moves; pk 0 NEQ; witness 2 of 2. Purity genuine.

## Moves

split_fixable -> agree_pdb: 0x004859AD, 0x00800B90, 0x00485B44; agree_descriptive -> agree_pdb: 0x00800D30. agree_pdb is now 33,015. T3 nf374 lines 2803 / 2804 closed.

## Rulings

- C28-R1: yes. Each object gains one compiler /alternatename line (template spelling = the old non-template spelling). NF531-1's "nothing binds the right-hand side" is read after the batch's own TABLE_CHANGES, which delete the binder's own old table line, so the deletes land with the rows (they did).
- C28-R2: u14 (0x00A3FDC0) stays held for identity research (fold vs propagated self).

## Debt

C28-D1 (R525-1): six other landed objects emit NEQ pick-any copies of `??$Transfer@VC3DVector@@@CPersistContext@@...` (leaf-referenced in 0x0047F58B, 0x004A21F0, 0x00597228): debt of those rows.
