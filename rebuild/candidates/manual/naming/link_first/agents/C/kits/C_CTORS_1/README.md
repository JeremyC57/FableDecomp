# C_CTORS_1: three inline constructors of creature actions take their PDB names, with one deleting destructor, 5 landed rows

Account C kit (builder CB4), built from the edits of the draft kit SIG_1 of account A (agent ED1), taken out of C_SIG_1 because the homes change their kind. Built at b666c02dfa. Gated at 6ad24129ef. One shared header gets two switches, off by default: engine/CCreatureAction_ScreamerDrainOutOf.h.

**Problem.** These constructors had landed with a pointer parameter (`CThingCreatureBase*`) and as ordinary functions. FableWin.pdb has a reference, and its object files show that retail had them inline.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **The three homes change from strong to pick-any** (`HOME_CHANGE.tsv`; the rows stand on the MAY list of `home_change.py`). That a constructor is also expanded in another function is no proof by itself. The proof is the place in the object files of FableWin.pdb:

| Address | Constructor | Object and number in FableWin.pdb | Place in Fable.exe | Expanded at |
|---|---|---|---|---|
| 0x0090A760 | `CCreatureAction_ForcePushInto(CThingCreatureBase&, bool)` (0x02B46010) | combat_sequence_whisper.obj, 46, right behind its first user `CCombatSequence_WillForcePush::OnCreate` (45). The `Initialise` of the class stands in creature_action_will.obj, so the constructor came from a header. | as an inline copy of that object | 0x0090A58D (in 0x0090A550), class table 0x012783D4 |
| 0x008C5B30 | `CCreatureAction_WaspQueenDie(CThingCreatureBase&, long)` (0x02A26780) | combat_action_scorpion.obj, 55, right behind its first user `FinishAction` of `WaspQueenDeath` (54) and before the ordinary functions of the class (61 to 63) | behind the template instances, with the inline members and copy constructors at the end of the object | 0x008C532C (in 0x008C52C0) and 0x008C53D5 (in 0x008C5370), class table 0x01280D84 |
| 0x008B9150 | `CCreatureAction_ScreamerDrainOutOf(CThingCreatureBase&)` (0x029F4D00) | combat_action_screamer.obj, 4, right behind its first user `FinishAction` of `ScreamerDrainAttack` (3) and before `Initialise` (6). The default constructor of the class comes from creature_action_register.obj, so the class stood in a header. | behind the last ordinary function, between default constructor, `Clone` and copy constructor | 0x008B90C8 (in 0x008B9010), class table 0x012620C4 |

All three bodies and the four expanded places call the same base constructor with the same constants and store the same table. No call and no word in Fable.exe leads to the bodies.

2. **The names stand in one PDB (FableWin.pdb).** Ego_r.pdb has no line for these three constructors.

3. **Each row holds the constructor inline in the class now**, with a small helper in the unnamed namespace that creates an object, so that the compiler writes the constructor out. The helpers are internal and have no address in Fable.exe. No landed row calls one of the three constructors by name; the four rows that expand them (0x008B9010, 0x008C52C0, 0x008C5370, 0x0090A550) and 0x008AE260 spell the class with a reference already.

4. **The three class tables of the four constructors have every slot of Fable.exe in the rows of this kit.** Four other rows are open, see below. At HEAD each row modelled its class with one virtual function of an invented name.

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x012620C4 `CCreatureAction_ScreamerDrainOutOf` | 81 | 1 slot, 1 unnamed | right | 0x006F7E40 0x008B9150 0x008B9190 |
| 0x012783D4 `CCreatureAction_ForcePushInto` | 81 | 1 slot, 1 unnamed | right | 0x0090A760 |
| 0x01280D84 `CCreatureAction_WaspQueenDie` | 82 | 1 slot, 1 unnamed | right | 0x008C5B30 |

For `CCreatureAction_ScreamerDrainOutOf` the header has the whole virtual list already (`_VIRTUAL_MODEL`); a new switch `_INLINE_CTORS` adds the constructor to it. The size check behind the new lines keeps its old number (62), so no other row reads another text (23 rows can reach the header, 0 differ in the preprocessor output with the switches off). Slot 0 of its table, 0x006F7E40, had a made-up name. It takes the name that FableWin.pdb has (0x023F17F0, one PDB) and becomes a thin row on 0x008B9150.

5. **0x008B9190, the constructor with a target, keeps its name and its kind** and is in the kit for its class table. It had a class of its own (one slot of 81) and with it a copy of the deleting destructor that differed from 0x006F7E40 at HEAD already: it called `~CCreatureAction_ScreamerDrainOutOf` where Fable.exe calls `~CCombatActionBase` 0x0062E900. The home had another name there, so nothing tied the two together; the rename does. It uses the shared header now, with the switch `_TARGET_CTOR` that declares it. The table has all slots, and the copy equals the home in bytes and callees.

6. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x006F7E40 | 0x008B9150 |

7. **4 rows use more shared headers**, with switches that exist already, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_ScreamerDrainOutOf.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 2: 0x008B9150 0x008B9190 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCDParticleEmitter.h, engine/CTCPhysicsBase.h, engine/CThing.h, engine/CThingCreatureBase.h, engine/ThingAlive.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x008C5B30 |
| engine/C3DVector.h, engine/CCombatActionBase.h, engine/CCountedPointer.h, engine/CCreatureActionBase.h, engine/CCreatureAction_ForcePushInto.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CTCPhysicsBase.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x0090A760 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB. The new names stand in one PDB only, FableWin.pdb.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. None.

**Rows (5)**

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x006F7E40 | `CCreatureAction_ScreamerDrainOutOf_scalar_deleting_destructor(CCreatureAction_ScreamerDrainOutOf *, int, unsig` | `CCreatureAction_ScreamerDrainOutOf::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x008B9150 | `CCreatureAction_ScreamerDrainOutOf::CCreatureAction_ScreamerDrainOutOf(CThingCreatureBase *)` | `CCreatureAction_ScreamerDrainOutOf::CCreatureAction_ScreamerDrainOutOf(CThingCreatureBase &)` | FableWin.pdb |
| 0x008B9190 | (caller) | own name unchanged; new callee names: none | |
| 0x008C5B30 | `CCreatureAction_WaspQueenDie::CCreatureAction_WaspQueenDie(CThingCreatureBase *, long)` | `CCreatureAction_WaspQueenDie::CCreatureAction_WaspQueenDie(CThingCreatureBase &, long)` | FableWin.pdb |
| 0x0090A760 | `CCreatureAction_ForcePushInto::CCreatureAction_ForcePushInto(CThingCreatureBase *, bool)` | `CCreatureAction_ForcePushInto::CCreatureAction_ForcePushInto(CThingCreatureBase &, bool)` | FableWin.pdb |

**Own functions.** All 5 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at 345acaaef7: pre-check PASS; step 4: 5 of 5 rows; step 4c: 10 references, 0 BAD, 1 stand-in names as at HEAD; step 4d: 5 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 5 OK. Behaviour tests, `logs/kit_tests.log`: 5 rows, 0 not PASS.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

No line had to be corrected.

**Open, as at HEAD.** Four rows outside this kit still write one of the three tables with a class of their own: 0x006F5C10 and 0x008B9010 (table 0x012620C4), 0x008ADFE0 (table 0x012783D4) and 0x008C5370 (table 0x01280D84). They are on the action list of builder CB2. 0x008C5B70 `HasFrameUpdate` of `CCreatureAction_WaspQueenDie` gets its name in C_R4NAMES_08.

**Not checked.** The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing

- Queue subject: `land: three inline creature action constructors take their PDB names, with whole class tables, 5 rows (C_CTORS_1)`
- Body: `The constructors of CCreatureAction_ScreamerDrainOutOf, CCreatureAction_WaspQueenDie and CCreatureAction_ForcePushInto take a reference as in FableWin.pdb. They are inline functions in retail (object files of FableWin.pdb), so the homes become pick-any.`
