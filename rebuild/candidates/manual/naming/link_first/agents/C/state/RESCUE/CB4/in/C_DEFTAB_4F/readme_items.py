SW='with switches of the shared headers'
SOURCE='orders 2 and 3 of the list of faulty class tables, group DEF'
HEADERS='engine/CDrunkennessDef.h, engine/CBalverineBattleDef.h and engine/CAreaOfEffectAttackDef.h get one opt-in switch each, `FABLE_RETAIL_<CLASS>_DEF_OVERRIDES`, off by default. Five headers are new: engine/CAbilityDef.h, engine/CSmokeGeneratorDef.h, engine/CSpecialAbilitiesForcePushDataDef.h, engine/CSummonableCreatureDef.h and engine/CTeleporterDef.h.'
TITLE='definition classes: constructors with whole class tables, and the functions of those tables under their PDB names, NROWS landed rows'
PROBLEM='The constructors of these definition classes were landed with small local classes and wrote a class table with one slot in place of 25. In each of the tables a function of the class itself (`Transfer`, `Copy` or `GetSizeofClass`) also had a made-up name, for example `CGiftDef_Copy` as a free function.'
DIRECTION='No old name is in a PDB. All new names are.'
SIGS='None.'
SUBJECT='definition constructors write whole class tables whose Transfer, Copy and GetSizeofClass have their PDB names, NROWS rows'
BODY='The constructors of these definition classes are the compiler\'s own and stand on the unit of Alloc now, on the shared headers. The functions in their class tables that had landed as free functions with made-up names are members of the class again, under the names of the PDBs.'
OPEN='The definition classes whose constructor needs a member type that the shared header does not have yet follow in the next kits of this group. Rows outside the kit that have a local class `CTeleporterDef`, `CSmokeGeneratorDef`, `CSummonableCreatureDef`, `CSpecialAbilitiesForcePushDataDef` or `CAbilityDef` can take the new headers later.'
ITEMS=['''**Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES''',
'''**Each constructor row is a thin row on the unit of its `Alloc`** (Option S, owner ruling of 2026-11-24): it has no code of its own. Both PDBs mark the default constructor of each class as compiler-generated in the type records (rule R1, owner, 2026-12-06). `Alloc` is `return new CLASS;`, so VC7.1 writes the constructor, the deleting destructor and the class table there. The bytes of the constructor in that object are equal to Fable.exe, with every call.''',
'''**The homes of the slots 18, 19 and 20 are members of their class now.** They were free functions with an unused second parameter, or members of helper classes. `Transfer` hands each member to `CPersistContext::Transfer<T>` in the order of the class; `Copy` calls `CDefClassBase::operator=` 0x00431F10 and then copies each member, which is the member-wise assignment expanded as in Fable.exe; `GetSizeofClass` returns `sizeof` of the class. Members have their names from Ego_r.pdb.''',
'''**SLOT0 deleting destructors take their PDB names** (`??_G` with the class of the table) and are thin rows on the same units.''',
'''**The Alloc rows 0x0044F8A5, 0x0044FF53, 0x004D885E, 0x004D8C91, 0x004D9152 and 0x004DA82B** use the shared header in place of a class of their own. The bytes and the calls do not change. 0x004D885E had a model with an opaque body; its constructor 0x004D4C3E is not expanded there but called, in Fable.exe and in the object.''',
'''**Selection change (step 7d).** 2 homes, 0x004D4C3E, 0x004D537C, go from strong to pick-any. They are the default constructors of `CSummonableCreatureDef` and `CFireballSpellLevelDef`; both PDBs mark them as compiler-generated in the class records, and VC7.1 writes such a constructor as a pick-any copy in the unit that uses it (`Alloc`). They stand on the MAY list and in HOME_CHANGE.tsv.''',
]
