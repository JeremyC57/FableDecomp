SW='with switches of the shared headers'
SOURCE='orders 2 and 3 of the list of faulty class tables, group DEF'
HEADERS='Eight shared headers get opt-in switches (`FABLE_RETAIL_<CLASS>_ALLOC`, `_DEF_OVERRIDES`, `FABLE_RETAIL_CENGINEDEF_CLASS`), off by default: engine/CBuyHouseDef.h, engine/CCameraCollisionDef.h, engine/CConfigOptionsDefaultsDef.h, engine/CContextSensitiveItemDef.h, engine/CEngineDef.h, engine/COccupiableDef.h, engine/CStockItemDef.h and engine/CVillageMemberDef.h. engine/CDragonActionHoverDef.h is new.'
TITLE='definition classes: the unit of Alloc writes the constructor, the deleting destructor and the whole class table, NROWS landed rows'
PROBLEM='`Alloc` and the constructor of these definition classes were landed with small local classes and wrote a class table with one slot in place of 25. Most of the `Alloc` functions and some functions of the class table also had made-up names.'
DIRECTION='No old name is in a PDB. All new names are.'
SIGS='`Alloc` returns `CDefClassBase*` in both PDBs, not a pointer to the class itself; the rows whose landed name said otherwise take the PDB form.'
SUBJECT='definition classes: Alloc, constructor and whole class table from one unit, with the PDB names, NROWS rows'
BODY='Alloc of these definition classes stands on the shared header now. Its unit also writes the default constructor, the deleting destructor and the class table with all 25 slots of Fable.exe, and the functions concerned have the names of the PDBs.'
OPEN='The definition classes without a shared header follow later.'
ITEMS=['''**Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES''',
'''**Constructor and deleting destructor are thin rows on the unit of `Alloc`** (Option S, owner ruling of 2026-11-24): they have no code of their own. Both PDBs mark the default constructor of each class as compiler-generated in the type records (rule R1, owner, 2026-12-06).''',
'''**0x0045406A and 0x004E0D33** (`Copy`, slot 19) and **0x004D4110** (`GetSizeofClass`, slot 20) were free functions; they are members of the class of their table again.''',
]
