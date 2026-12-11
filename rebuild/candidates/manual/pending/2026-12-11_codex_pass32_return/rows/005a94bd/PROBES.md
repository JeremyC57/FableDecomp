# CTCInventoryTrade::OpenInventory

The [grouped source and verifier](grouped/README.md) reproduce all 1,482 retail bytes and all 72 relocation fields. FableWin confirms that sellable, buyable and all_items are constructed together at line 1490. The exact reconstruction keeps their original function scope. Earlier measurements follow.


The latest reconstruction and results are in [donor/RESULTS.md](donor/RESULTS.md). The original GetParentThing call recovers the receiver register. The selected source has 1,488 bytes and all 72 operands map to 42 retail targets. A diagnostic scope reproduces the native stack layout. Five downstream category accessors and callers also have complete byte receipts.

Ego_d identifies the enclosing tc_inventory_trade.obj and the three original vector locals sellable, buyable and all_items. The retail control flow distinguishes barber, tattoo, title and ordinary shop inventories. The reconstruction uses the shared CThingPlayerCreature hierarchy and CTCShop component accessor. Both item-card definition queries return typed const definition pointers. The debug-only list cast initializes the original plist_real local. Subsequent virtual calls use plist.

The shared trade member ResetInventoryTradeItems replaces the draft spelling ResetTradeLists. The shared STLport vector push_back supplies the actual component-pointer type. This removes the draft's separate duplicate strong definition. These choices are local to this row.

The current build produces 1,488 bytes and 72 relocation fields. The 1,482-byte retail body ends immediately before 005A9A87. The register allocation for the trade object and menu differs. The source scopes follow the debug locals. FORMS.tsv and VC6_FOR.tsv cover alternative iterator and scope expressions. GROUPS.tsv lists compiling tests with same-translation-unit neighbors. None recovered the six-byte difference.
