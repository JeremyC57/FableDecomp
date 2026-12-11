# Revisited NullString binder 00D73C70

The VC7.1 13.10.3077 build reproduces the 707-byte primary and all 27 operand identities. All 79 emitted vtable entries match the corresponding native slots. The archived object emitted 7 entries. AFTER_GRADES.tsv, AFTER_RELOCATIONS.tsv and AFTER_VTABLE.tsv show the full inventory, including deleting thunks and duplicate native bindings.

The full 79-slot CScriptThing replaces the previous seven-slot model. Its native data-string and position accessors, assignment, ordinary destructor and 87-byte deleting destructor now all agree. The correct quest member at +0x68 is Leader.

The previously landed standalone behavior fixture was compiled again with VC7.1 and executed under Wibo. REPLAYED_FIXTURE.log records its result. That fixture exercises the gameplay model independently of the optimized COFF body.
