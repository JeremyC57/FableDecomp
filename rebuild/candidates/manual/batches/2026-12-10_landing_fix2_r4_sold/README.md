# Landing fix2_r4 (2026-12-10, account A, agent FIX2): 0x009DF060 CStateBlockFunctionSold::Apply, now byte-exact under its PDB name

The row was in the landed catalog but never byte-matched (DIFFER(1736v1736), test TCC_FAIL; full scan 2026-12-09). Re-authored in the landed
sibling shape (AlphaText 0x009E0AE0, AlphaBoolean 0x009E0410), the CRenderStateManager setters in FableWin 0x030E90E0's order and arguments.
RELOCATION_MATCH PASS non-strict and strict; purity genuine; pk_all 21 inline NOADDR, no NEQ; reloc_identity no HARD/WARN.
- Self respelled from the made-up `?Apply@CStateBlockFunctionSoldView@@QAEXXZ` to the PDB `?Apply@CStateBlockFunctionSold@@UAEXXZ` (Ego_r
  0x00B32280); retail RTTI agrees (vtable 0x0129B9A8 slot 0 = 0x009DF060, COL `.?AVCStateBlockFunctionSold@@`).
- Header: engine/CStateBlockFunctionSold.h, add-only default-off opt-in FABLE_RETAIL_CSTATEBLOCKFUNCTIONSOLD (the CStateBlockFunctionBase-derived
  class with virtual Apply; the generated struct stays as the #else branch); no landed includer (ppid: none).
- New test compiled from the row; catalog pass pattern kept. No table, catalog or T3 change.
- Debt: rebuild/include/fable_state_block_sold.h has no includer left.
- Tracker: 009df060 unmeasured -> agree_pdb.
