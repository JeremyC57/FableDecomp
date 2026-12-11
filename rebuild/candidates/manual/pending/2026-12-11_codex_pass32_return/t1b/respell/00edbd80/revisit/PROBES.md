# Revisited NullString binder 00EDBD80

The VC7.1 13.10.3077 build reproduces the 650-byte primary and all 23 operand identities. All 79 emitted vtable entries match the corresponding native slots. The archived object emitted 79 entries. AFTER_GRADES.tsv, AFTER_RELOCATIONS.tsv and AFTER_VTABLE.tsv show the full inventory, including deleting thunks and duplicate native bindings.

The complete shared string replaces the archived local layout. The native 88-byte equality and 40-byte Compare now match, together with all 79 CScriptThing slots.

The previously landed standalone behavior fixture was compiled again with VC7.1 and executed under Wibo. REPLAYED_FIXTURE.log records its result. That fixture exercises the gameplay model independently of the optimized COFF body.
