# CXD_C10_GameAndEngineCalls_1

Base: 4618c31bf292db07ada05cb9b42234f0198e1d81

## Scope

Ten proposed names for shared class declarations, inherited functions and container specializations. The branch pending check covers the proposals and their recorded binders. All ten spellings demangle. No source edits or landing claims. Seven other records remain open in LEFT.tsv.

## Coordination

Check rows 009b0ac0, 009b9490, 009d5970, 00a55400 and 00bac990 with their other owners before editing. P2 caller 00ac41d0 is outside this submission. Retain the original catalog and proof history when updating the callers and their tests.

- Update the targeting caller at 00899e10 together with 008abc90. The creature-only targeting operation uses CTCTargetingPlayer. The borrowed CTCTargetingBase name in the caller is unconfirmed. At 009cbf60 use the inherited CBankFile::ReadData, including the protected const function type.
- Coordinate the deleting thunk at 00a55400 with the 00a555c0 home. The secondary this adjustment does not make a second home. The spelling is a compiler probe for the secondary base, not a claim that a reconstructed class has been built.
- The two distinct list cleanups currently share an unrelated SortTreeRecursively symbol. Cover 00a61b10 and 00af5900 as well as the cleanup rows, and recheck every remaining owner of the original name. Use the 00a61db0 and 00af6c40 construction paths to check the element types.
- The STLport names use a VC7.1 probe against the retail headers. The list destructor paths release the sentinel. The repeated sprite resize takes a reference to a pointer, despite the integer stand-in in the caller.

## Evidence

- 008abc90  The debug SetPlayerCreatureOnlyTarget at 02a7ee50 gets CTCTargetingPlayer at 02a7ef8c then calls SetPTargetOnlyThing at 02a7ef9f, resolving to 02a7f010. The same retail caller 00899e10 reaches 008abc90 at 00899e81. Both bodies copy one intelligent pointer.

- 009b9490  009b0ac0 AddDefClass sorts the 24-byte unsigned long CRC and CDefinitionManager::CDefClassInfo pairs in the class vector map. Shared definition header and CKeyPairCompareLess comparator. VC7.1 /Gr sort probe.

- 009cbf60  Ego_r 00b19c50 and FableWin 02f99080. SetupRead at 009d59ad passes file offset, destination and byte count. CBankFile::BankFile at +7c explains calls to file slots 5 and 3. The dialog catalog entry is unrelated.

- 009fc4a0  Ego_r 00b6c460 and FableWin 03176e70. CResourceList pointers at +8, +c and +10 implement move to the end. 00a69850 calls it from the texture pool.

- 00a2adc0  GetAnimation at 00a26c60 uses the map at data +1c and the mesh key at +e8. C3DAnimationInfo.h TAnimationMap is keyed by unsigned long and holds CCountedPointer<C3DAnimation2>. VC7.1 nonconst find probe on the shared STLport tree.

- 00a55400  The secondary entry 0129d534 subtracts 44 and jumps to the proven C3DAnimation2 scalar deleting destructor 00a555c0. The primary vtable is 0129d548. VC7.1 multiple-inheritance probe emits the vector deleting adjustor spelling at that displacement.

- 00a61d20  CBusyResourceManager destructor 00a61b10 calls this twice at 00a61b1b and 00a61b23. Its header declares both lists of nested CPendingQuery. The function releases the ring and its sentinel. VC7.1 list probe.

- 00a8d9f0  Ego_r 00bf9e80 and FableWin 03368140. At 00a8c29d the new eight-byte CScopedMemoryHandle has a null pool and handle -1. The control block records 00a8d7c0, the typed DeleteData that frees the handle through 00a02b30. The prior C3DBone2 inference relied on the caller alone. FableWin 03368df0 instead belongs at 00a8d400, which stores 00a8cb70.

- 00af6770  CParticleSystem destructor at 00af5900 calls the decal list destructor at 00af5929. CParticleSystem.h declares list<CDecal*> in NParticleEngine. The particle list counterpart is 00af6710. VC7.1 list probe.

- 00bac990  FrameEnd 00bac320 resizes the sort list at +80. CEnginePrimitiveManagerRepeatedZSprites.h gives CArray<CEngineInternalPrimitiveRepeatedZSprite*> at that offset, so the element is a sprite pointer. VC7.1 shared STLport const reference resize probe.
