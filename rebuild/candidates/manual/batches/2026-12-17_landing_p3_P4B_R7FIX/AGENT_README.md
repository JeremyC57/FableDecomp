# P4B_R7FIX: STLport `_M_lower_bound` / `_M_upper_bound` return `_Link_type` (pure rename, 0 tracker moves)

PLAN4 rulings R7d, R7e and R7f. A pure rename kit. It was built with respell_batch (`--headers --hand`, lane copy, `logs/`) at
634f282f4c and gated there: `KIT_P4B_R7FIX_GATES_PASS` (1187 s).

## What changes
- **`stlport/fable_map.h` (+12 / -15).**
  - Both private out-of-line bounds return `_Link_type` (the typed node pointer) in every branch. Source: STLport-4.6.2/stlport/stl/_tree.h lines 482 and 495, which agree with 4.5.1, 4.5.3, 4.6 and 4.6.1. Only 5.0.x, whose header node is embedded, returns `_Base_ptr`.
  - The `FABLE_RETAIL_INVENTORY_TYPED_LOWER_BOUND_PASS29` opt-in is removed. Its typed spelling is now the only one, so its `#define` is dropped from 0x005AC10E and 0x005ACEDA.
  - The `CUIStateTree` specialisation takes the same return.
- **Header-route emitters: 74 rows.**
  - These are the rows whose preprocessed text differs (the `--headers` reading, gate step 4b).
  - Among them is 0x00991350, which P4B_STL2 moved onto fable_map.h.
  - 19 of them define a bound out of line, through an explicit instantiation or specialisation spelt `_Rb_tree_node_base*`. Those sources respell that spelling to `<tree>::_Link_type`.
- **The 4 Option S thin rows of 0x004B5500's TU** (0x004B2510, 0x004B3CE0, 0x004B4260, 0x004B4A10).
  - They reach the header only through the parent's `.cpp`, which the `--headers` grep misses.
  - Each carries a one-line comment so the build takes it as a changed row, and OPTION_S.tsv links one object per TU.
- **22 local node-base rows: row-local STLport models of the same bounds.**
  - Which rows: the H-18 rows that share a target with a header route, except 0x00991350 (now a header row), plus:
    - 0x005B18AA and 0x005B18D7, selves whose `// Leaf:` must move with their binders;
    - 0x00580B2F, which binds 0x0057FEB1 / 0x0057FED6 together with header-route 0x0078CD80;
    - 0x005CBF72, the self that H-18 row 0x005CC2D6 binds.
  - Without the last two, those targets would keep the old spelling beside the new one.
  - The edit: the declaration returns `_Link_type`, and the definition and explicit instantiation are spelt `<tree>::_Link_type`.
    - Where the local class lacked the typedef, it gets STLport's `typedef _Rb_tree_node<_Value>* _Link_type;`.
    - Where a body's last-node local is a `_Base_ptr`, it returns `static_cast<_Link_type>(__y)`. The base is at offset 0, so this emits no code.
  - Three models needed a complete value type so the typed node converts to its base:
    - 0x008AE420: STLport `_Vector_base`'s three members as the body of its forward-declared `vector`;
    - 0x00990CD0: `CThreadedFileManager::CPendingObjectSortKey`'s 4-byte Ego_r body, as 0x009906B0 and engine/CThreadedFileManager.h spell it;
    - 0x009906B0: `_Rb_tree_node<V>`.
  - The 22 tests are behaviour models with no row link and no includers, so none changed.
- **Linking tests: 2.** The 0x0098E7D0 and 0x0098E770 tests define the two bounds against the shared header, so they take the `_Link_type` definition spelling.
- **Comment-only `// Flags:` lines: 8 rows.** The gate's c32book flags reading needs them:
  - 0x004BAEF0, 0x004BB200, 0x00559A90 and 0x0077A890: `none` becomes `/O2 /Oy`;
  - 0x00533D30, 0x00734340 and 0x0098E7D0: an empty `// Flags:`, which the reader's `\s*` runs into the next line, becomes `/O2 /Oy`;
  - 0x005ACEDA: becomes the catalog's literal `/O2 /Oy /W3 /O2 /Oy`.
- **`// Leaf:` self lines.** All 30 bound selves of SELF_SYMBOLS.tsv now spell the typed return; respell_batch writes the full new self, which also completes the cut-short Leafs. The tracker reads self_leaf from the source comment; without this, 22 selves would go agree_std -> split_unknown.

## Proof
- **Every row is OBJEQ** (objeq_rename, whole object) under its rename map: 99 rows proven, 0 left, 0 leafeq.
- **The map** is `logs/HAND.tsv`, 123 lines:
  - each pairs an old `...PAU_Rb_tree_node_base@2@...` symbol with its `...PAU?$_Rb_tree_node@<V>@2@...` twin on the member and class prefix;
  - 5 lines are map-only (no retail target) in 0x006C8350, 0x00734340 and 0x0077A890.
- **Control group: 11 rows already on `_Link_type`.** All are OBJEQ with an empty map and have no RENAME line:
  - 0x004B3A20, 0x004B4770, 0x005AC10E, 0x005ACEDA (the PASS29 rows);
  - 0x0098EB20, 0x0098EFF0 (CThreadedFile);
  - 0x004B27F0, 0x004B97D0, 0x004BAEF0, 0x004BB200, 0x005BBF9D.
- **The 12 "other" binder rows** keep their own row-local typed `_Rb_tree` model and include no stlport header. Untouched.
- **Table: 37 deletes + 38 adds.**
  - Every old (X, T) whose binders are all respelt is deleted. definer_check kept 0, and DEFINER_KEPT is empty.
  - The extra add is 0x009D2B50's new self: its old self had no reloc line. It is the step 3d hand check (orphan census in the gate log).
- **self_symbols:** 30 replaced.

## Tracker moves: 0 (EXPECTED_MOVES = the dry run)
- The 105 owner and target addresses were dry-run on the placed kit (dry_check, `DRYREC`): moves 0, gain_spelling 0.
- respell_batch's own tracker check agrees (0 moves).
- This is a consistency kit. Every bound target already read agree_std or its multi-spelled status, and keeps it under the vendor spelling.

## Lane copy of respell_batch (`logs/respell_batch_lane_copy.diff`)
Two changes:
- the import path;
- `_flagstrip` reads `// Flags:` as the gate does (drops /O2 /Oy /W3, and `none` is no flags). The stock tool stopped on the 5 `none` / duplicated-catalog rows above.

No tools change ships. Proposed tools fix: respell_batch `_flagstrip` and c32book's `^// Flags:\s*(.*?)` (whose `\s*` crosses a newline) should agree on `none` and on an empty line.

## Passed / failed / unopened (R7f scope)
- **Header routes:** 74 passed (all, including the 11 control rows).
- **Option S thin rows:** 4 passed.
- **Local node-base rows:** 22 passed, 0 failed.
- **Unopened, now T3 lines:**
  - the 22 local-only node-base rows (P4B_R7FIX2; there were 24 before 0x00580B2F and 0x005CBF72 joined this kit);
  - the 11 waiting rows and 3 pair thunks, also P4B_R7FIX2;
  - find / _M_find template-ness;
  - 0x005B3167's public (QBE) declaration at 0x0042AE90.

## Gate
Gated at 634f282f4c; `KIT_P4B_R7FIX_GATES_PASS`.
- **Step 1:** 55 staged sources and tests; 0 includer lines; header policy 0 gained warnings (3 notes); catalog, manifest and oracle edits 0.
- **Step 3:** 75 table lines (37 deletes + 38 adds), 0 adds already present.
  - Multi-target 44 -> 44, none new.
  - self_symbols: 20 added and 10 replaced in place. Symbols at 2+ addresses: 1019 -> 1019.
- **Step 3d:** 37 symbols leave the tables, and 0 of them is still a live self. The orphan census (13,322 objects) finds no landed definer or referencer. Residual binders 0.
- **Step 4:** strict regrade 99 / 99 MATCH or RELOCATION_MATCH with PASS (strict headers and strict leaf).
  - The first gate attempt stopped here at 97 / 99: the two linking tests above did not compile. They are fixed in this kit.
- **Step 4b:** 12,070 includers of 611 headers; 74 differ, all kit rows.
- **Step 5 (N1_TOOLS3 lines):**
  - pk_all EQ 818, NOADDR 3033, NEQ 0, NEQ_AMBIG 0; debt copies changed 0; 119 HEAD-debt copies unchanged.
  - No-home pick-any copies gained: 0 stopping, 6 listed (unbooked, unreached; `logs/NOHOME_gained.txt`).
    - 5 are the map-only respelt bound copies in 0x006C8350, 0x00734340 and 0x0077A890.
    - 1 is a per-TU anonymous-namespace symbol in 0x0098E770.
  - Bookings: none.
- **Step 6:** vtgate2 7 objects with a vftable, 7 OK, VT_ACCEPT empty.
- **Step 6b:** 0 landed objects outside the kit define any of the 30 new selves. strongdef: 0 clashes, 36 HEAD debt.
- **Step 7c:** 99 / 99 OBJEQ_RENAME PASS.
- **Step 7b:** owner link LNK2005 / LNK1169 lines 4 v HEAD 24; LNK2005 symbols or definers gained 0, nothing LNK1169.
- **Step 8:** moves 0, expected 0; 0 addresses gain a spelling outside EXPECTED_MOVES.

## T3 lines
- **Fixed:** none. No existing T3 line covers a bound return of these rows.
- **Added (T3_ADD.tsv):** 3:
  - the 22 local-only rows;
  - find / _M_find (24 table addresses);
  - 0x005B3167 QBE v ABE.

## Landing
- **Queue subject:** `land: STLport map bounds return _Link_type as STLport 4.6.2 _tree.h declares them: fable_map.h, 74 header emitters, 4 thin rows and 22 local tree models respelt, 37 table lines renamed, 0 tracker moves (PLAN4 kit P4B_R7FIX)`
- **Body:** `Pure rename (ruling R7f): the private _M_lower_bound / _M_upper_bound of the shared and row-local STLport _Rb_tree models now return _Link_type (STLport-4.6.2 _tree.h:482/495), the PASS29 typed opt-in is folded in, every row OBJEQ under its rename map, the 11 control rows identical with an empty map, 30 self Leaf lines and 30 self_symbols lines respelt, 37 reloc_bindings lines renamed (+0x009D2B50's self added), 0 tracker moves.`
