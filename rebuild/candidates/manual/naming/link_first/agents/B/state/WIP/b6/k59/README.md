# B_TREE_DTOR_1: four STLport tree destructors, the fire effect set and a socket list take their own names

Account B link-first kit (B6). Built at __BASE__. Gated at __GATED__. Two add-only opt-ins in one header.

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

- Nine rows keep their names. 0x004E0A05 (the constructor of CFireEffectCreationSet) is written out on the shared class and stays strong. 0x004E27E0, 0x004E284B, 0x004E59E1, 0x004ECAFD and 0x0090AA40 use the shared classes and maps, so they bind the names above.
- 0x00689DF0 (CInputProcessInventory::ProcessInput) takes IS_THING_ALIVE for the player creature from the shared header; its object no longer holds a copy that differs from the home 0x0043DBD0.
- The tree and list functions are explicit instantiations of stlport/fable_map.h and stlport/fable_containers.h. No STLport name stands in the PDB name sets; the element types come from the members' PDB types and from the callers.

- **CTCLight::DrawLight 0x006414A0 and OnAppearanceDraw 0x00641C30**, held back from B_PRIMHANDLE_4. Retail's CTCLight.cpp defines DrawLight first, and OnAppearanceDraw matches only with that body in view. At HEAD both rows held the same body of DrawLight, so two objects defined it strongly. Now 0x00641C30 keeps both functions and 0x006414A0 is an Option S row that includes it (OPTION_S.tsv); each function still matches.
  The pair also takes ~CEnginePrimitiveHandle from the shared header (FABLE_RETAIL_CENGINEPRIMITIVEHANDLE and its _DTOR), as the rows of B_PRIMHANDLE_4 do: the copies of the destructor (60 -> 93 bytes) and the deleting destructor (81 -> 114) now equal the homes 0x0041C4A0 and 0x0041C500.

- **The deleting destructor 0x004E0A32** is an Option S row of the constructor 0x004E0A05 (OPTION_S.tsv), under A's standing permission for thin deleting destructors: (1) its address stands in slot 0 of the class table 0x012421D4 and nowhere else; (2) it calls the class's destructor 0x004E0A1F; (3) the object of 0x004E0A05, the only one that stores the table, emits the copy with retail's 28 bytes.

**The compiler-generated destructor 0x004E0A1F.** The owner's four conditions (EXTRA_RULES, 2026-12-19):
1. PDB flag: `tpi_flags.py '^CFireEffectCreationSet$'` prints `~CFireEffectCreationSet void () [COMPGEN]` in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
2. Retail bytes: 19 bytes that run the tree destructor 0x004DD470 at +0x08 and jump to ~CInitBaseClass 0x0099A410. The class's own table 0x012421D4 is not stored.
3. Match: the row grades RELOCATION_MATCH on engine/CFireEffectCreationSet.h.
4. Name: `??1CFireEffectCreationSet@@UAE@XZ`, the PDB spelling; the landed 0x004E2869 binds it already.

**Header.** engine/CFireEffectCreationSet.h, two opt-ins, off by default.
- `FABLE_RETAIL_CFIREEFFECTCREATIONSET_DTOR_DECL` declares the destructor. 0x004E0A05 and 0x004E284B define it, so their objects call 0x004E0A1F and hold no copy of it.
- `FABLE_RETAIL_CFIREEFFECTCREATIONSET_CTOR_DECL` declares the default constructor. Only rows of this kit define it, so that none of them makes a second copy of the strong 0x004E0A05.

**Home changes.** Strong to pick-any, bytes unchanged. Homes: 0x004DBB49, 0x004DD32B, 0x004DD42F, 0x004DD446, 0x004DD470, 0x004DF974, 0x004E0A1F, 0x004E0A32, 0x004E6DF5. Seven are template instances; 0x004E0A1F and 0x004E0A32 are compiler-generated. 0x0090B7D0 was pick-any before.
One landed object outside the kit defines one of these names: 0x005B7049 has a copy of 0x004E6DF5, identical to the home (`logs/OUTDIFF.txt`).

**Copies.** Differing pick-any copies in the kit rows:
- CTCPhysicsBase::GetPosition(float), home 0x0049D150, which is strong and stays so: the object of 0x00641C30 holds a pick-any copy at HEAD already. Its 84 bytes equal the home and it has no relocations; no code in the object refers to it. The object of 0x006414A0 had none at HEAD and has it now through the included source; a link takes one object of the two.
- As at HEAD: 0x004ECAFD holds `??_GCDefPointeeBase` (34 bytes, home 0x0042D9A0); 0x006414A0 and 0x00641C30 hold the constructors `CRGBFloatColour(const CRGBColour&)` (91 bytes, home 0x0043E470) and CEnginePrimitiveLight (98 bytes, home 0x00642000).
- Gone: in 0x004E27E0 `~_Rb_tree`, clear and _M_erase of map<long, long> (66, 51 and 51 bytes, homes 0x004DD2B1, 0x004DB91F and 0x004DA2AC); in 0x00689DF0 the copy named above.
- 0x0090AA40 emits the 5-byte ~list<DatagrammPacket*> of STLport, which has no landed row; NOHOME_BOOK.tsv gives its retail address 0x0090B970.
- 0x004E0A1F and 0x004E59E1 expand the 5-byte ~map of ContainmentMap (retail has it at 0x004DF98D, not landed) and hold no copy of it: `extern template` declares that one member as instantiated elsewhere, an explicit instantiation declaration and no specialisation. At HEAD the name ~map stood wrongly at 0x004DD470; 0x004E59E1, its only witness, binds `~_Rb_tree` now.

**Tests.** Eight new: 0x004DBB49 0x004DD32B 0x004DD42F 0x004DD446 0x004DD470 0x004DF974 0x004E0A1F 0x0090B7D0. They call the row's function on real nodes; the old ones checked a model of it. The test of 0x004E59E1 now uses the shared classes. All 19 pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH, and its function equals HEAD's under the new names (LEAFEQ.tsv).

**Debt.** None.

**Parent first (Option S).** 0x00641C30 defines two functions strongly, its own and DrawLight; 0x006414A0 adds none. 0x004E0A05 defines only its own function strongly; 0x004E0A32 adds none.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: @C@.

**Left.**
- ~list<LSocket*>: two unlanded 5-byte jumps lead to 0x008F9F50, 0x008FA060 and 0x0090AC01; which one it is stays open, so it is not booked. 0x0090B160 holds such a copy and needs no edit.
- The other three trees have unlanded 5-byte ~map jumps too: 0x004DF8C6, 0x004DF96F and 0x004E76F8. No kit row emits them.
- The opinion list group (0x00456D69 0x00456DC0 0x00456DA4 0x004792CF 0x00479369 0x0047931E 0x00450D90 0x00450855 0x00479359 0x00479449 0x00471C40 0x00471C79 0x00471C9A) waits for B_OPINION_1, because 0x00682810 and 0x00684610 hold differing copies of two of them.

**Moves.** EXPECTED_MOVES.tsv (@M@).

## Landing
- Queue subject: `land: 19 rows, four STLport tree destructors, the fire effect set and a socket list take their own names, one body of CTCLight::DrawLight, @M@ tracker moves`
- Body: `Link-first (account B, B6, kit B_TREE_DTOR_1): four _Rb_tree destructors, the constructors of the fire effect map, the destructors of CFireEffectCreationSet and the base destructor of the datagram packet list take their real names, and their callers bind them through the shared headers. CTCLight::DrawLight and OnAppearanceDraw come from one source. Leaves unchanged; two add-only opt-ins in engine/CFireEffectCreationSet.h. Built at __BASE__.`
