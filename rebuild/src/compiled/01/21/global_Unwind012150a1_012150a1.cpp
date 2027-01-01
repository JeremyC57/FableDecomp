// EH funclet @ 0x012150A1 of CCodaContext::Create generated array cleanup (parent @ 0x00C3DFD0): VC7.1 emits the unwind funclets and the __ehhandler thunk of an
// EH-framed function as one block after it; the linker placed Fable's blocks at 0x0121xxxx. This row has no code of its own:
// it is produced by the parent's translation unit, included below (Codex pass 23 proved the parent, its EH data and this block).
// Leaf: ?Create@CCodaContext@@QAE_NPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z
// Flags: /EHsc
// Grade: EH funclet slice (census fix 2026-12-14) -- funclet block offset 0x21 of the parent's 54-byte `$L` block. Proof
//        (pass 33 kit g12 tools/funclet_proof.py): the whole compiled block equals retail [0x01215080, +54) under a relocation mask, the block
//        ending at the `__ehhandler$` thunk (`mov eax,FuncInfo ; jmp __CxxFrameHandler`) that follows this funclet in retail;
//        relocations of the slice that the table binds point at retail's targets (0/0).
#include "../src/compiled/00/c3/CCodaContext_Create_00c3dfd0.cpp"