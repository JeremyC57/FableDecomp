# CEntityRuntimePersistence::LoadFromGameStateBinary

The 1,006-byte loader and its 48 original COFF relocation operands are reproduced by the standard per-address VC7.1 build. Both original PDBs locate the entity save and load with CThingManager::LoadHeroStateBinary in thing_manager.obj. The FableWin and Ego_r caller walks identify the four transfer instantiations and their physical donor modules in TRANSFER_DONORS.tsv.

The loader uses the same CPersistTraits header mode as the two landed thing_manager implementations. It value-initializes all three scalar trait temporaries, preserving the zero scalar DefaultVal for each type. The shared header retains the reading bodies and their original compiler visibility. Removing the previous size/frame pragmas lets all three scalar Transfer instances compile with the ordinary thing_manager options. TRANSFER_WITNESSES.tsv compares their complete bodies with the existing independently compiled siblings.

The physical unsigned 64-bit reader at 0044B890 is 121 bytes. Its true CPersistTraits member now has one shared inline definition used by the save and load. ReadType<unsigned __int64> also emits a 117-byte helper, which already exists in the save object with exactly the same bytes, single relocation, and selection.

Each direction of the ordinary, per-address definer link resolves every previous public code symbol to the same bytes and relocation records. The candidate-first stress control is recorded separately in PAIR_CHANGED.tsv and RULINGS.md.
