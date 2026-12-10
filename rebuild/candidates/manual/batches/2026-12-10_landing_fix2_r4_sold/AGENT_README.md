# r4_sold: CStateBlockFunctionSold::Apply (agent FIX2)

| address | function | HEAD | new |
|---|---|---|---|
| 0x009DF060 | CStateBlockFunctionSold::Apply | DIFFER(1736v1736) TCC_FAIL | RELOCATION_MATCH PASS (ns + st) |

The row is re-authored on the shared headers in the landed sibling shape (CStateBlockFunctionAlphaText 0x009E0AE0 / AlphaBoolean
0x009E0410): `GFGetSystemManager()->GetDisplayManager()->GetRenderManager()` and the CRenderStateManager setters. The statement order and
the enum arguments come from FableWin.pdb's debug body 0x030E90E0. The class identity comes from retail RTTI: vtable 0x0129B9A8, slot 0
= 0x009DF060, COL 0x01356108 = .?AVCStateBlockFunctionSold@@. The symbol is respelled from the made-up `CStateBlockFunctionSoldView`
(QAE) to the PDB `?Apply@CStateBlockFunctionSold@@UAEXXZ`.

Header: engine/CStateBlockFunctionSold.h gets an add-only, default-off opt-in, `FABLE_RETAIL_CSTATEBLOCKFUNCTIONSOLD`: the
`CStateBlockFunctionBase`-derived class with `virtual void Apply()`. The generated struct stays as the default branch. The file carries the
gen_class_headers "GENERATED" banner, and the sibling headers were hand-edited the same way. If the generator is rerun over this class,
keep the opt-in.

Cleanup after landing: `rebuild/include/fable_state_block_sold.h` (the old *View model) has no includer left.

No table, catalog, name-fix or T3 change. Landing is independent of the other runs.
