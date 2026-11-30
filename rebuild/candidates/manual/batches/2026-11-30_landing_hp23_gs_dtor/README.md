# HP23 gs dtor (2026-11-30): 0x00444ED0 ??1CDrawGuildSeal (self unchanged), 0x00445390 ??_GCDrawGuildSeal + the implicit-dtor opt-in

The checks are in `2026-11-30_landing_hp23_force_helpers/README.md`.

- **Header (a body change, includers proven):** the same `#ifndef FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_IMPLICIT_DTOR` form.
  equiv_check 0 of 2 differ, and the coordinator's includer recompile is equal.
- **0x00445390:** self `??_GCDrawGuildSeal@NPlayerGui@@QAEPAXI@Z` (FableWin, one PDB). 0x00444ED0 keeps its agree_pdb self.
- **RHP23-2:** on the shared fable_deque.h, both objects would emit a leaf-referenced NEQ `~deque<pair<CCharString,long>>` copy (154 v
  150 B at 0x004432B0).
  - Both rows carry a row-local declaration-only `template<> std::deque<...>::~deque();`, the landed 0x00846410 form.
  - The landed objects reference it as UND only (llvm-nm), with no copy. The link set includes 0x004432B0, and the only new unresolved
    references are CRT (`operator delete`, `_free`).
  - The fable_deque.h body has a DEBT line.
- **Table:**
  - replace line 13177: the stand-in deque spelling -> the full allocator spelling, at 0x004432B0;
  - add `??1CDrawGuildSeal` -> 0x00444ED0, witness 0x00445390.
- **T3:** nf374 closes (T3_CLOSED.tsv).
