# HP22 qai dtor (2026-11-30): 0x00441CB0 ??1CDrawQuickAccessIcons, 0x00442DA0 ??_GCDrawQuickAccessIcons

The checks are in `2026-11-30_landing_hp22_2dtext_dtor/README.md`.

- **The change:** both rows are on engine/NPlayerGui_CDrawQuickAccessIcons.h plus CDrawBase's retail branch, in 0x00441800's form, with
  three handle-destructor opt-ins and a forward `enum EXboxControllerButton;`. There is no header change, and no ctor opt-in waits.
- **New selves:**
  - 0x00441CB0: `??1CDrawQuickAccessIcons@NPlayerGui@@QAE@XZ` (Ego_r and FableWin);
  - 0x00442DA0: `??_GCDrawQuickAccessIcons@NPlayerGui@@QAEPAXI@Z` (FableWin, one PDB).
- **Byte match:** both functions compile byte-for-byte equal to HEAD (296 B / 30 B).
- **pk_all:** 0 NEQ copies. The scratch 0x0043B570 gate takes `??1`, `??_G` and DeleteData to EQ.
- **Strict:** HEADER_POLICY -> PASS for both rows.
- **Definer link:** 0 added duplicates, with 0x0041C4A0 / 0x0041BE70 / 0x0041C500 in the set; the control adds +1.
- **Table:** one replace.
