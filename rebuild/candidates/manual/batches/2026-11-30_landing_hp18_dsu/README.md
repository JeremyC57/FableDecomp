# HP18 dsu (2026-11-30): 0x00439070 on the CDrawStatUpdates header, 0x0064DD4D's slot 1 respelled

The shared checks are in `2026-11-30_landing_hp18_transferin/README.md`.

- **0x00439070** uses engine/NPlayerGui_CDrawStatUpdates.h in place of its local class line.
  - The objects are section-equal to HEAD's. The llvm-nm diff is four `$L<digits>` label names at the same section, value and class:
    identical under RHP18-5.
- **0x0064DD4D:** the `??_7CDrawSpiritTargetingCursor@NPlayerGui@@6B@` slots (llvm-readobj -r) now read:
  - slot 0 `ClearPrimitivesIfNecessary`;
  - slot 1 `?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ`, which was the made-up `EmptyVirtual_00442760` (RHP16-1).

  `EmptyVirtual_00442760` has 0 hits left in rebuild/src and rebuild/oracles.
- **Tracker:** no move.
- **Held:** 0x0043B570. On the header its `DeleteData<CDrawStatUpdates>` copy goes NEQ, so it ports with the implicit-destructor rows
  0x00441B90 / 0x00442CC0 (HP19 item 3).
