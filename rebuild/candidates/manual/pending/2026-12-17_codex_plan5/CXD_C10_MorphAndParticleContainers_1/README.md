# CXD_C10_MorphAndParticleContainers_1

Base: 33016ed00552d43dd5f6f190f26f7c63841f03ee

## Scope and coordination

Eight Codex proposals only. No source, header or oracle edits. P1 controls 004e8997, 004e959d and 0074de50. Coordinate those three callers and the 004e8212 clear helper before applying. No verified tracker moves are claimed.

## Evidence

The P2 lead for 004e95f5 agrees with FableWin 01c0c0eb. Its caller 004e959d writes two const CDefString arrays at 004e95e1 and 004e95eb. The nonconst overload 019c6b65 has a different signature. The apparent pointer to 004e740f at 004b781d is the displacement of a call to 0099ec30. Slot 19 of the CHeroMorphDef vtable at 01242bcc jumps through 004e6f06 to the assignment. Retail STLport keeps the release helper out of line. The debug CArray assignments identify the element types.

- 004e29ba  CParticleAttacherDef::Copy at 004e299b calls this assignment at 004e29b0 on ParticlesToAttach at +28. CParticleAttacherDef.h and the 16-byte element stride give the exact vector. FableWin 01bc4c68.

- 004e2aec  004e29ba frees the old ParticlesToAttach buffer on reallocation at 004e29ff. FableWin 01bc4c68 fixes its vector type. VC7.1 STLport probe.

- 004e70c1  CHeroMorphDef assignment 004e6f0b copies TextureMorphs at +28 through 004e6f74. Its reallocation calls here at 004e6fc5. FableWin 01b96d10 confirms the pair. VC7.1 STLport probe.

- 004e726b  CHeroMorphDef assignment 004e6f0b copies +48 and +58 through 004e711e. This frees the old allocation at 004e716f. FableWin 01b96d4e confirms the pair for both 40-byte elements. VC7.1 STLport probe.

- 004e740f  CHeroMorphDef assignment 004e6f0b copies +38 via 004e72c8, calling here at 004e7319. FableWin 01b96d2f confirms unsigned long and CSkeletalMorphs::CEntry. VC7.1 STLport probe.

- 004e89c5  CreatureFamilies in 0074b900 reaches Transfer<CDefIndex> at 0074de50. Its binary save branch calls this function at 0074de83. The vector elements are four bytes. FableWin 01c08703.

- 004e95f5  symbol map P2: ref,fwe

- 004eb98f  CObjectAugmentationsDef destructor 004ecafd calls at 004ecb3a on +30 AugmentationParticles. Target 004e8212 clears the same specialization for 004ec8c2. FableWin 01ba5019 names its destructor. VC7.1 STLport probe.
