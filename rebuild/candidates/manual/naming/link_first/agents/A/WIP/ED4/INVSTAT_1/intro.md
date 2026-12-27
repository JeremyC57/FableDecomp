**Problem.** `CTCInventoryItem` keeps the last definition it looked up in two static variables. The landed rows call the one at 0x013B8C18 `s_CachedItemDef` (public, a descriptive name). Both PDBs have it: `CTCInventoryItem::MostRecentInventoryItemDef`, private. The one at 0x013B8C14 has its right name (`MostRecentThingDef`) in the member functions; only its exit destructor still used `s_CachedThingDef`.

**Change.** %ROWS% rows:
- 18 member functions read or write the variable by its PDB name now.
- 2 exit destructors (0x01229030 0x01229060) define the variable by its PDB name.
- 2 initializers (0x0121AE20 0x0121AE30) defined an empty class made for one address; each is a thin row that includes the exit destructor's text now.

**Proof.** Ego_r.pdb and FableWin.pdb both have the two private statics, with these types, and `dynamic initializer` / `dynamic atexit destructor` lines for both in tc_inventory_item.obj. `CacheDef` (0x005D94B0) stores the thing definition at 0x013B8C14 and the item definition at 0x013B8C18; the types fit the names.
