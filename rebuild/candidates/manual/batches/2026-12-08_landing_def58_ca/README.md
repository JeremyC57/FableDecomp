# Landing DEF58 (2026-12-08): the CTCInventory ctor 0x00590D32 on engine/CTCInventory.h, its STLport containers, then ~CTCInventory's `??_G` (td)

Two records land 7 rows, with 8 tracker moves. Within the landing, agree_pdb gains 4 (34,145 after) and agree_std gains 4 (5,539 after).

| record | rows | kind |
|---|---|---|
| this (ca) | 0x00590D32 `??0CTCInventory@@QAE@AAVCThing@@@Z` is ported onto engine/CTCInventory.h, and the in-source `#pragma optimize("y", off)` is gone (F58-1; the catalog flags are unchanged). Five callees are respelt to the names the port calls: 0x005931DA STLport `list<NUISystem::CEditBox*>::list(const allocator&)`, 0x00594DF4 `vector<CFadeInFadeOutBase>::resize(n)` (Ego_r + FableWin), 0x00593ED0 `map<long,NUISystem::CComponent*>::map()` (FableWin only, one PDB set), 0x00593A9D `_Rb_tree(const less&, const allocator&)`, 0x005932EA `_Rb_tree_base(const allocator&)`. New behaviour tests on the shared headers restate each row's existing pass pattern (F58-2 / F58-3); no new `// Pass:` pattern. | port + 5 respells |
| `..._td` | 0x00594CD2 made-up `?CTCInventory_ScalarDeletingDestructor@@YIPAXPAXHI@Z` → `??_GCTCInventory@@UAEPAXI@Z`, a thin row of 0x00589C55's file. This is DEF57's held run, unchanged, regraded on HEAD (F58-5). | thin respell |

**Q57-1 answered.** Without the y-off pragma, the ctor object's `??_GCTCInventory` COMDAT is the frameless 11-instruction body (hash
71c66fe2c933), identical to the 0x00589C55 object's and td's. The frame-pointer copy that kept td held is gone, and pk_all on all 7 objects is 0 NEQ.

## Table (ca: 6 deletes, 6 adds; td: none). For account B: a new row calling an old spelling no longer binds
- `??0CEditBoxList@@QAE@ABU?$CAllocator@PAX@@@Z 005931da` → `??0?$list@PAVCEditBox@NUISystem@@...@std@@QAE@ABV?$allocator@...@1@@Z`
- `??0CComponentByLongMap@@QAE@XZ 00593ed0` → `??0?$map@JPAVCComponent@NUISystem@@...@std@@QAE@XZ`
- `?reserve@?$CPODVector@J@@QAEXK@Z 004433f0` is deleted. The right `vector<long>::resize` is already bound at 0x004433F0.
- `?reserve@?$CPODVector@VCFadeInFadeOutBase@@@@QAEXK@Z 00594df4` → `?resize@?$vector@VCFadeInFadeOutBase@@...@std@@QAEXI@Z`
- `??0SEntry_00594df4@@QAE@XZ 00436560` is deleted. `??0CFadeInFadeOutBase@@QAE@XZ` is already bound there. This removes one of the three stand-ins
  T3 nf295 names; that line stays open (F58-6).
- `?Set@CArray_00594df4@@QAEXKABUSEntry_00594df4@@@Z 00594cee` → `?resize@?$vector@VCFadeInFadeOutBase@@...@std@@QAEXIABVCFadeInFadeOutBase@@@Z`
- `?ListNode_AllocateNode_00593a9d@@YGXK@Z 005932ea` → `??0?$_Rb_tree_base@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@...@std@@QAE@ABV?$allocator@...@1@@Z`
- Added with no delete: `??0?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@...@std@@QAE@ABU?$less@J@1@ABV?$allocator@...@1@@Z 00593a9d`,
  witness 0x00593ED0.

Full spellings are in TABLE_CHANGES.tsv.

## Rulings (coordinator)
1. **Q58-1: no, run cb waits.** cb covers 0x004E3275 ~CTCIdleScheduler as binder, and the tree destructors 0x004DD56C, 0x004DD52B and 0x004DBC3A.
   As with Q56-1 / Q57-1, the self respells wait for their binder's port, so no address carries a new PDB self beside its binder's made-up line.
   - The next DEF agent first tests the step DEF58 names: the compiler-generated destructor, forced out of line and diffed against retail.
   - If that form matches only with the header's `virtual ~CTCIdleScheduler()` declaration changed, that is a header change to virtual-ness:
     RULINGS_NEEDED first, announced to account B.
   - DEF58's identifications are queued as `PRIORITY def59`:
     - 0x004DD56C is the `_Rb_tree<EIdleStateGroup, pair<const EIdleStateGroup, CAIStateGroupBase*>>` destructor, not a list;
     - 0x004DD52B is the `<EIdleStateGroup, long>` tree destructor;
     - 0x004DBC3A is that tree's clear;
     - 0x004DFAC0 is a new ~map stub row.
2. **Derived slot lines: none applied** (`DERIVED_TABLE_CHANGES_held.tsv` in both records; 5 from ca, 4 from td).
   - slotscreen rejects four as CONFLICTs: ConstructScreen 0x005907A6, ConstructScreenPC 0x00591E5E and GlobalUpdate 0x00591E8C have made-up or
     QAE selves, and `??_E` at 0x00594CD2 now carries the PDB `??_G` (td).
   - It keeps `?OnCreate@CTCInventory@@UAEXXZ` at 0x00582944, but that row's Leaf is `?OnCreate@CTCInventory@@QAEXXZ`, a spelling slotscreen does
     not see. The line is held as at DEF57's landing.
   - All four self flips are queued (`PRIORITY def59`).

## Coordinator checks
- The run was built at 42c2f852f9. land_check pre's stale stage passed at HEAD a9cdbd86f0: orig/ equals HEAD and the payload is fresh, for all 7 rows.
- land_check (`session_kit/run_template.sh`, ca then td):
  - pre PASS for both;
  - lander 6 / 6 and 1 / 1 landed, 0 held, multi-target 21 → 21;
  - tracker exactly the 8 expected moves;
  - pk_all --leaf OK (0 leaf-referenced NEQ);
  - witness OK (control 7 / 7 and 1 / 1).
- No header changes. No T3 line names a row of either run.
- The agent's root hand-back files are here as `AGENT_*` (NOTES, RULINGS_NEEDED, NAME_FIXES, HELD, FLAGS, empty HEADER_REQUESTS / DESCRIPTIVE_NAMES /
  DEBT / R522_7).
