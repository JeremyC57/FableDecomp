# B_PSYSNOACTIVE_2: CParticleSystem::GetNoActiveParticles / GetNoActiveDecals take their PDB spellings, and the emitter's GetNoParticles / GetNoDecals bind them through the shared header (group-1 collision and two unresolved bindings cleared)

**Replaces B1's B_PSYSNOACTIVE_1**, which A sent back because its two binders kept a row-local CParticleSystem model. In this kit both binders
use the shared engine/CParticleSystem.h. The kit adds no row-local class model.

Account B link-first hand kit (group 1, collisions). Producer B2b resends B1's kit. Built with `respell_batch.py prep / build --headers`
(hand row edits; `logs/B_PSYSNOACTIVE_2.tsv`, `logs/edits.patch`). Built at c22d5a243a. Gated at a97afc01b5: `KIT_B_PSYSNOACTIVE_2_GATES_PASS` (`logs/land_check.log`).

**Rows (2, on B_LIST).**
- 0x00AF3F30 is now `?GetNoActiveParticles@CParticleSystem@NParticleEngine@@QBEJXZ`. It was `?CParticleSystem_GetNoActiveDecals@@YIJPAUCParticleSystem@@@Z`.
- 0x00AF3F70 is now `?GetNoActiveDecals@CParticleSystem@NParticleEngine@@QBEJXZ`. It had the same old spelling.

Both rows defined the stand-in `?CParticleSystem_GetNoActiveDecals@@YIJPAUCParticleSystem@@@Z` strongly: a __fastcall free function on a
padded struct, so this was a group-1 collision (LNK2005). Each row is now the member on the shared header, with the
FABLE_RETAIL_CPARTICLESYSTEM_UPDATE types of the landed 0x00AF5430 row. The body walks Components (a CVectorMap of
pair<EPSCType, CComponentInstance>). For each Enabled instance it adds Component->GetParticleCount() or GetDecalCount() (CPSCBase vtable
+0x68 / +0x6C). It returns NoActiveParticles or NoActiveDecals plus that sum. Both rows grade MATCH. The row sources are B1's, unchanged.

**Which is which.** The callers decide. CParticleEmitter::GetNoParticles calls 0x00AF3F30, and GetNoDecals calls 0x00AF3F70. The bodies
return the PDB members NoActiveParticles (+0x48) and NoActiveDecals (+0x4C).

**Binding rows (in band, not on B_LIST).** 0x00AEDCA0 (CParticleEmitter::GetNoParticles) and 0x00AEDCD0 (GetNoDecals) bound
`?GetNoActiveParticles@CParticleSystem@@QAEJXZ` / `?GetNoActiveDecals@CParticleSystem@@QAEJXZ`. No row defines those spellings, so both
bindings were unresolved.
- Each binder's local CParticleSystem model is gone. The binders now include engine/CParticleSystem.h with the self rows' opt-ins plus
  FABLE_RETAIL_CPARTICLESYSTEM_GETNOACTIVE.
- The Enabled test is the header's inline `IsEnabled()` (`?IsEnabled@CParticleSystem@NParticleEngine@@QBE_NXZ`, +0x50 bit 1).
- Each binder now binds the PDB spelling. Selves and leaves are unchanged (LEAFEQ), and both rows stay RELOCATION_MATCH as at HEAD, with
  0 pk_all NEQ lines.
- The header's unreferenced IsEnabled COMDAT appears as a NOADDR pick-any line, as it does in the landed CParticleEmitter::ReadBinary
  row 0x00AEFAA0.
- The local emitter, CCountedPointer and vector structs predate this kit. engine/CParticleEmitter.h keeps ParticleSystems opaque, so
  they stay.

**Headers.** One guarded, default-off, add-only opt-in. In engine/CParticleSystem.h, FABLE_RETAIL_CPARTICLESYSTEM_GETNOACTIVE declares
the two public const members (Ego_r.pdb + FableWin.pdb). It adds declarations only and no layout change. Only the four kit rows turn
it on.

**Link items cleared (2).**
- Group 1 collision: `?CParticleSystem_GetNoActiveDecals@@YIJPAUCParticleSystem@@@Z` loses both selves.
- Unresolved bindings: 0x00AEDCA0 -> 0x00AF3F30 and 0x00AEDCD0 -> 0x00AF3F70 now bind the defined PDB spellings.

**Moves (2, expected).** 00af3f30 and 00af3f70 move split_unknown -> split_fixable. Two more callers keep the rows split:
- 0x00AED1B0 / 0x00AED220 are HasAllocatedParticles / HasAllocatedDecals, landed under the stand-in self
  `?CParticleEmitter_HasAllocatedDecals@@YI_NPAUCParticleEmitter@@@Z`.
- They still bind `?GetDecalCount@CDecalThing@@QAIHXZ` / `?GetCount@CDecalGroup@@QBEHXZ` at these addresses.
- Fixing that needs their own self respell onto the shared emitter header, which is left for a follow-on kit.

**Home changes:** none. **Left:** 0 lines. **Ownership:** account B link-first (B_LIST group 1). B1's kit is resent by B2b.

## Landing
- Queue subject: `land: CParticleSystem::GetNoActiveParticles / GetNoActiveDecals take their PDB spellings, and the emitter's GetNoParticles / GetNoDecals bind them through the shared header, 2 rows, 2 tracker moves (B kit B_PSYSNOACTIVE_2, replaces B_PSYSNOACTIVE_1)`
- Body: `CParticleSystem's two active-count members take their PDB spellings on the shared header instead of one stand-in free function defined at both addresses, and the emitter's GetNoParticles / GetNoDecals bind them through engine/CParticleSystem.h instead of spellings no row defined. Built at c22d5a243a: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
