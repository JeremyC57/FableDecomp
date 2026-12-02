# wfr3 landing (2026-12-02): closure pool C08, 5 binder rows, 8 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C08/` (36 units; the rest held / header_lane with verdicts).

- Rows 0x0046F4F0 0x004E1E06 0x00710B80 0x004D1FE0 0x0082CD00: stand-in vector / tag-vector copy ctors and assignments
  (CLensFlareElementDefVector, CVillageTaskTypeVector, CVectorTransitionBlendAlpha, CVectorShort, CTagVector<...>, SMember0C_8 / _30)
  replaced by the STLport std::vector instantiations through stlport/fable_containers.h and the engine headers.
- Moves: 0x0046F565 0x004E201F 0x007101A0 0x00710700 0x004D07A0 0x0082C980 split_fixable -> agree_pdb; 0x004D0830 0x004D08A0
  split_unknown -> split_fixable (one stand-in spelling left each). agree_pdb 32,920.
- Debt: landed 0x00889650 still emits its own row-local ??4SMember0C_8 (retail 0x00888EE0), now untabled (C08-D2 / F13);
  0x0082CD00 defines FABLE_RETAIL_CTEXTURE twice (identical). Ruling C08-R1 (0x005D85DE folded vector copy) concerns a held unit.
- Gates: land_all OK; tracker exactly 8 moves; purity genuine; multi-target 21 -> 21.
