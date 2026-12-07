# Landing DEF26 (2026-12-06): ba (CComponent::AddPositionChild) and rd (the 0x013B8AC4 PRedefinerList unit)

| record | rows | kind |
|---|---|---|
| this (ba) | 0x00531BA0 onto the shared headers, self `QAE` -> `?AddPositionChild@CComponent@NUISystem@@UAEXPAV12@@Z` (Ego_r + FableWin); new `#elif` arm `FABLE_RETAIL_C2DVECTOR_ADD_Y_FIRST_COPY_RHS_X` in engine/C2DVector.h (the DEF25 grant: one operator+ form that gives both retail sums at 0x00531CFA / 0x00531D83; an alternative arm to ADD_COPY_RHS_X, not combined with it); TABLE_CHANGES deletes two made-up binders it alone emitted | port |
| `..._def26_rd` | 0x00556540 `?CanAcceptChanges@CRedefinerList@NUISystem@@SI_NXZ`, 0x00556520 `?IsRedefinerListActive@CRedefinerList@NUISystem@@SI_NXZ` (strict ports; NUISystem_CRedefinerList.h add-only `_PREDEFINERLIST`: two statics, no layout change); the made-up `s_pActiveList` renamed to the protected Ego_d `?PRedefinerList@CRedefinerList@NUISystem@@1PAV12@A` (one PDB set) in four row-local models (0x00556470, 0x005565C0, 0x005566A0, 0x00557360; R522-7 name / access only); TABLE_CHANGES deletes the three made-up 0x013B8AC4 lines and adds the PDB static (witness 0x00556540); relabel x3 | port x2 + rename x4 |

Coordinator checks: header bases unchanged since the agent's worktree (c7b0be0b03); C2DVector.h's new `#elif` arm and the CRedefinerList
opt-in leave the default and every existing macro `=same` (hdrcheck2); includer proofs 14,206 src + 1,679 tests (C2DVector.h) and 9, 0 differ.
land_check pre PASS x2; land 1 + 6, 0 held. pk: rd's 3 NEQ are 0x005566A0's, identical in HEAD's object; ba one NF532-4 finding, the
pick-any `?_M_decrement@?$_Rb_global@_N@std@@...` (64 v 57 at 0x004294E2, not leaf-referenced), symeq-identical to the copy landed 0x005331A0
carries (evidence/SYMEQ_decrement.txt), so the identity waiver applies. rd's 0x00557360 emits three multiple-inheritance `??_7`: compared by
hand by DEF26, identical to HEAD. Witness OK x2; derived NF501 add: 0x00535240's own `insert_unique` self (witness 0x00531BA0). Tracker exactly
the 6 expected moves (agree_pdb 33,646, agree_std 5,485). No rulings were needed.

## Open (`PRIORITY def27`)
Campaign run 3's g_ListRegistry cascade (~7 rows: ~CList 0x0053B7F0 over three vftables, its member-dtor callees 0x005357E0 / 0x0053CD46
(wrong-module stand-ins), 0x00535F38 `__find<CList*>` catalogued as CComponent*, find 0x0053C8D0, list erase 0x0053C7B9, Die 0x00536A30 with
new NUISystem declarations; plan in agent HELD.tsv); runs 4 / 5 (0x0047E07F, 0x0056BE00, 0x00625ED0); 0x0062A180; the CWorld rows (CWorld.h
is in the BEH lane's set: ask by HEADER_REQUESTS).

Worktree HEAD at hand-back c7b0be0b03; landed on ab10da5cb4.
