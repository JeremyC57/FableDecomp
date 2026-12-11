# Revisited NullString binder 00E6A0B0

The VC7.1 13.10.3077 build reproduces the 650-byte primary and all 23 operand identities. All 79 emitted vtable entries match the corresponding native slots. The archived object emitted 79 entries. AFTER_GRADES.tsv, AFTER_RELOCATIONS.tsv and AFTER_VTABLE.tsv show the full inventory, including deleting thunks and duplicate native bindings.

The selected CBasicString<char> string equality now matches 88 bytes, alongside the 40-byte Compare and all 79 CScriptThing slots.

The previously landed standalone behavior fixture was compiled again with VC7.1 and executed under Wibo. REPLAYED_FIXTURE.log records its result. That fixture exercises the gameplay model independently of the optimized COFF body.
