// EH funclet @ 0x01215B88 of CCodaFrameStreamer::SubmitFrame generated cleanup (parent @ 0x00C49470): VC7.1 emits the unwind funclets and the __ehhandler thunk of an
// EH-framed function as one block after it; the linker placed Fable's blocks at 0x0121xxxx. This row has no code of its own:
// it is produced by the parent's translation unit, included below (Codex pass 23 proved the parent, its EH data and this block).
// Leaf: ?SubmitFrame@CCodaFrameStreamer@@UAEXPAVCCodaFrame@@@Z
// Flags: /EHsc
// Grade: EH funclet slice (census fix 2026-12-14) -- funclet block offset 0x8 of the parent's 26-byte `$L` block. Proof
//        (pass 33 kit g12 tools/funclet_proof.py): the whole compiled block equals retail [0x01215B80, +26) under a relocation mask, the block
//        ending at the `__ehhandler$` thunk (`mov eax,FuncInfo ; jmp __CxxFrameHandler`) that follows this funclet in retail;
//        relocations of the slice that the table binds point at retail's targets (1/1).
#include "../src/compiled/00/c4/CCodaFrameStreamer_SubmitFrame_00c49470.cpp"