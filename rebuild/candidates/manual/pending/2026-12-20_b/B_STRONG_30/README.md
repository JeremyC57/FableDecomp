# B_STRONG_30: 17 callers of eight rows drop their own strong copy or made-up alias and use the shared body under its PDB name

Account B link-first kit (B7, strong-copy rows, group 2: wrong binding; form of B_STRONG_1). Built with `respell_batch.py prep / build --headers --pk-debt` (hand row edits;
`logs/B_STRONG_30.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 3a35be96cd. Gated at 0968d8a238.

**Problem.** Each caller reaches a landed row under another name, or defines its own strong copy of it above the call. A link then keeps that copy, or leaves the name unresolved,
and never reaches the row.

**Fix.** The callers use the shared headers and their existing opt-ins. No header edit.

**Rows (18: 17 callers, 1 home).**

| Home | Name | Callers | How |
|---|---|---|---|
| 0x0040DCE0 | IS_THING_ALIVE<CThing*> | 0x005840A6, 0x006463FF, 0x00787E12, 0x008D29C0 | engine/ThingAlive.h template, out of line. 0x008D29C0 only declares it (its local thing model stays from HEAD; the shared body would need a wider one) |
| 0x004CC340 | IS_THING_ALIVE<CIntelligentPointer<CThing> > | 0x00787E12, 0x0096FCD0, 0x0096FF10 | the same header |
| 0x00669D30 | CSpecialEffectsDef::GetEffectFromString | 0x008C9FE0 | shared header; was a made-up `CalcAndLookup`. GetSubDef<CSpecialEffectsDef> 0x00669580 is bound right too |
| 0x0076D2F0 | CTCEnemy::AreThingsEnemies (static) | 0x0064A1AE, 0x00807B70 | engine/CTCEnemy.h, declared only. AreThingsAllies 0x0076D4F0 is respelt in 0x0064A1AE too |
| 0x007FDA80 | std::_For_each<CThingCreatureBase**, CKeepOutOffSmearedOutLine> | 0x007FD580 | the template under its PDB name |
| 0x00C28120 | PKCHandleBasedMemoryPool::TestIfAreaIsGrowable | 0x00C28870 | the strong second body is gone. The home's parameter is `long`, as this caller already binds it |
| 0x00464ACE | std::vector<unsigned long>::_M_insert_overflow | 0x009D0630, 0x00A27030, 0x00ABCAF0, 0x00B91140 | stlport/fable_containers.h, out of line |
| 0x00B292B0 | std::vector<CEngineComponent*>::_M_insert_overflow | 0x00B2A010, 0x00B2AC80 | the same header |

Every row grades RELOCATION_MATCH (0x00C28120: MATCH), as at HEAD; the build proves each against its HEAD object (RENAME.tsv / LEAFEQ.tsv). Callees that take their PDB name on the way,
at the same retail address: 0x00655D04 (0x006463FF), 0x00A01B50 / 0x00A01B90 (0x00807B70), 0x007C2930 and 0x0097D6F0 (0x0096FCD0), 0x009B4030 (0x00ABCAF0), 0x00B59750 (0x00B2A010).

**Copies.** comdat_cmp of each caller's copy against the home row's HEAD object: IDENTICAL for 0x0040DCE0, 0x004CC340, 0x00655D04, 0x00669580, 0x00669D30, 0x007FDA80, 0x00464ACE, 0x00B292B0 and 0x009B4030 (`logs/PA.txt`).
0x0076D2F0 and 0x00C28120 are declared only. Every other pick-any copy that an edited row newly emits was checked against its home row's object: none has a strong home.

**Taken out before the gate.** GetSubDef<CAppearanceDef> 0x0042B0A2 with its eight callers. The home would go from strong to pick-any, and step 6b, run on its own, found five landed rows with their own body of it (0x0041E6D3, 0x004BFC50, 0x0077BEC0, 0x0077C160, 0x00861E60). It comes back as a kit of its own, with the name of 0x00834CD0.

**Table lines that stay.** 0x00807B70 no longer uses its `CBaseIntelligentPointer@N00807b70` aliases of GetPItem (0x00A01B50) and SetPItem (0x00A01B90), but their two reloc_bindings.tsv lines are kept: a comment of 0x0069C480 names the real
`CBaseIntelligentPointer::GetPItem` / `SetPItem`, and the builder's text search cannot tell that from the aliases. The build's LEFT lines were only these, so LEFT.tsv is empty.

**Home changes.** None.

**Pick-any debt (2 lines, PK_DEBT.tsv).** 0x0064A1AE and 0x00787E12 emit `CThing::HasTC` (home 0x004118C0) from engine/CThing.h as a frame-pointer copy that differs from the home. Nothing in either object reaches it, landed 0x005840A6
emits the IDENTICAL copy, and both rows carry the `// Pick-any:` note. The speed-mode opt-in for that member changes the leaf in both rows (298 v 301 and 278 v 279 bytes).

**Local models that stay (ruling of 2026-12-22: none new, none wider).** For these three rows the whole object was compared with HEAD's: only the container parts, the respelt calls and their unused helpers change; no new strong symbol and no new NEQ copy.
- 0x00B2A010: CEngine, CEngineComponent, CEnginePrimitiveRenderer. engine/CEngineComponent.h does not declare SetupEnableConsoleVariable (0x00B59760), and SetGlobalComponentPointer only under another row's opt-in.
- 0x00B91140: CEngineInternalPrimitiveOcclusionBase, CEngineOcclusionManager, CEnginePrimitiveManagerOcclusionBase, CEnginePrimitiveOcclusionInfo, CEnginePrimitiveOcclusionManager, CMatrix3x4. engine/CEnginePrimitiveOcclusionInfo.h
  has OcclusionTestHandles and TestFrame private and does not declare 0x00B900B0, 0x00B906C0, 0x00B90700, RenderBoundingBox or SetVisible 0x00B2FA40 (read from the header, not compiled).
- 0x00A27030: C3DAnimFileXLoader, C3DAnimationManager, C3DMeshFileXLoader, C3DQuadricBasedMeshOptimiser, CArray, CBankFile, CMeshBankStateBlock, CMeshDataBank, CResourceBank, CResourceList. The generated CMeshDataBank.h has the PDB
  build's offsets, which do not fit retail (row note). A port was not tried.
The full ports go to a later header kit. `logs/LOCAL_MODELS.tsv` lists, for all 18 rows, the local classes that are new, dropped or kept from HEAD; most callers keep some they had. 0x008D29C0, 0x009D0630, 0x00B2AC80 and 0x00C28870 also keep models they have at HEAD.

**One address, one name: 0x00B59750.** 0x00B2A010 was the only binder of `SetGlobalPointerAddress`. Ego_r.pdb and FableWin.pdb both name it `SetGlobalComponentPointer`, and its self row and siblings use that. Renamed in the row's local model.

**Names.** In Ego_r.pdb and FableWin.pdb: 0x00669D30, 0x0076D2F0, 0x0076D4F0, 0x007FDA80, 0x00655D04, 0x00B59750, 0x0097D6F0. In FableWin.pdb only (note: one PDB): 0x0040DCE0, 0x004CC340, 0x007C2930. The STLport members have no PDB name (the PDB builds use Dinkumware).
0x00C28120: descriptive (DESCRIPTIVE.tsv); libpk has no PDB, and the member and its `long` come from the engine twin in both PDBs.

**Not touched.** 0x007FD580 keeps its same-file body for 0x007FDB10 and 0x00787E12 its body for 0x00753E90, both as at HEAD.

**Tests.** Unchanged; all 18 run (`logs/kit_tests.log`).

**Moves.** EXPECTED_MOVES.tsv (11): 0x0040DCE0, 0x004CC340, 0x00655D04, 0x00669D30, 0x0076D2F0, 0x007FDA80, 0x009B4030 and 0x00B59750 split_fixable -> agree_pdb;
0x00464ACE and 0x00B292B0 split_unknown -> agree_std; 0x00C28120 split_unknown -> agree_descriptive.

**Left.** 0 lines.

## Landing
- Queue subject: `land: 17 callers use the shared IS_THING_ALIVE, CTCEnemy, CSpecialEffectsDef and STLport vector bodies instead of their own strong copies, 18 rows, 11 tracker moves`
- Body: `Link-first group 2 (account B, B7): the callers defined strong stand-ins for eight landed rows, or called them by made-up names. They now use the shared headers under the PDB names; every leaf is unchanged. 0x00C28120 takes the long parameter its caller binds; two rows book an unreached HasTC copy as debt. No header edit.`
