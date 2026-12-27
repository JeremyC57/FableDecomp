# C_R2PLAIN_4: 64 landed rows take the names of the PDBs and of STLport

Account C kit (builder CB4), built from the edits of reader R2 (sheet R2_PLAIN_4). Built at BASESHA. Gated at GATEDSHA. No shared header changes.

**Problem.** Rows and their callers had stand-in names, such as `FableDestVal_008fd8d7`, `ListNodeOwner_0052af6e` and `T::Init`. Callers and homes used different names for one address, so a link left the reference open.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Four destructors of AI state groups**, 0x008FD8D7, 0x008FE094, 0x008FE5DD and 0x00901596, are `??1CAIStateGroup_...@@UAE@XZ` of the shared classes. At HEAD they were free functions, and one was a member of a class `CAggregate_00901596`. Six landed constructors of derived state groups, 0x008FF98E, 0x008FF9C0, 0x0090233C, 0x00900B81, 0x009019EA and 0x00902C55, had a middle class of their own without its member at +0x14. Under these names their objects would hold used copies of the first three destructors that call `~CBaseClass`. Each middle class declares its destructor now. The type records of both PDBs call these destructors, and `~CAIStateGroupBase`, compiler-generated; the line is there because Fable.exe calls them out of line: 0x008FF9A7, 0x008FF9D9 and 0x00902355 call 0x008FD8D7, 0x00900B96 calls 0x008FE094, 0x009019FF and 0x00902C6A call 0x008FE5DD.

2. **Two static initialisers**, 0x0122A680 and 0x0122AE30, come from the units that hold their objects. The compiler names them `_$E2` there.

3. **0x009F1540 is the deleting destructor `??_GCCodeSectionManager`**, from engine/CCodeSectionManager.h.

4. **0x00A86EA0 `CIPhysicsFacesSegmentBase::GetCollidedWithTriangles` gets the parameters of the PDBs**: `const CPhysicsMesh*, float, const C3DVector&, const C3DVector&, vector<long>&`. The name at HEAD had `CWorldMap*` and four `long`. The landed callers 0x00A177A0 and 0x00A17AF0 have the right name already.

5. **0x00BF7F70 `FreeableResourceFreeBlock` is private virtual** in both PDBs, and stands in the class table 0x012A8250. The name at HEAD said public and not virtual.

6. **0x0055BB40 `CHoverable::GIsAnyAlreadyHovered` is protected and takes a global `C2DBoxI&`**; **0x004BC620 `UpdateRenderedLastFrameFlag` is a protected const member of `CTCGraphicAppearance`**. Both PDBs have both names. The only callers, 0x0055BF10 and 0x004BD200, are in the kit.

7. **Two predicates of an anonymous namespace**: 0x00668AB0 `CThingFindHeightZBelowAt::operator()` (Ego_r.pdb and FableWin.pdb) and 0x00945E70 `CIsSeatWithSpaceOwnedBy::operator()` (FableWin.pdb only). The number after `?A0x` belongs to the source file, so it is another one here.

8. **0x00CD2410 is the increment of a tree iterator**, `_Rb_tree_iterator<pair<const CCharString, CScriptGameResourceObjectScriptedThingBase> >::operator++`. The name at HEAD was `SetMiniMapRegionExitTextOffsetX`.

9. **Callers of the changed homes.** They were listed from Fable.exe and from all landed objects. No landed caller keeps an old name of 0x0055BB40, 0x004BC620, 0x00A86EA0 or 0x00BF7F70.

10. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x004942A2 | 0x0049166E |
| 0x006D5B50 | 0x006D5D30 |
| 0x00B2F6E0 | 0x00B2CB40 |
| 0x00E96E10 | 0x00E93D50 |
| 0x0122A680 | 0x01223FF0 |
| 0x0122AE30 | 0x01224BC0 |

11. **23 rows use more shared headers**, with switches that exist already, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/CCountedPointer.h | 2: 0x0048A1A0 0x00696830 |
| stlport/fable_containers.h | 2: 0x0065571A 0x00B7FCE0 |
| engine/NPlayerGui_CDrawQuestInfo.h | 2: 0x00891AD0 0x00891C80 |
| engine/CChunkedFileSuperChunk.h, engine/CCountedPointer.h, fable_string.h | 2: 0x00AB9C50 0x00ABBF30 |
| engine/CTBaseSingleton.h | 1: 0x004175E5 |
| fable_string.h, stlport/fable_map.h | 1: 0x00528610 |
| engine/CCountedPointer.h, stlport/fable_containers.h | 1: 0x006643C0 |
| engine/CTCPhysicsBase.h | 1: 0x00726750 |
| engine/CCreatureActionBase.h | 1: 0x008ED830 |
| engine/CAIStateGroupBase.h, engine/CAIStateGroup_MeleeCombatNearbyBase.h | 1: 0x008FD8D7 |
| engine/CAIStateGroup_MinionReactToCrime.h, fable_compiler.h | 1: 0x008FE094 |
| engine/CAIStateGroup_EatAtTable.h | 1: 0x008FE5DD |
| engine/CAIStateGroup_MinionReactToCrime.h, engine/CThingAICreature.h, engine/CThingBuilding.h | 1: 0x00900B93 |
| engine/CAIStateGroup_StealStealableItem.h | 1: 0x00901596 |
| engine/CAIStateGroupBase.h | 1: 0x00940BD0 |
| engine/CCodeSectionManager.h | 1: 0x009F1540 |
| engine/CIPhysicsFacesSegmentBase.h | 1: 0x00A86EA0 |
| engine/CScriptGameResourceObjectScriptedThingBase.h, fable_string.h, stlport/fable_map.h | 1: 0x00CD2410 |
| engine/CCountedPointer.h, engine/CScreenFilterSThingByPass.h, engine/CScriptThing.h, fable_string.h, stlport/fable_containers.h | 1: 0x00CD2D28 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. One changed name has the old spelling in a PDB and the new one in none: the callee `swap` of 0x00BEDFE0. The new name has the element type of the vector that the caller swaps.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. Six differ from the PDB and stay, because the PDB builds use another STL and STLport 4.6 declares the function so: `resize(n, const T&)` 0x004428F0, 0x0076BF80 and 0x00B7FD00, `erase` 0x00669AF0, `CVectorMap::LowerBound` with STLport's plain pointer 0x005F7F89, and the `vector` constructor with an allocator argument 0x00CD2D28.

**Rows (64)**


**Own functions.** All 64 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** Seven rows keep a wrong name of their own; the kit changes only names that they call. They are the deleting destructors 0x00900B93 and 0x00455FF4, and 0x005ED940, 0x00891C80, 0x00731BF0, 0x00696830 and 0x00726750.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: 64 destructor, initialiser and container rows take their PDB and STLport names (C_R2PLAIN_4)`
- Body: `Destructors of AI state groups, two static initialisers, tree constructors, sort helpers and list members had stand-in names, and callers used other names than the homes. They take the names of the PDBs, or the STLport 4.6 name where the PDBs have no instance. No shared header changes.`
