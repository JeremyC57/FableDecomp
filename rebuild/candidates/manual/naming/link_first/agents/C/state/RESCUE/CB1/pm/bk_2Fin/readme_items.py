SW='with no switch'
SOURCE='orders 2 and 3 of the list of faulty class tables, group DEF'
HEADERS='No shared header changes.'
TITLE='the constructors of definition classes write their whole class tables, NROWS landed rows'
PROBLEM='The constructors of these definition classes were landed with small local classes that have one virtual function. Each such row wrote a class table with one slot in place of the 25 of Fable.exe, and its object can be the one from which the linker takes the table.'
DIRECTION='No old name is in a PDB.'
SIGS='None.'
OPEN='The definition classes whose `Copy`, `Transfer` or `GetSizeofClass` still has a made-up name, and those whose `Alloc` calls the constructor, follow in the next kits of this group.'
SUBJECT='definition constructors write whole class tables from the units of their Alloc functions, NROWS rows'
BODY='The constructors of these definition classes are the compiler\'s own. The unit of Alloc already expands each of them on the shared headers and writes the right class table, so the constructor row includes that unit now, in place of a small local class.'
ITEMS=['''**Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES''',
'''**Each constructor row is a thin row on the unit of its `Alloc`** (Option S, owner ruling of 2026-11-24): it has no code of its own. Both PDBs mark the default constructor of each class as compiler-generated in the type records; the header of the `Alloc` row states it (rule R1, owner, 2026-12-06), but for 0x0045974E and 0x004E3B6C, see below. `Alloc` is `return new CLASS;`, so VC7.1 writes the constructor, the deleting destructor and the class table there, all three on the shared header. The bytes of the constructor in that object are equal to Fable.exe, with every call.''',
'''**Fourteen deleting destructors take their PDB names** (`??_G` with the class of the table) and are thin rows on the same units.''',
'**Two units do not state that record.** For 0x004E3B6C (`CTrollBattleDef`) the shared header declares no constructor, so VC7.1 writes it. For 0x0045974E (`CEngineThemeGroupDef`) the unit of 0x004629D2 has a class of its own with an inline constructor that is empty; the class table and the bytes are equal to Fable.exe.',
'''**0x004D33B0 (`CKickableDef`) and 0x004D50A0 (`CCrateStackDef`) write their function themselves and are no thin rows.** The unit of their `Alloc` is compiled for size, which aligns a function to one byte; both constructors stand on a 16-byte boundary in Fable.exe and were landed with that alignment. The rows build the compiler's own constructor from the same shared header for speed; the 18 bytes are the same. An inline function that is never called and leaves no code names the class table first, so that the deleting destructor in the object keeps the form of its home. It is marked as scaffolding.''',
]
