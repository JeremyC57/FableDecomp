# CXD_C10_GameCallers_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

## Scope

Nineteen naming decisions for game functions whose callers and definitions need coordination. Twelve names are from the branch symbol map. The seven others use direct PDB, RTTI or typed template evidence. The pending spelling and binder check covered all 19 proposals and their recorded caller rows. llvm-undname decoded all 19. This handback contains no edits and makes no claim of a successful build. Address 00a7d9c0 stays open.

## Producer coordination

- P3 owns caller 00471832 of the animation vector assignment and caller 00b423f0 of the bank setting. Coordinate shared rows 004298f3, 00471832, 00471865, 004d1360, 004d959d, 005c2a5c, 0080e480, 00925700, 00a99840, 00af2910, 00b3ecc0 and 00b423f0 before editing. Match both the test model and the declaration, including the PDB reference and const qualifiers.
- Five bodies are empty or return false. Check the typed calls before applying the symbol map targets. The references are 00416388 for 0049d820, 008ba9e2 and 008ba9f1 for 0072a840, 009fd621 and the bank file callers for 009d5230, 00418af4 for 009f8c10 and 00a6981d and 00a6985f for 009f9d50. Do not propagate their names to unrelated empty bodies.
- Retail RTTI identifies CTCObstacle at 0123e28c slot 14, CPersistContext_TransferableVector<NInventory::CItem> at 01253ca4 slot 1, NCreatureMode::CModeJackOfBladesDeath at 01267da8 slot 6 and NHeroStatModifierEvent::CKilledThing at 0127233c slot 0. In particular the 005c2a5c source comment about a sound table does not identify its owner.
- Ten calls from CPSCManager::RegisterPSCs at 00af8170 point to 00af2910. FableWin 02f10180 forwards its two arguments at offset zero. The retail function has the map insertion inlined. Keep RegisterPSC as the P1 call target. Do not rename other map instantiations.
- The three anonymous namespace decisions for 00668ab0, 00751610 and 0080e480 use the PDB hashes. Reconcile translation unit hashes with the tracker before a port. At 0078bfc0 correct both 00838bc0 and 00857cb0. The two aliases currently disagree on the owner and self return type.

## Evidence

- 004298f3  NUISystem::CYesNo from retail RTTI at vtable 0122f884, slot zero. FableWin 01ae772c has scalar and vector aliases. The single destructor call to 0052ccf0 and flags bit zero select the scalar form.

- 00471865  FableWin 01954dd7. Ego_r 0047e431. Assignment caller 00471832 copies animation entries. The allocate-copy at 0047197a and assignment range at 004719ce select the pair vector, not the pointer vector.

- 0049d820  symbol map P2: byt,ref

- 004d1360  CSubtitledMessage::CameraTags is CVectorMap<float, CCameraTag>. Push at 004d1934, pair copy at 004cfa10 and typed fill at 004cfa70 identify the 28-byte element. VC7.1 shared STLport declaration selects the protected false-tag overload.

- 004d959d  symbol map P2: byt,cdx,refx

- 005c2a5c  symbol map P1: vt,cdx

- 00668ab0  symbol map P1: cf,cdxr

- 0072a840  symbol map P1: ref

- 00751610  FableWin 025af340. Ego_r 00762fd0. The caller at 00753722 supplies two directions and the body normalises their XY components via 00a14440. Use the shared debug namespace hash instead of the retail compiler spelling.

- 0078bfc0  Exact const bool symbol in Ego_r and FableWin. SpellLevel at +44 and PDef at +68 match CTCBerserk. Compares GFFloatRandom against the per-level chance. Both call paths use the boolean result.

- 0080e480  FableWin 0276f810. The retail caller at 0080ee5a in 0080ecc0 binds IsAffectedByExplosions and a const CThing reference. Retain the tracker target. Distinguish the similar IsAffectedByObstructions at FableWin 0278b370.

- 008d6890  symbol map P1: vt,cdx

- 008f5c20  symbol map P1: vt,cdx

- 00925700  symbol map P1: cf,cdxr

- 009d5230  symbol map P1: ref

- 009f8c10  symbol map P1: ref

- 009f9d50  symbol map P1: ref

- 00a99840  FableWin 03204980. Ego_r 00b989c0. Matching animation compressor and data stream arguments. The retail stand-in namespace and struct argument both require correction.

- 00af2910  symbol map P1: ref
