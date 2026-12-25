SW='with switches of the shared headers'
SOURCE='orders 2 and 3 of the list of faulty class tables, group DEF: the classes whose constructors C_MAPCTOR_1 respelled, and three classes left over from the other kits of the group'
HEADERS='engine/CClockDef.h is new. engine/CChestDef.h gets one opt-in switch, `FABLE_RETAIL_CCHESTDEF_MEMBER_TYPES`, off by default. The other rows use switches that are there.'
TITLE='eight definition classes: constructor, deleting destructor and whole class table, NROWS landed rows'
PROBLEM='The constructors of these eight definition classes wrote a class table with one slot, with three wrong slots or with an unnamed deleting destructor, because their units had local classes or because the deleting destructor was landed under a made-up name.'
DIRECTION='No old name is in a PDB. The new names are written by the compiler for the class; the destructor of each class is virtual.'
SIGS=''
SUBJECT='eight definition classes: constructor, deleting destructor and whole class table, NROWS rows'
BODY='The constructors of CTargetingDef, CMaterialDef, CTrapDef, CClockDef, CChestDef, CFlammableDef and CTavernGameCardBaseDef stand on the shared headers now and write the class table with all 25 slots of Fable.exe. Their deleting destructors and the one of NUISystem::CUIMiscThingsDef have the name the compiler gives them. CClockDef gets a shared header.'
OPEN='Later work: the assignments 0x0045D729 and 0x004E5C89 and the Transfer functions 0x0045D923 and 0x004E5D08 still have a local model of their class.'
ITEMS=['''**Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

SHORTTABLES''',
'''**The deleting destructors 0x0045470E, 0x004E4552, 0x004E5EEC, 0x004317B0, 0x004D8072, 0x004E2869 and 0x004E2DCB are thin rows** on the unit that writes the class table (Option S, owner ruling of 2026-11-24): they have no code of their own.''',
'''**engine/CClockDef.h is new**: base, members and virtual functions from the class record of both PDBs, offsets from Fable.exe (`Sound` at +0x28, `HandType` at +0x34, 0x38 bytes). All seven landed functions of the class use it, in place of seven local models.''',
'''**0x004304E0 and 0x004317D0**: the copy of `_M_erase` of `map<CCharString, long>` that these units write and use had 59 bytes in place of the 53 of its home 0x0043020A. The switch `FABLE_RETAIL_STLP_CHAR_LONG_ERASE_OWNER_PASS26` of stlport/fable_map.h, which other rows use already, compiles it for size as retail did. The differing unused copies of `clear` (0x0043027A) and of the destructor 0x004302CD are gone with it..''',
'''**0x004D3826 `CChestDef`**: the member at +0x30 is a `CCharString` in Ego_r.pdb; the header had a stand-in of the same size. With its type the compiler writes the constructor and the deleting destructor of Fable.exe by itself; one function in an unnamed namespace, never called and marked "scaffolding, not retail", makes it do so.''',
'''**0x00432C40 `NUISystem::CUIMiscThingsDef::Alloc` is a thin row on the unit of 0x004304E0.** That unit defines the factory already, because its `new` is what makes VC7.1 write the constructor and the class table. With a file of its own the function would be defined twice. Name and bytes stay.''',
]
