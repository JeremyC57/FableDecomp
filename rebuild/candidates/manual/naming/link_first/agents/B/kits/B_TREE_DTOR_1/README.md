# B_TREE_DTOR_1: four STLport tree destructors, the fire effect set and a socket list take their own names

Account B link-first kit (B6). Built at 144bcd3346. Gated at dc5d55518e. Two add-only opt-ins in one header.

**Problem.** Ten rows stood under propagated labels or stand-in types (OnReadFinished_*, TextureFormat_Handler_13, FableDestVal_004e0a1f, a free function for a deleting destructor). Their callers reached them through private stand-ins, so no reference to them could resolve by name.

**Fix.**

| Row | Now | Shown by |
|---|---|---|
| 0x004DD32B | `~_Rb_tree` of map<EObjectAugmentationType, CDefString> | ~CObjectAugmentationsDef 0x004ECAFD runs it for LoopingSounds and InitSounds; it calls that tree's clear 0x004DB99F |
| 0x004DD42F | `~_Rb_tree` of map<long, float> | it calls that tree's clear 0x004DBAD3; 0x004E27E0 runs it twice |
| 0x004DD470 | `~_Rb_tree` of map<CDefString, long, CCompareDefString<long> > | the type of CFireEffectCreationSet::ContainmentMap in Ego_r.pdb; clear 0x004DBB20 |
| 0x004E6DF5 | `~_Rb_tree` of map<long, CEnginePrimitiveHandle> | the landed 0x005B7049 binds exactly this name; clear 0x004E4108 |
| 0x004DBB49, 0x004DD446, 0x004DF974 | the tree base, tree and map constructors of ContainmentMap | each is the only callee of the next, up to 0x004E0A05 |
| 0x004E0A1F, 0x004E0A32 | destructor and deleting destructor of CFireEffectCreationSet | slot 0 of the class table 0x012421D4 is 0x004E0A32, which calls 0x004E0A1F |
| 0x0090B7D0 | `~_List_base` of list<DatagrammPacket*> | 0x0090B970 is the 5-byte ~list that jumps to it |

- Eleven rows keep their names. 0x004E0A05 (the constructor of CFireEffectCreationSet) is written out on the shared class and stays strong. 0x004E27E0, 0x004E284B, 0x004E59E1, 0x004ECAFD and 0x0090AA40 use the shared classes and maps, so they bind the names above.
- 0x00689DF0 (CInputProcessInventory::ProcessInput) takes IS_THING_ALIVE for the player creature from the shared header; its object no longer holds a copy that differs from the home 0x0043DBD0.
- The tree and list functions are explicit instantiations of stlport/fable_map.h and stlport/fable_containers.h. No STLport name stands in the PDB name sets; the element types come from the members' PDB types and from the callers.

- **CTCLight::DrawLight 0x006414A0 and OnAppearanceDraw 0x00641C30**, held back from B_PRIMHANDLE_4. Retail's CTCLight.cpp defines DrawLight first, and OnAppearanceDraw matches only with that body in view. At HEAD both rows held the same body of DrawLight, so two objects defined it strongly. Now 0x00641C30 keeps both functions and 0x006414A0 is an Option S row that includes it (OPTION_S.tsv); each function still matches.
  The pair also takes ~CEnginePrimitiveHandle from the shared header (FABLE_RETAIL_CENGINEPRIMITIVEHANDLE and its _DTOR), as the rows of B_PRIMHANDLE_4 do: the copies of the destructor (60 -> 93 bytes) and the deleting destructor (81 -> 114) now equal the homes 0x0041C4A0 and 0x0041C500.

- **CTCPhysicsBase::GetPosition(float) 0x0049D150** comes from the class body in engine/CTCPhysicsBase.h (existing opt-in FABLE_RETAIL_CTCPHYSICSBASE_INTERPOLATED_POSITION_BODY); the row had it written out. 0x006414A0 now includes the source of 0x00641C30, which expands the member and so emits a pick-any copy; beside a strong home that is a duplicate definition.
- **GetRenderPositionForThing 0x004BBF00** had its own model of CTCPhysicsBase, whose GetPosition(float) held the test for interpolation == 1 (126 bytes). The test stands in the function now and the class is the shared one.

- **The deleting destructor 0x004E0A32** is an Option S row of the constructor 0x004E0A05 (OPTION_S.tsv), under A's standing permission for thin deleting destructors: (1) its address stands in slot 0 of the class table 0x012421D4 and nowhere else; (2) it calls the class's destructor 0x004E0A1F; (3) the object of 0x004E0A05, the only one that stores the table, emits the copy with retail's 28 bytes.

**The compiler-generated destructor 0x004E0A1F.** The owner's four conditions (EXTRA_RULES, 2026-12-19):
1. PDB flag: `tpi_flags.py '^CFireEffectCreationSet$'` prints `~CFireEffectCreationSet void () [COMPGEN]` in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
2. Retail bytes: 19 bytes that run the tree destructor 0x004DD470 at +0x08 and jump to ~CInitBaseClass 0x0099A410. The class's own table 0x012421D4 is not stored.
3. Match: the row grades RELOCATION_MATCH on engine/CFireEffectCreationSet.h.
4. Name: `??1CFireEffectCreationSet@@UAE@XZ`, the PDB spelling; the landed 0x004E2869 binds it already.

**Header.** engine/CFireEffectCreationSet.h, two opt-ins, off by default.
- `FABLE_RETAIL_CFIREEFFECTCREATIONSET_DTOR_DECL` declares the destructor. 0x004E0A05 and 0x004E284B define it, so their objects call 0x004E0A1F and hold no copy of it.
- `FABLE_RETAIL_CFIREEFFECTCREATIONSET_CTOR_DECL` declares the default constructor. Only rows of this kit define it, so that none of them makes a second copy of the strong 0x004E0A05.

**Home changes.** Strong to pick-any, bytes unchanged. Homes: 0x004DBB49, 0x004DD32B, 0x004DD42F, 0x004DD446, 0x004DD470, 0x004DF974, 0x004E0A1F, 0x004E0A32, 0x004E6DF5, 0x0049D150. Seven are template instances; 0x004E0A1F and 0x004E0A32 are compiler-generated. 0x0090B7D0 was pick-any before.
0x0049D150 is a written inline member. Evidence: Ego_r.pdb lists `GetPosition C3DVector (float)` of CTCPhysicsBase as user-written (`tpi_flags.py`); retail calls the function at seven places (0x0049DB74, 0x00663E12, 0x006A1B50, 0x006A4EBF, 0x00705337, 0x00836B86, 0x0083D38E) and expands the same expression in others, among them 0x00641C30 and 0x007EA2F0.
Eight landed objects hold a pick-any copy at HEAD. 0x00641C30, 0x00705240, 0x007EA2F0, 0x007EA580, 0x00837B30, 0x0083B6B0 and 0x0083DC80: each equals the home (84 bytes, no relocations). 0x004BBF00: differed at HEAD (126 bytes), equals the home after the kit.
Of the other homes, one landed object outside the kit defines a name: 0x005B7049 has a copy of 0x004E6DF5, identical to the home (`logs/OUTDIFF.txt`).

**Copies.** Differing pick-any copies in the kit rows:
- As at HEAD: 0x004ECAFD holds `??_GCDefPointeeBase` (34 bytes, home 0x0042D9A0); 0x006414A0 and 0x00641C30 hold the constructors `CRGBFloatColour(const CRGBColour&)` (91 bytes, home 0x0043E470) and CEnginePrimitiveLight (98 bytes, home 0x00642000).
  Five such copies that code or a class table uses stand at HEAD and five after the kit: `??_GCDefPointeeBase` once (0x004ECAFD), the two constructors twice each. They are unchanged, and the kit neither changes their homes nor binds them anew.
- Gone: in 0x004E27E0 `~_Rb_tree`, clear and _M_erase of map<long, long> (66, 51 and 51 bytes, homes 0x004DD2B1, 0x004DB91F and 0x004DA2AC); in 0x00689DF0 the copy named above.
- 0x0090AA40 emits the 5-byte ~list<DatagrammPacket*> of STLport, 0x004E0A1F and 0x004E59E1 the 5-byte ~map of ContainmentMap. Neither has a landed row; NOHOME_BOOK.tsv gives their retail addresses 0x0090B970 and 0x004DF98D. Nothing in the objects refers to the ~map copies: both rows expand the function and call `~_Rb_tree` 0x004DD470, as retail does. At HEAD the table has the name ~map wrongly at 0x004DD470, from 0x004E59E1 only, which binds `~_Rb_tree` now.
- 0x0090AA40 also holds the 5-byte ~list<LSocket*>, unreferenced. At HEAD the table has that name at 0x008F9F50, which is ~_List_base<LSocket*> (its row's own name). 0x0090AA40 was the only binder and calls `~_List_base` now, so the kit deletes the line and books the name at 0x008FA060 (NOHOME_BOOK.tsv).
  Evidence: a scan of retail's code finds four references to 0x008F9F50. The call at 0x0090ABF1 and the jump at 0x0090AC01 lie inside 0x0090AA40, the jump at 0x0122A205 inside 0x0122A200 (it loads the list's address first). The fourth, 0x008FA060, is a function of its own that is only the jump: the ~list.
  Three landed objects outside the kit define ~list<LSocket*> too: 0x0090B160, 0x0121F850 and 0x0122A200. Compared: each copy is 5 bytes, one jump to `~_List_base<LSocket*>`, equal to 0x008FA060 in bytes and target; nothing refers to it.
- This is the first kit built with the builder of 920e11319f (retired_copy also takes a row without a line for the name). The copy it skips under the new case is ~map (`??1?$map@VCDefString@@J...`) in the object of 0x004E0A1F: 5 bytes, unreferenced.

**Tests.** Ten new: 0x0049D150 0x004BBF00 0x004DBB49 0x004DD32B 0x004DD42F 0x004DD446 0x004DD470 0x004DF974 0x004E0A1F 0x0090B7D0. They call the row's function on real nodes; the old ones checked a model of it. The test of 0x004E59E1 now uses the shared classes. All 21 pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH, and its function equals HEAD's under the new names (LEAFEQ.tsv).

**Debt.** None.

**Parent first (Option S).** 0x00641C30 defines two functions strongly, its own and DrawLight; 0x006414A0 adds none. 0x004E0A05 defines only its own function strongly; 0x004E0A32 adds none.

**Left.**
- ~list<LSocket*> 0x008FA060 and the two other booked 5-byte destructors have no row yet.
- The other three trees have unlanded 5-byte ~map jumps too: 0x004DF8C6, 0x004DF96F and 0x004E76F8. No kit row emits them.
- The list of COpinionDeedEffectsDef (0x00450D90, 0x00450855 and eleven more) is the kit B_OPINION_1.

**Moves.** EXPECTED_MOVES.tsv (15).

## Landing
- Queue subject: `land: 21 rows, four STLport tree destructors, the fire effect set and a socket list take their own names, one body of CTCLight::DrawLight, GetPosition(float) from its class, 15 tracker moves`
- Body: `Link-first (account B, B6, kit B_TREE_DTOR_1): four _Rb_tree destructors, the constructors of the fire effect map, the destructors of CFireEffectCreationSet and the base destructor of the datagram packet list take their real names, and their callers bind them through the shared headers. CTCLight::DrawLight and OnAppearanceDraw come from one source. Leaves unchanged; two add-only opt-ins in engine/CFireEffectCreationSet.h. Built at 144bcd3346.`
