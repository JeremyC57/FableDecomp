# Revisited NullString binder 00E2E520

The VC7.1 13.10.3077 build reproduces the 726-byte primary and all 34 operand identities. All 79 emitted vtable entries match the corresponding native slots. The archived object emitted 1 entries. AFTER_GRADES.tsv, AFTER_RELOCATIONS.tsv and AFTER_VTABLE.tsv show the full inventory, including deleting thunks and duplicate native bindings.

The 79-slot CScriptThing replaces a one-slot class with nonvirtual local wrappers. The archive called the slot-1 string accessor GetDataString. The corrected GetName matches the native member name, reference return and 18-byte accessor. Its 0x0143E8EC operand remains the protected NullString. Three checked message accessors preserve the source implementation pointer. Two native 00411570 calls now carry the published CBasicString<char>::Compare spelling.

The previously landed standalone behavior fixture was compiled again with VC7.1 and executed under Wibo. REPLAYED_FIXTURE.log records its result. That fixture exercises the gameplay model independently of the optimized COFF body.
