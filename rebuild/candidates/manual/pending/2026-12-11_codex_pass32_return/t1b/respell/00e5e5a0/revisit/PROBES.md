# Revisited NullString binder 00E5E5A0

The VC7.1 13.10.3077 build reproduces the 1580-byte primary and all 66 operand identities. All 80 emitted vtable entries match the corresponding native slots. The archived object emitted 80 entries. AFTER_GRADES.tsv, AFTER_RELOCATIONS.tsv and AFTER_VTABLE.tsv show the full inventory, including deleting thunks and duplicate native bindings.

The selected CBasicString<char> string equality matches 88 bytes and the 40-byte Compare. The CBaseClass table selects the 30-byte 004371F0 deleting copy, with 0099A470 recorded as another same-symbol code shape.

The previously landed standalone behavior fixture was compiled again with VC7.1 and executed under Wibo. REPLAYED_FIXTURE.log records its result. That fixture exercises the gameplay model independently of the optimized COFF body.
