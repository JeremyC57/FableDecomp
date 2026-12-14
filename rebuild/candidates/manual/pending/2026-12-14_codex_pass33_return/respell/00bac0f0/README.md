# Repeated Z-sprite sort-list caller

The private RenderFromSortList method at 00BAA870 takes a nonconst reference to CEngineInternalPrimitiveRepeatedZSprite. Both Ego_r at 00A61800 and FableWin at 02ED3E30 supply that signature. The registered public pointer spelling came from the previously landed caller. The debug caller invokes the private method at 02ED3BCC. In the rebuilt retail caller its relative field at +0xF9 resolves to 00BAA870.

Ego_d names manager, span, n, prim1 and prim2. The CodeView pointer attributes at types 0x574A6 and 0x682C7 encode lvalue references. The latter references const class 0x682C6. The two primaries in the inner comparison read Mesh and MinDistance. Filling in these references accounts for all eight caller bytes that differed with direct indexing. Each debug loop begins with the original for-scope compatibility branch. The debug swap calls the engine's SWAP template. The shared manager opt-in types PrimitiveSortList as CArray of sprite pointers, declares the existing virtual override and retains the 0xC4 retail size.

The previous caller also described the container as CSortList, carried mesh keys and depths as local layout fields, and called its own _M_fill_insert. The new source uses the shared CArray and the established STLport vector target. Its native field at +0x153 resolves to 00BAC800. Building the existing owner independently gives 276 matching bytes and six fields. The change here removes the two aliases used by this caller. Other existing candidate names for the container target are a separate catalog issue.

Pass 33 rebuild and mixed link results are in rows/00baa870/PROBES.md.
