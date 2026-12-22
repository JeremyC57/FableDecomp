# INVENTORY_005BF482: GetResurrectionItemInInventory calls GetAllItems under a made-up type (OPEN_1 finding 3)
Problem: 005bf77d has a strong stand-in body ?GetAllItems@CTCInventoryBase@NInventory@@QAEXAAUCItemVector@@@Z instead of calling 005bf482. Below it, 005bf2c6 and 005bf03c define made-up names, so 005bf482 and 0059cf49 bind a name no object has.

## Names (all in tc_inventory_base.obj, functions 177 to 180 in Ego_r)
- 005bf03c CItem::GetItemThings: Ego_r 006225d9, FableWin 0236006f.
- 005bf2c6 CCategory::GetAllItemsInCategory: Ego_r 006225fd, FableWin 02363d71.
- 005bf482 CTCInventoryBase::GetAllItems: Ego_r 00622624, FableWin 0236809e.
- 005bf77d GetResurrectionItemInInventory: Ego_r 00622645, FableWin 02366c9e.

## Rows to edit
- One Option S unit, owner 005bf77d with the four bodies in address order; 005bf03c 005bf2c6 005bf482 thin. No header edit. The other 29 binders of 005bf482 are right.

## Settled: do not decide again
- With GetAllItems only declared the caller has 324 bytes, not 334 (SR10/try/005bf77d_005bf77d): `&items` escapes. The stand-in hid that. So each function that takes the vector is visible and out of line, down to push_back 005947b6 and _M_insert_overflow 0059400c, as in 00596cce.
- The row keeps its local CThing and CTCInterface1A models; porting them is not needed for the link.

## If the caller differs
- 334 is the target. First look at whether push_back or overflow got inlined into GetItemThings; then try GetItemThings with a named pair local (HEAD's text).
- If the unit cannot match: respell 005bf03c and 005bf2c6 as rows of their own (their link error is independent) and leave 005bf77d.

## Claims
- None is active on the four rows. The old S2_FC3 claim of account A on 005bf77d is done (2026-12-01).

## Read or inferred
- Read: the four sources, SR10's trial source, headers, PDB object tables. Include structure of the draft traced; nothing compiled.
- Inferred: that visibility of the whole chain restores the 334 bytes.

STATUS: READY TO TRY (compile src owner 005bf77d; the thin rows are graded from it)
