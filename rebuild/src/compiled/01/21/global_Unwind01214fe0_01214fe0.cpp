// EH funclet @ 0x01214FE0 of CCodaContext::Create2DSource (parent @ 0x00C3DA60): VC7.1 emits the unwind funclets and the
// __ehhandler thunk of an EH-framed function as one block after it; the linker placed Fable's blocks at 0x0121xxxx. This row
// has no code of its own: it is produced by the parent's translation unit, included below.
// Retail: Fable.exe (TLC, VC7.1) @ 0x01214FE0, 21 bytes (11-byte cleanup + 10-byte frame handler).
// Was (census fix 2026-12-14): a row-local copy of the parent body (written before the parent 0x00C3DA60 landed), graded whole;
//   the copy gave the address 0x00C3DA60 a second strong definition. Now the include of the landed parent.
// Flags: /EHsc
// Grade: EH funclet slice (census fix 2026-12-14) -- funclet block offset 0x0 of the parent's 21-byte `$L` block. Proof
//        (pass 33 kit g12 tools/funclet_proof.py): the whole compiled block equals retail [0x01214FE0, +21) under a relocation mask, the block
//        ending at the `__ehhandler$` thunk (`mov eax,FuncInfo ; jmp __CxxFrameHandler`) that follows this funclet in retail;
//        relocations of the slice that the table binds point at retail's targets (0/0).
#include "../src/compiled/00/c3/CCodaContext_Create2DSource_00c3da60.cpp"
