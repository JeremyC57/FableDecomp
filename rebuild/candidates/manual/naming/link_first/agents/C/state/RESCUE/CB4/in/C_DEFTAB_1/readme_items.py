SW='with switches of the shared headers'
SOURCE='order 1 of the list of faulty class tables, group DEF'
HEADERS='Fifteen shared headers get opt-in switches, off by default; two headers are new (engine/CSpecialAbilitiesBattleChargeDef.h and engine/CThingGroupDef.h).'
TITLE='the definition classes write their whole class tables, NROWS landed rows'
PROBLEM='The constructors of 25 definition classes were landed with small local classes. Their class tables had a wrong deleting destructor in slot 0, missing overrides in slots 18 to 20 or one slot too many, and most deleting destructors carried made-up names.'
DIRECTION='No old name is in a PDB.'
SIGS='None.'
OPEN='The copies of the vector constructor iterator `??_H` in 0x00457178 and 0x00457776, and so in the thin rows 0x004571EE and 0x0045782F, equal their home 0x004038C0 now (48 bytes; 34 at HEAD). The landed rows that spell `CSpecialAbilitiesBattleChargeDef`, `CThingGroupDef` or `CCutsceneDef` with a class of their own (fourteen for the first, two for the second, five for the third) can move to the headers later.'
SUBJECT='definition classes write their whole class tables, NROWS rows'
BODY='The constructors of 25 definition classes stand on the shared headers now, and each class table they write has all 25 slots of Fable.exe. The deleting destructors in slot 0 take their names from the PDBs and are written by the compiler beside the table.'
ITEMS=['''**Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES''',
'**Nineteen deleting destructors take their PDB names** (`??_G` with the class of the table). They are thin rows: the file includes the unit that writes the table and has no code of its own. Where a PDB has only the `??_E` form, the file says so. 0x0045845A was named after `LandscapeBackgroundPatch`, 0x0047200D had a parameter of the class `CEngineSubPrimitiveText`; both are slot 0 of the tables of `CSoundDef` (0x012349B4) and `COpinionDeedReactionDef` (0x012361DC).',
'**Three virtual functions take their PDB names**: 0x0045FEDE `CSpecialAbilitiesPhysicalShieldDef::Copy`, 0x004600C6 `CSpecialAbilitiesDrainLifeDef::Copy` and 0x00457829 `CSpecialAbilitiesPhysicalShieldDef::GetSizeofClass` (FableWin.pdb, one PDB). Fable.exe reaches them through the class tables only. The two `Copy` functions jump to the landed assignments 0x0045FEE3 and 0x004600CB.',
'''**The destructor in slot 0 follows the bytes.** Where Fable.exe calls a destructor of the class itself, the header declares it under a new switch `_DTOR_DECL`, so that the call stays. Where slot 0 calls the destructor of the base class directly (`COpinionDeedReactionDef`, `CThingGroupDef`, the `CThing...Def` classes with 0x00454B4C), the class declares none.''',
'**0x00F29D00 `CCutsceneDef`** stood on a chain of base classes with invented members. It uses engine/CCutsceneDef.h now, with the constructors of the bases expanded as in Fable.exe; the implicit destructor 0x00F29DC0 is a thin row on it. **0x00459537 `CThingGroupDef`** is the implicit constructor, a thin row on `Alloc` 0x00462864.',
'**New tests**: 0x0045FEDE had a test that only printed a line; the new one checks that both pointers reach the assignment, once. 0x004600C6 checked the call, and the new test also checks the two pointers. 0x00457829 checks the same number as before, on the member function.',
]
