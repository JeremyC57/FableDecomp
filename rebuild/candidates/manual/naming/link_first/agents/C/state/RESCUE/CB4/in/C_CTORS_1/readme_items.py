SW='with switches that exist already'
SOURCE="the draft kit SIG_1 of account A (agent ED1), taken out of C_SIG_1 because the homes change their kind"
HEADERS='One shared header gets a switch, off by default: engine/CCreatureAction_ScreamerDrainOutOf.h.'
TITLE='three inline constructors of creature actions take their PDB names, with one deleting destructor, NROWS landed rows'
PROBLEM='These constructors had landed with a pointer parameter (`CThingCreatureBase*`) and as ordinary functions. FableWin.pdb has a reference, and its object files show that retail had them inline.'
DIRECTION='No old name is in a PDB. The new names stand in one PDB only, FableWin.pdb.'
SIGS='None.'
OPEN='0x008C5B70 `HasFrameUpdate` of `CCreatureAction_WaspQueenDie` gets its name in C_R4NAMES_08.'
SUBJECT='three inline creature action constructors take their PDB names, with whole class tables, NROWS rows'
BODY='The constructors of CCreatureAction_ScreamerDrainOutOf, CCreatureAction_WaspQueenDie and CCreatureAction_ForcePushInto take a reference as in FableWin.pdb. They are inline functions in retail (object files of FableWin.pdb), so the homes become pick-any.'
ITEMS=['''**The three homes change from strong to pick-any** (`HOME_CHANGE.tsv`; the rows stand on the MAY list of `home_change.py`). That a constructor is also expanded in another function is no proof by itself. The proof is the place in the object files of FableWin.pdb:

| Address | Constructor | Object and number in FableWin.pdb | Place in Fable.exe | Expanded at |
|---|---|---|---|---|
| 0x0090A760 | `CCreatureAction_ForcePushInto(CThingCreatureBase&, bool)` (0x02B46010) | combat_sequence_whisper.obj, 46, right behind its first user `CCombatSequence_WillForcePush::OnCreate` (45). The `Initialise` of the class stands in creature_action_will.obj, so the constructor came from a header. | as an inline copy of that object | 0x0090A58D (in 0x0090A550), class table 0x012783D4 |
| 0x008C5B30 | `CCreatureAction_WaspQueenDie(CThingCreatureBase&, long)` (0x02A26780) | combat_action_scorpion.obj, 55, right behind its first user `FinishAction` of `WaspQueenDeath` (54) and before the ordinary functions of the class (61 to 63) | behind the template instances, with the inline members and copy constructors at the end of the object | 0x008C532C (in 0x008C52C0) and 0x008C53D5 (in 0x008C5370), class table 0x01280D84 |
| 0x008B9150 | `CCreatureAction_ScreamerDrainOutOf(CThingCreatureBase&)` (0x029F4D00) | combat_action_screamer.obj, 4, right behind its first user `FinishAction` of `ScreamerDrainAttack` (3) and before `Initialise` (6). The default constructor of the class comes from creature_action_register.obj, so the class stood in a header. | behind the last ordinary function, between default constructor, `Clone` and copy constructor | 0x008B90C8 (in 0x008B9010), class table 0x012620C4 |

All three bodies and the four expanded places call the same base constructor with the same constants and store the same table. No call and no word in Fable.exe leads to the bodies.''',
'**The names stand in one PDB (FableWin.pdb).** Ego_r.pdb has no line for these three constructors.',
'**Each row holds the constructor inline in the class now**, with a small helper in the unnamed namespace that creates an object, so that the compiler writes the constructor out. The helpers are internal and have no address in Fable.exe. No landed row calls one of the three constructors by name; the four rows that expand them (0x008B9010, 0x008C52C0, 0x008C5370, 0x0090A550) and 0x008AE260 spell the class with a reference already.',
"""**The three class tables have every slot of Fable.exe.** At HEAD each row modelled its class with one virtual function of an invented name.

SHORTTABLES

For `CCreatureAction_ScreamerDrainOutOf` the header has the whole virtual list already (`_VIRTUAL_MODEL`); a new switch `_INLINE_CTORS` adds the constructor to it. Slot 0 of its table, 0x006F7E40, had a made-up name. It takes the name that FableWin.pdb has (0x023F17F0, one PDB) and becomes a thin row on 0x008B9150.""",
]
