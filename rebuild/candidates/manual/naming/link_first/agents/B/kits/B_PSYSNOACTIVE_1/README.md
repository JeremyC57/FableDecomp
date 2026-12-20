# B_PSYSNOACTIVE_1: CParticleSystem::GetNoActiveParticles / GetNoActiveDecals take their PDB spellings, and the emitter's GetNoParticles / GetNoDecals bind them (group-1 collision and two unresolved bindings cleared)

B1 (account B) link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_PSYSNOACTIVE_1.tsv`, `logs/edits.patch`). Built at 74ca15ec99. Gated at 74ca15ec99: `KIT_B_PSYSNOACTIVE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00AF3F30 `?GetNoActiveParticles@CParticleSystem@NParticleEngine@@QBEJXZ` (was `?CParticleSystem_GetNoActiveDecals@@YIJPAUCParticleSystem@@@Z`), 0x00AF3F70 `?GetNoActiveDecals@CParticleSystem@NParticleEngine@@QBEJXZ` (was `?CParticleSystem_GetNoActiveDecals@@YIJPAUCParticleSystem@@@Z`).

**Headers.** One guarded, default-off, add-only opt-in: engine/CParticleSystem.h FABLE_RETAIL_CPARTICLESYSTEM_GETNOACTIVE declares the two public const members (Ego_r.pdb + FableWin.pdb). Declarations only; no layout change; no includer outside the kit turns it on.

**Rows.** 0x00AF3F30 and 0x00AF3F70 both defined the stand-in ?CParticleSystem_GetNoActiveDecals@@YIJPAUCParticleSystem@@@Z strongly (a __fastcall free function on a padded struct; group-1 collision, LNK2005). Each is now the member on the shared header (engine/CParticleSystem.h with the FABLE_RETAIL_CPARTICLESYSTEM_UPDATE types of the landed 0x00AF5430 row): it walks Components (CVectorMap of pair<EPSCType, CComponentInstance>), adds Component->GetParticleCount() / GetDecalCount() (CPSCBase vtable +0x68 / +0x6C) for each Enabled instance, and returns NoActiveParticles / NoActiveDecals plus the sum. Retail's two induction pointers (the entry and its CComponentInstance) come from the `const CComponentInstance& instance = it->second;` reference. Both grade MATCH.
**Which is which.** The callers decide: CParticleEmitter::GetNoParticles calls 0x00AF3F30, GetNoDecals calls 0x00AF3F70, and the bodies return the PDB members NoActiveParticles (+0x48) and NoActiveDecals (+0x4C).
**Out-of-band rows (binding fixes).** 0x00AEDCA0 (CParticleEmitter::GetNoParticles) and 0x00AEDCD0 (GetNoDecals) are not on B_LIST: they bound ?GetNoActiveParticles@CParticleSystem@@QAEJXZ / ?GetNoActiveDecals@CParticleSystem@@QAEJXZ, which no row defines (unresolved). Their local CParticleSystem model now sits in namespace NParticleEngine with the const member declared, so each binds the PDB spelling. Selves and leaves unchanged (LEAFEQ; RELOCATION_MATCH as at HEAD).
**Tracker moves split_unknown -> split_fixable (expected).** Two more callers, 0x00AED1B0 / 0x00AED220 (the emitter's HasAllocatedParticles / HasAllocatedDecals bodies, landed under the stand-in self ?CParticleEmitter_HasAllocatedDecals@@YI_NPAUCParticleEmitter@@@Z with a local global CParticleEmitter that clashes with engine/CParticleEmitter.h), still bind ?GetDecalCount@CDecalThing@@QAIHXZ / ?GetCount@CDecalGroup@@QBEHXZ at these addresses, so the tracker reads the rows split. Their binding fix needs those rows moved to the shared emitter header (their own self respell), left for a group-2 / follow-on kit; sources of the binding-only attempt are not in this kit.
**Home changes:** none. **Out of band:** 0x00AEDCA0 / 0x00AEDCD0, for the bindings only.
**Ownership.** Account B link-first (B_LIST group 1), producer B1.

**Link items cleared (2).** group 1 collision cleared: ?CParticleSystem_GetNoActiveDecals@@YIJPAUCParticleSystem@@@Z loses both selves (0x00AF3F30, 0x00AF3F70). Unresolved cleared: ?GetNoActiveParticles@CParticleSystem@@QAEJXZ (0x00AEDCA0 -> 0x00AF3F30) and ?GetNoActiveDecals@CParticleSystem@@QAEJXZ (0x00AEDCD0 -> 0x00AF3F70) now bind the defined PDB spellings.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00af3f30 split_unknown -> split_fixable; 00af3f70 split_unknown -> split_fixable.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CParticleSystem::GetNoActiveParticles / GetNoActiveDecals take their PDB spellings, and the emitter's GetNoParticles / GetNoDecals bind them (group-1 collision and two unresolved bindings cleared), 2 rows, 2 tracker moves (B1 kit B_PSYSNOACTIVE_1)`
- Body: `CParticleSystem's two active-count members take their PDB spellings on the shared header instead of one stand-in free function defined at both addresses, and the emitter's GetNoParticles / GetNoDecals bind them instead of spellings no row defined. Built at 74ca15ec99: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
