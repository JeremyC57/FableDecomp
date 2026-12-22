# OWNNAMES_DELDTOR_1: deleting destructors that sit on a root class's name, and the units that put a wrong entry into those class tables (blocks 19)

Written for HEAD 5af3fec296. No older sheet covers these rows (00be6090 is listed in PLACEMENT_2 as a definer without an edit). 23 edited rows (two optional),
six shared headers get an add-only opt-in and three are new (header.patch). Nothing was compiled. The order below is by blocks; each group stands alone.

## 1. CBaseClass (home 004371f0, right; 7 edits)
Table 01231710 is CBaseClass (type information). Seven script rows derive their local CScriptThing from a stand-in CBase / CBaseClassNative and so emit the table under that name; ??_GCBase is
also emitted by other rows for other tables. The drafts include engine/CBaseClass.h, as the landed 00ce11b0 and 00cf0d20 do. Nothing else changes in them.
## 2. Movable resources (home 009d5110, right; 4 edits)
- 00bdf720 is slot 0 of 012a7db0, CLocalDetailPrimitiveBase: ??_G in FableWin.pdb, ??_E in Ego_d.pdb. Form of the landed 00be8d90.
- 00bdfd80 is the only unit that puts v000 into the table 0129b860. 009d61f0 calls its second base CThreadedFileRequest; Ego_r.pdb and the landed 009d5d30 say CMovableResource.
- 00be6090 is ~CLandscapeBackgroundPatch (both PDBs; its caller 00be8e60 binds that name). The draft drops the namespace Native for the shared classes; the body is unchanged.
## 3. Hit locations (home 0067f570; 4 edits)
Slots 0 of 0125b97c, 0125b9fc, 0125ba4c, 0125b9b0: CPhysicalPrimitiveBase / Sphere / Cylinder / Mesh of namespace NHitLocations, each name in a PDB. The type records say: the base's destructor is
written, the other three are compiler-generated.
## 4. Combat ability data (home 0044c45e, right; 2 edits)
0044c3ee and 00739760 are the constructors both PDBs name; their callers 0044c4ab and 007355f0 bind those names already. The shared headers exist.
## 5. Particle environment (homes 00415d10, 00419300; 3 edits)
Slots 0 of 0122ed10 (NParticleEngine::CAEnvironmentInteraction) and 0122ed8c (CParticleEnvironmentInteraction). 004174f1 builds the second and has a made-up virtual in slot 0 of both tables.
## 6. Reaction match (home 00677520, right; 1 edit, 2 optional)
0067c2f0 puts GetMatchType into slot 0 of 0125b6d0. 0067c330 and 0067c350 are the deleting destructor and the destructor of the same class (0067c350 is called only by 0067c330) and come out of the same
unit; take them if their copies in the object of 0067c2f0 have retail's bytes, otherwise drop both lines.

## Deleting destructors: the three facts (A's standing permission of 14:51)
Every row below has ONE 4-byte reference in the exe (the slot named) and no call or jump to it (whole file scanned). The drafts are units of their own; an include row (Option S, line in OPTION_S.tsv,
row listed in the README) is the permitted alternative when the parent's object emits the retail bytes. The parent is a candidate read from the source: check its copy with comdat_cmp first.
| row | only reference | destructor it runs | name in | candidate parent |
|---|---|---|---|---|
| 00bdf720 | slot 0 of 012a7db0 | own one expanded, ends in the store of 0129b860 (CMovableResource) | FableWin, Ego_d | none good (local models only): own unit |
| 0067f570 | slot 0 of 0125b97c | 0067f560 expanded | FableWin, Ego_d | 0067f560 |
| 0067f710 / 0067f770 / 0067f7b0 | slot 0 of 0125b9fc / 0125ba4c / 0125b9b0 | base destructor expanded, store of 0125b97c | FableWin, Ego_d | 0067fdb0 / 0067fdd0 / 0067f790 (Alloc), or 0067f9b0 |
| 00415d10 | slot 0 of 0122ed10 | own one expanded | FableWin, Ego_d | none good: own unit |
| 00419300 | slot 0 of 0122ed8c | base destructor expanded, store of 0122ed10 | FableWin, Ego_d | 004174f1 as edited here |
| 0067c330 | slot 0 of 0125b7c4 | calls 0067c350 | FableWin, Ego_d | 0067c2f0 as edited here, or 00678760 |

## Settled: do not decide again
- Size form or speed form of a deleting destructor follows the place of the class header, as in the landed 007355f0: above or under `#pragma optimize("s", on)`. 00739760 needs the 29-byte copy of
  ??_GCCombatAbilityData and 004174f1 the 31-byte copy of ??_GCParticleEnvironmentInteraction: the includes stand accordingly. No unit ends in a size setting.
- 0067c2f0 needs the constructor out of line in a unit that only builds one: the new noinline opt-in. The landed 00678760 does not use it and stays as it is.
- 009d61f0: keep CBaseClassNonCopyable as first base (the shared CThreadedFileCallback has a written destructor and would add a vftable store); its table name for that base is a private stand-in.
- 00be6090: if the shared CEngineWaterBackgroundSubPatch changes the `delete WaterSubPatch` bytes, declare a class of that name with the virtual destructor in the file; the other edits stay.
- 00be6090 and 00be5e50 both derive from the shared patch class: the new VIRTUALS opt-in and the older RTTI_DECLS opt-in must not be set together (both declare CanRelocateData).
- CParticleEnvironmentInteraction is byte-packed with three written pad bytes: CameraPos stands at +0x15 and the size is 0x24 (both PDBs; retail allocates 0x24).
- 0044c47b, 00452b4d, 00453de0 bind private stand-ins of 0044c3ee: alias, leave.

## Side findings, not in this sheet
- 00453de0 emits ??_7CCombatAbilityBlockingData@@6B@ with a made-up slot 0 and binds the set constructor of 00453572 under a stand-in; after this kit 00739760 emits the right table under the same name:
  00453de0 then holds the differing copy. The repair is the shared header there too (constructor ??0CCombatAbilityBlockingData@@QAE@W4ECombatAbilityInterfaceType@@W4EWeaponClass@@@Z).
- 00a2f190 00b8da80 00bb99a0 00bc2280 00bf73a0 00bf8d10 put `v00` into slot 0 of CMovableResource's table: the same edit as 00bdfd80.

## Order
Group by group; group 1 is a plain respell. header.patch touches no header of another sheet of this researcher. Claim every edited row that rows.tsv marks as unclaimed.

STATUS: READY TO TRY (23 drafts must be compiled). Weakest: 00be6090 (class model replaced) and 0067c2f0 (constructor kept out of line).
