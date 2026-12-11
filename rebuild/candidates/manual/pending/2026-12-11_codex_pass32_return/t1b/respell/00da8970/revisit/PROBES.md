# Revisited NullString binder 00DA8970

The VC7.1 13.10.3077 build reproduces the 626-byte primary and all 31 operand identities. All 80 emitted vtable entries match the corresponding native slots. The archived object emitted 3 entries. AFTER_GRADES.tsv, AFTER_RELOCATIONS.tsv and AFTER_VTABLE.tsv show the full inventory, including deleting thunks and duplicate native bindings.

The shared CScriptThing replaces the two-slot local model. GuardComment retains its implicit copy constructor and two calls to the virtual GetDataString. The registry lists two different bodies under the same CBaseClass deleting symbol. The actual CBaseClass table at 01231710 selects the exact 30-byte 004371F0 body. The other 31-byte 0099A470 copy embeds an extra vptr store and belongs to a different code-generation context.

The previously landed standalone behavior fixture was compiled again with VC7.1 and executed under Wibo. REPLAYED_FIXTURE.log records its result. That fixture exercises the gameplay model independently of the optimized COFF body.
