# B_PEMITTER_1: CParticleEmitter::GetNoParticles 0x00AEDCA0 and GetNoDecals 0x00AEDCD0 take their PDB spellings on engine/CParticleEmitter.h, and their two CPSCUpdateNormal callers move off row-local models

Account B link-first kit (B2, group 2: wrong binding). Built after B_PSYSNOACTIVE_2 landed (688cc2f8a8). Built with `respell_batch.py prep / build --headers`
(hand row edits; `logs/B_PEMITTER_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at ff0cbbac5e. Gated at 113115990b.
**REVIEW** (header edit, add-only; binder ports of row-local class models).

**Problem.** 0x00AEDCA0 / 0x00AEDCD0 were spelt `?GetNoParticles@CParticleEmitter@@QAEJXZ` / `?GetNoDecals@CParticleEmitter@@QAEJXZ` over a row-local
global CParticleEmitter model, while both PDB sets (Ego_r 0x00AB3940 / 0x00AB3970, FableWin 0x02F0DF00 / 0x02F0E020) and the landed callers
CParticleEmitter::StartFrame 0x00AEEBA0 / CParticleEmitterManager::DumpInfo 0x00AEAC90 spell `?GetNoParticles@CParticleEmitter@NParticleEngine@@QBEJXZ` /
`?GetNoDecals@CParticleEmitter@NParticleEngine@@QBEJXZ` (group 2 split_fixable). The old spellings were also bound by CPSCUpdateNormal::GetParticleCount
0x00B0C830 and GetDecalCount 0x00B0C8A0 (row-local CParticleEmitter / CIntelligentPointer / list / CPSCUpdateNormal models), which come along.

**Rows (4, all in band).**
- 0x00AEDCA0 / 0x00AEDCD0 self respells: member definitions on engine/CParticleEmitter.h (Ego_r layout, `ParticleSystems` vector<CCountedPointer<CParticleSystem> >
  +0x08; the opt-in set of StartFrame 0x00AEEBA0) + engine/CParticleSystem.h (IsEnabled, GetNoActiveParticles / GetNoActiveDecals under the landed
  FABLE_RETAIL_CPARTICLESYSTEM_GETNOACTIVE). RELOCATION_MATCH each, catalog flags, LEAFEQ.
- 0x00B0C830 / 0x00B0C8A0 binder ports (spellings unchanged, both PDB names): engine/CPSCUpdateNormal.h (`DecalEmitterList`
  std::list<CIntelligentPointer<CParticleEmitter> > +0x9c) + engine/CParticleEmitter.h (inline IsDead / IsInitialised bit tests under the existing
  FABLE_RETAIL_CPARTICLEEMITTER_KILL / _EMITTER_MANAGER_PREPARE_PASS32 opt-ins) + engine/CIntelligentPointer.h. RELOCATION_MATCH each, LEAFEQ through
  the HAND callee pairs (old global spelling -> NParticleEngine spelling, targets 0x00AEDCA0 / 0x00AEDCD0).
- No row-local class model is left in the four rows. Behaviour tests are self-contained copies of the old shapes and are left unchanged.

**Header (add-only).** engine/CPSCUpdateNormal.h, new guarded default-off opt-in FABLE_RETAIL_CPSCUPDATENORMAL_GETCOUNTS: declarations
`virtual long GetParticleCount();` / `virtual long GetDecalCount();` (Ego_r + FableWin ?GetParticleCount@CPSCUpdateNormal@NParticleEngine@@UAEJXZ /
?GetDecalCount@..., overrides of the CPSCBase virtuals already declared there: same slots, no layout or vtable change). Placed in the first
(FABLE_RETAIL containers) branch only. Includers: gate 4b runs on them.

**Names.** All four target spellings are in egor_pdb_names and fablewin_pdb_names (grep -F): proven, no descriptive line, no ORACLE_EDITS.
TABLE_CHANGES deletes the two old global spellings (every binder respelt: the selves and 0x00B0C830 / 0x00B0C8A0). RESIDUAL_OK: the text
census hits in CParticleSystem::GetNoActiveParticles / GetNoActiveDecals 0x00AF3F30 / 0x00AF3F70 (comments) bind nothing (object census).
Census cache entries for 0x00AEDCA0 / 0x00AEDCD0 / 0x00AF3F30 / 0x00AF3F70 at HEAD were refreshed with census/drv.py before the build.

**Link items cleared (group 2 wrong binding).** 0x00AEDCA0, 0x00AEDCD0.

**Home changes.** None.

**Rows touched that are in band, not on B_LIST / out of band.** 0x00B0C830, 0x00B0C8A0 (binders, in band). Nothing out of band. No row in a pause file.

**Moves.** EXPECTED_MOVES.tsv: 0x00AEDCA0, 0x00AEDCD0 split_fixable -> agree_pdb.

**Left.** 0 lines.

## Landing
- Queue subject: `land: CParticleEmitter::GetNoParticles / GetNoDecals 0x00AEDCA0 / 0x00AEDCD0 take their PDB spellings on the shared emitter header, and the two CPSCUpdateNormal counters that called them move off row-local models, 4 rows, 2 tracker moves`
- Body: `Link-first group 2 (account B, B2; after B_PSYSNOACTIVE_2): the two emitter counters were spelt over a row-local global CParticleEmitter, splitting them from their PDB spellings that StartFrame and DumpInfo bind. They are now member definitions on CParticleEmitter.h + CParticleSystem.h, and CPSCUpdateNormal::GetParticleCount / GetDecalCount 0x00B0C830 / 0x00B0C8A0 are ported onto CPSCUpdateNormal.h (new add-only opt-in declaring the two overrides) + CIntelligentPointer.h. All RELOCATION_MATCH, LEAFEQ, catalog flags. Built at ff0cbbac5e.`
