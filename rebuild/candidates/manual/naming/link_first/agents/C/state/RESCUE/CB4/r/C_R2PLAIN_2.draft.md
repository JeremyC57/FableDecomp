# C_R2PLAIN_2: 66 landed rows take the names of STLport and of the PDBs

Account C kit (builder CB4), built from the edits of reader R2 (sheet R2_PLAIN_2). Built at BASESHA. Gated at GATEDSHA. No shared header changes.

**Problem.** Rows and their callers had stand-in names for template functions, such as `CForwarder_00592d68`, `SElement24` and `Pair_00cb9fa0`. Callers and homes used different names for one address, so a link left the reference open.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **0x00F344C0 is the constructor of `CFeatDef`**, `??0CFeatDef@@QAE@XZ`. The name stands in FableWin.pdb only. It stores the class table 0x012FB778, which is that of `CFeatDef` (RTTI). The name at HEAD was `CVtable_012fb778`. The unit also writes an unused copy of the constructor of `CSubDefClassBase`, as the landed 0x00F336F0 does; `PK_DEBT.tsv` books it. COPYLINE

2. **0x00773C00 `CTCShop::SetStockState`** takes the enumeration `CTCShop::ESTOCK_STATE`, as both PDBs have it, not `long`.

3. **Nine rows of STLport's copy helpers** (0x00592D68 to 0x00655E2B) pass their arguments on to one callee. They are the `__false_type` forms of `__copy_ptrs`, `__copy_backward_ptrs` and `__copy_backward_aux`, compiled from stlport/fable_containers.h.

4. **Eight rows are heap and sort functions of two element types**: seven of `pair<unsigned __int64, CPersistInfo>` for `CRuntimeScriptedEntityPersist`, and `sort_heap` 0x009B8CA0 of `pair<unsigned long, CDefClassInfo>` for `CDefinitionManager`. Both types have 24 bytes.

5. **Four `WriteToFile` functions of mesh chunks** (0x00AA4CA0, 0x00AA98B0, 0x00AB9AF0, 0x00ABFF70) use the shared retail class. They name the base function 0x00AA78C0 `CChunkedFileSuperChunk::WriteToFile`.

6. **0x0042D201 `map<EUsedKeys, long>::operator[]`** has the allocator argument in its name now, as in both PDBs (Ego_r.pdb 0x0043A83F, FableWin.pdb 0x01B128E5). Its three landed callers 0x0041DF10, 0x0041E10D and 0x0041E16E called a `CKeyMap::operator[]`; they use the map of stlport/fable_map.h.

7. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x0073FE70 | 0x0073FDB0 |

8. **46 rows use more shared headers**, with switches that exist already, in place of declarations of their own:

| Headers | Rows |
|---|---|
| stlport/fable_containers.h | 7: 0x009E93C0 0x009E9420 0x009E94A0 0x009E9730 0x00AA48D0 0x00BEC8D0 0x00F3AFC0 |
| engine/EHeroAbility.h, rebuild_abi.h, stlport/fable_containers.h | 5: 0x005F823B 0x005F8250 0x005F8310 0x005F870C 0x005F8DFD |
| engine/CRuntimeScriptedEntityPersist.h | 5: 0x00CBA750 0x00CBB9D0 0x00CBBE50 0x00CBBEB0 0x00CBC2B0 |
| engine/CCountedPointer.h, stlport/fable_containers.h | 4: 0x00AEB970 0x00AEC910 0x00AEC980 0x00AEC9D0 |
| stlport/fable_map.h | 3: 0x0041DF10 0x0041E10D 0x0041E16E |
| engine/CCountedPointer.h, engine/CInputTypeBase.h, engine/CVectorMap.h, engine/EGameAction.h | 2: 0x00446B40 0x00446B90 |
| engine/CTBaseSingleton.h | 2: 0x005022F0 0x00506F30 |
| engine/CIntelligentPointer.h, rebuild_abi.h, stlport/fable_containers.h | 2: 0x00655DF6 0x00655E2B |
| engine/CRuntimeScriptedEntityPersist.h, engine/CVectorMap.h, stlport/fable_containers.h | 2: 0x00CB93E0 0x00CB9FA0 |
| engine/CVectorMap.h | 1: 0x00445BD0 |
| engine/CCountedPointer.h, engine/CInputTypeBase.h, engine/CVectorMap.h | 1: 0x00445C30 |
| engine/CFadeInFadeOutBase.h, rebuild_abi.h, stlport/fable_containers.h | 1: 0x00592D68 |
| engine/EClothingSuitPart.h, rebuild_abi.h, stlport/fable_containers.h | 1: 0x005BA81B |
| engine/CTCBase.h | 1: 0x0070B680 |
| engine/CIntelligentPointer.h, engine/CMessageEvent.h, fable_string.h | 1: 0x0090ED40 |
| engine/CIntelligentPointer.h, engine/CThingDeadCreature.h, fable_string.h | 1: 0x00936750 |
| engine/CIntelligentPointer.h, engine/CVillageTaskPatrol.h | 1: 0x0093ED30 |
| engine/C3DMeshFileXAnimatedPrimitiveChunk.h, engine/CDataOutputStream.h | 1: 0x00AA4CA0 |
| engine/C3DMeshFileHelperPointChunk.h, engine/CDataOutputStream.h | 1: 0x00AA98B0 |
| engine/C3DMeshFileSubMeshChunk.h, engine/CDataOutputStream.h | 1: 0x00AB9AF0 |
| engine/C3DMeshFileMapChunk.h, engine/CDataOutputStream.h | 1: 0x00ABFF70 |
| engine/CEngineScreenEffectColourFilter.h | 1: 0x00B23EC0 |
| engine/CFeatDef.h, fable_string.h | 1: 0x00F344C0 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB where the new one is not.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. Two differ from the PDB and stay, because the PDB builds use another STL: `CVectorMap::LowerBound`, which returns STLport's plain pointer (0x00447C80), and `vector<T>::resize(n, const T&)` (0x00486189).

**Rows (66)**


**Own functions.** All 66 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** Eight rows keep a wrong name of their own; the kit changes only names that they call. They are the thing-search members 0x005C0D9D and 0x00685EE0, 0x009685C0 `InitStateGroup`, the deleting destructor 0x0070B680, and the list destructors 0x00AEB970, 0x00AEC910, 0x00AEC980 and 0x00AEC9D0.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: 66 heap, sort, copy and mesh-chunk rows take their STLport and PDB names (C_R2PLAIN_2)`
- Body: `Heap, sort and copy helpers had stand-in names, and callers used other names than the homes. They take the STLport 4.6 names with their element types. One constructor is that of CFeatDef, and four mesh-chunk functions use the shared retail classes. No shared header changes.`
