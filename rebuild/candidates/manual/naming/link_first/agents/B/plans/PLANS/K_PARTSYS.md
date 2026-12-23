# K_PARTSYS the particle systems of an emitter: READY, 6 rows; graded and tested 2026-12-23 (SR29)

CParticleEmitter::AddParticleSystem and the vector of CCountedPointer<CParticleSystem> behind it. The rows used the gui class CGuiVarTransferBase as element; retail's body adds a particle system. One header opt-in. Lands after B_ATEXIT_1 (00aeefe0, the other caller, is in it).

- **00aeef40** = `NParticleEngine::CParticleEmitter::AddParticleSystem(CParticleSystem*)` (PDB). Callers 00aef1f0 DatabaseSerialise and 00aefaa0 ReadBinary use the shared header with the opt-in FABLE_RETAIL_CPARTICLEEMITTER_ADDPARTICLESYSTEM.
- **00af0fa0** `_M_insert_overflow`, **00af0a60** `__uninitialized_copy`, **00af0aa0** `__uninitialized_fill_n` over `CCountedPointer<NParticleEngine::CParticleSystem>`: instances of the shared containers header.
- **00af0710** DeleteData and **00af0d80** `__destroy_aux` get one name through these rows; their own rows do not change.

Copies: 00af0ef0 holds a copy of 00af0a60, EQUAL. No used differing copy.
Local model: 00af0a60 keeps its own `__false_type` tag (REVIEW line of lmpre.sh, accepted there: the shared one is in fable_containers.h, which the row does not include).
Closes by OPEN.tsv: 00af0710 00af0a60 00af0d80 00af0fa0; with B_ATEXIT_1 landed also 00aeef40.
To claim: 00af0aa0 (no line). The other five are B's.

Rows (6):

- 00aeef40 `<plans>/src4/00aeef40.cpp`: RELOCATION_MATCH; test PASS (new text src4t/); new self ?AddParticleSystem@CParticleEmitter@NParticleEngine@@QAEXPAVCParticleSystem@2@@Z
- 00af0fa0 `<plans>/src4/00af0fa0.cpp`: RELOCATION_MATCH; test PASS (new text src4t/); new self ?_M_insert_overflow@?$vector@V?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@V?$allocator@V?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@ABV3@ABU__false_type@2@I_N@Z
- 00af0a60 `<plans>/src4/00af0a60.cpp`: MATCH; test PASS; new self ??$__uninitialized_copy@PAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@PAV1@@std@@YIPAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@PAV1@00ABU__false_type@0@@Z
- 00af0aa0 `<plans>/src4/00af0aa0.cpp`: MATCH; test PASS; new self ??$__uninitialized_fill_n@PAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@IV1@@std@@YIPAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@PAV1@IABV1@ABU__false_type@0@@Z
- 00aef1f0 `<plans>/src4/00aef1f0.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00aefaa0 `<plans>/src4/00aefaa0.cpp`: RELOCATION_MATCH; test PASS; self stays

Names that become equal to the original (4): 00af0710 00af0a60 00af0d80 00af0fa0.

Lines table: `<plans>/K_PARTSYS_lines.tsv` (6 self, 6 source, 6 test, 5 call, 1 stays_open, 4 move). lmpre.sh: 1 new models, OK. closes.py: no name that is right today becomes split.

Header patch: `<lane>/K_PARTSYS.diff`

```diff
--- a/rebuild/include/engine/CParticleEmitter.h
+++ b/rebuild/include/engine/CParticleEmitter.h
@@ -118,6 +118,10 @@
  bool HasAllocatedDecals();                                            // 0x00AED220
 #endif
  void DatabaseSerialise(CPersistContext&,const CEmitterDatabaseSerialiseInfo&);
+#ifdef FABLE_RETAIL_CPARTICLEEMITTER_ADDPARTICLESYSTEM
+ // Opt-in (row 0x00AEEF40): Ego_r.pdb / FableWin.pdb ?AddParticleSystem@CParticleEmitter@NParticleEngine@@QAEXPAVCParticleSystem@2@@Z.
+ void AddParticleSystem(CParticleSystem* system);                      // 0x00AEEF40
+#endif
 #ifdef FABLE_RETAIL_CPARTICLEEMITTER_SHOULDSPAWN
  // Opt-in (rows 0x00AEB600 / 0x00AEB6D0): PDB ?ShouldSpawn@CParticleEmitter@NParticleEngine@@QBE_NABVC3DVector@@@Z. Declaration only.
  bool ShouldSpawn(const C3DVector& position) const;                    // 0x00AECF90
```
