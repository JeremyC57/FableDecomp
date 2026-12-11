# Revisited NullString binder 00E2B090

The VC7.1 13.10.3077 build reproduces the 2357-byte primary and all 131 operand identities. All 88 emitted vtable entries match the corresponding native slots. The archived object emitted 88 entries. AFTER_GRADES.tsv, AFTER_RELOCATIONS.tsv and AFTER_VTABLE.tsv show the full inventory, including deleting thunks and duplicate native bindings.

The shared string-equality owner fixes the inherited 19-byte representation. Making the CCountedPointer<const NScript::CPredicateBase> destructor in CSpawnedFuncBase callable reproduces its actual 00CDD4C0 cleanup. FableWin independently supplies the last two CSpawnedFunc slots; see nullbind/SLOT_REVISIT.tsv.

The previously landed standalone behavior fixture was compiled again with VC7.1 and executed under Wibo. REPLAYED_FIXTURE.log records its result. That fixture exercises the gameplay model independently of the optimized COFF body.
