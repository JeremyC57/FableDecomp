# CXD_D13_CoopSpirit_1

Base: 48e4c0771ecf15f3ddc9fa3602aafd1fa610593f. Nine decision proposals, all free and checked against 173 ledger lines with all nine prospective owners. No staged source, header claim or verified movement.

## Translation unit evidence

In Ego_r release tc_coop_spirit.obj, ordinals 3–9 occupy 00677170–006771e4. Subtract 0x7710 from each entry point to get the seven retail starts 0066fa60–0066fad0. The sequence has five 7-byte float getters, one 17-byte frame conversion and one 5-byte predicate. The offset also predicts the six known consecutive methods ApplyMovementVector through GetSpiritDef, and then UpdateHealth at 0066fb50. The latter is four bytes longer in retail. FableWin independently confirms each private method signature. See `ghidra_out/egor_obj_functions.tsv` and `ghidra_out/fablewin_pdb_names.tsv` at the addresses in DECISIONS.tsv.

The ninth name at 0066c1e0 is a separate inference. The CThing specialization already has a home at 004cc340. The active pointer type beside this instantiation is CThingSoundEmitter, the PAttachedEmitter field of CTCSoundPlayer at +12 per Ego_r. FableWin debug tc_sound_player.obj emits that type's pointer constructor, Get and assignment at ordinals 41–43. The retail procedure has no direct call or embedded address reference in the image, so the type is less certain than the predicate body.

## Application boundary

CTCCoopSpirit belongs to lane C and CTCSoundPlayer to lane B in OWNER_UNITS.tsv. Coordinate the eight member ports through engine/CTCCoopSpirit.h, which already provides GetMaxVelocity in its retail branch. For 0066fab0 use the PDB long result even though the old row models the conversion as __int64. Verify the generated conversion and caller ABI. The existing 0066c1e0 row has a nonconst CThing pointer reference, while the proposed template takes a const reference to the CThingSoundEmitter intelligent pointer. Keep this proposed specialization separate from the proven PDB methods.

## Additional address references

- 0066fa70  `?GetAccelerationFactor@CTCCoopSpirit@@ABEMXZ`  
  pdb. Ego_r tc_coop_spirit.obj #4 at 00677180 and FableWin 020d5760. The second 7-byte getter returns 0.5f. Both PDB sequences place the acceleration getter between maximum velocity and height.
- 0066fa80  `?GetHeightOffset@CTCCoopSpirit@@ABEMXZ`  
  pdb. Ego_r tc_coop_spirit.obj #5 at 00677190 and FableWin 020d5780. The third 7-byte getter returns 0.2f. GetFocalPos at 0066ffd0 adds the same float at 012305a0 to the vertical coordinate.
- 0066fa90  `?GetParticleHeightOffset@CTCCoopSpirit@@ABEMXZ`  
  pdb. Ego_r tc_coop_spirit.obj #6 at 006771a0 and FableWin 020d57a0. The fourth 7-byte getter returns 1.1f. AddAppearanceParticle at 00670560 passes this height to AttachToThing.
- 0066faa0  `?GetAttractToMasterDistance@CTCCoopSpirit@@ABEMXZ`  
  pdb. Ego_r tc_coop_spirit.obj #7 at 006771b0 and FableWin 020d57c0. The fifth 7-byte getter returns 1.5f. Both PDB sequences place the attraction distance last before the frame conversion.
