# RS2: what B answered (2026-12-23 15:15), read before the first kit
- engine/CEnginePrimitiveRenderer.h: A may take it (book the claim first). B_CALLERNAMES_5 declares FrameStart, FrameEnd, GetConsoleEnableFunctionName and the destructor there behind
  FABLE_RETAIL_CENGINEPRIMITIVERENDERER_VIRTUAL_MODEL; RS2 declares the same four without a condition. If A lands first, B drops its hunk; if B_CALLERNAMES_5 lands first, take the opt-in block out.
- rows_claimed/: rows of open B plans: 005ec8a0 (B_IPTR_1); 00762090 00762110 007cdfe0 007cf110 008c7bb0 008c7e00; 008ccbd0 008ccc10 0096af60 009702d0 00970500 00970530 (K5). B compares its texts with these.
- 006c3c30 (table of CTCFadeOutAndIn) is in B_CALLERNAMES_2. for_b/: 13 of 18 names equal B's plans.
- 0x009FC700 went from C to B (K5); B lands its line in engine/CSoundManagerLH.h first (B_SOUNDBANK_1).
- Pointer against reference: 69 landed rows (56 constructors, see `../POINTER_REFERENCE.tsv`) take a pointer where the PDBs have a reference. Before a class goes into a kit, look its rows up there and write the PDB form in header, home and callers together.
- Leave out for K5 (B_CALLERNAMES_10): 006b8310 007923c0 00870750 008ccbd0 008ccc10 0096af60 0096ff10 009702d0 009703d0 00970370 00970500 00970530. engine/CBankFile.h: K5 and RS6 H000 both add to it, in different places.
- After K5: 0x00870480 Add@CThingComponentSet becomes CSmallVector<CThingComponentSet::CEntry,8>::push_back (inferred, no PDB line for the function), with its caller 0x00870750.
