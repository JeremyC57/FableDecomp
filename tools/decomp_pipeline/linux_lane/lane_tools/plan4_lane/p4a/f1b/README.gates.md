
## Gates (run 3 at 1f101c8cbf: KIT_P4A_F1B_GATES_PASS)
- Run 1 stopped at 3b / 3d (0x00723570's base line had the second binder 0x00759900; residual text census needed RESIDUAL_OK). Run 2 stopped at
  step 6 (owner 0x00944470's vtgate2 verdict changed, an improvement: VT_ACCEPT below). Rows 0x00723570 and 0x008CFF60 were dropped between
  runs 1 and 2 (T3 lines).
- Step 1: include_gate clean (0x004197B3, the thin row of 0x00418B7A, is an owner).
- Step 3: 13 replace lines, 0 misses; self_symbols 6 added, 17 replaced; descriptive 1 added. Step 3c: 1021 -> 1021. Step 3d: 21 old
  spellings leave; 0 landed objects outside the kit define or reference any of them. Step 3b: 12 residual text hits, each in RESIDUAL_OK.
- Step 4: regrade 41 / 41 strict (headers + leaf); HDR_AS_HEAD lists every row and owner. Bare / missing `// Leaf:` lines completed on 17 files.
- Step 5: pk_all EQ 40, NEQ 0. 3 no-home copies listed, unbooked and unreached (0x00662850's inline CDefPointer<const CMaterialDef> ctor,
  dtor and Release). Bookings 0.
- Step 6: vtgate2 7 objects, 6 OK (owners unchanged from HEAD), 1 as VT_ACCEPT records: 0x00944470 (improvement only: its vftable slot 0,
  0x009444E0, reads OK under the new const self; HEAD's object reads that slot BAD against the new self; the two local CIntelligentPointer
  stand-in vftables read "retail vftable not found" exactly as at HEAD). `logs/vt_00944470.expected` and `logs/vthead_00944470.txt` kept.
- Step 6b: 0 clashes, 4 HEAD debt (unchanged); new-self definers (N4_TOOLS3): 0 landed objects outside the kit define any of the 23 new selves.
- Step 7d: LEAFEQ PASS for every row and owner (self and callee maps). Step 7b: owner link LNK2005 / LNK1169 lines 2 v HEAD 2, 0 gained (the
  HEAD `??1CMainGameComponent` pair of 0x004197B3 / 0x00418B7A, a thin row and its parent; no LNK1169 apart from LNK2005).
- Step 8: moves 23, expected 23; 0 addresses gain a spelling outside EXPECTED_MOVES.
- N1_TOOLS3 lines: NEQ 0, bookings 0, listed copies 3. Multi-target 44 -> 44, none new.

## Vftable emitters not in the kit (VSLOT rows)
The landed `??_7` emitters of the VSLOT rows' classes (0x0055D520-style ctor rows: 0x00606D20, 0x0052AB20 / 0x00666090, 0x006BF8A0, 0x006C9FE0,
0x006DFF30, 0x0072A630, 0x007DE4A0, 0x00BFB590) were compiled at HEAD: their vftables are already BAD for other reasons (short tables or
stand-in slot names) and none names a respelt row's old spelling in its slot, so none changes; 0x00BFB590's slot 8 already spells the new
`?Load@CLocalDetailPrimitiveMeshZSpriteBatch@@UAE_NAAVCDataInputStream@@@Z` and now agrees with the self. Only 0x00944470 named an old self
(owner above).

## Landing
- **Queue subject:** `land: P4A_F1B twenty-three F1 rows take their two-source PDB signatures (references, const, bool, enum and return types) with their binders (23 moves)`
- **Body:** `Twenty-two F1 rows (R11 tier A, or tier B with a vftable-slot or caller check) and 0x00A10720 (PDB name in the default wchar_t mangling) respell their selves in place; 17 binders and owners follow, 13 binder-witnessed table lines take the PDB spellings, one friend line rests on PDB access, and 13 rows that would cascade or measured NEQ go to T3. Gated at 1f101c8cbf, 23 tracker moves.`
