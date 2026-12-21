// SetSteeringWorld(void*) -- stores the argument into the global @ 0x0143BB38 (fastcall)
// Leaf: ?SetSteeringWorld@@YIXPAX@Z
// Name fix (PB1, kit PB1_TOKRESP_1): self respelt by token rename from the shared stand-in ?SetCurrentThingManager@@YIXPAX@Z to
//   ?SetSteeringWorld@@YIXPAX@Z, the spelling the landed caller 0x00C094A0 already binds here (descriptive, one source: caller binding; no
//   PDB, map or header name). Rename-only: the object is bit-identical apart from the symbol name.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1BEB0, oracle length 7 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  mov dword ptr [0x143bb38], ecx ; ret 
// Tiny-body shape `SetGlobal`: a `__fastcall` setter of one global pointer (the global's address
// is a relocation). The manifest label is propagated; the name is descriptive.
extern void* g_value_0143bb38;                      // 0x0143BB38

void __fastcall SetSteeringWorld(void* value)
{
    g_value_0143bb38 = value;
}