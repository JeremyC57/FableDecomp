# HP21 health dtor (2026-11-30): 0x00441800 ??1CDrawHealth, 0x00442960 ??_GCDrawHealth, 0x00444050 Reset<CDrawHealth>

The checks are in `2026-11-30_landing_hp21_airres_724010/README.md`.

- **The change:** the two destructor rows are on engine/NPlayerGui_CDrawHealth.h plus CDrawBase's retail branch. There is no header
  change.
- **0x00442960:** its self is now `??_GCDrawHealth@NPlayerGui@@QAEPAXI@Z` (FableWin, one PDB), and its catalog is relabelled to
  ``NPlayerGui::CDrawHealth::`scalar deleting destructor'``.
- **0x00444050:** it now sees CDrawHealth complete, so its leaf-referenced DeleteData<CDrawHealth> copy goes NEQ 8 v 23 -> EQ 23. Its
  research HOLDS line 69 and DEBT line close.
- **Scratch 0x0043B570 (RHP20-1):** Health's DeleteData, `??1` and `??_G` copies read EQ, and exactly those three pk lines change.
- **Strict:** 0x00441800 goes HEADER_POLICY -> PASS. Definer link: the same 4 HEAD duplicates, +0, and the control adds +1.
- **Table:** add `??1CDrawHealth` -> 0x00441800, witness 0x00442960.
- **HEAD's ClearEffects duplicate:** `?ClearEffects@CDrawHealth@NPlayerGui@@QAEXXZ` is defined at both 0x00647AB4 and 0x00644644. It
  is outside this unit and has a research HOLDS line for the naming lane.
