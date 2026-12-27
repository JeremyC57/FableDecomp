// EH funclet @ 0x01211DFE of ReadDeferredBank (parent @ 0x00C16F00): VC7.1 emits the unwind funclets and the __ehhandler thunk of an
// EH-framed function as one block after it; the linker placed Fable's blocks at 0x0121xxxx. This row has no code of its own:
// it is produced by the parent's translation unit, included below (Codex pass 23 proved the parent, its EH data and this block). It destroys the CString of a segment name (0x00C0BA40).
// Leaf: ?ReadDeferredBank@@YGXPAVCLoadLog@@PAXPAVCStreamSoundBank@@PBUSBankRequest@@@Z
// Flags: /EHsc /GS
// Grade: EH funclet slice (census fix 2026-12-14) -- funclet block offset 0x16 of the parent's 43-byte `$L` block. Proof
//        (pass 33 kit g12 tools/funclet_proof.py): the whole compiled block equals retail [0x01211DE8, +43) under a relocation mask, the block
//        ending at the `__ehhandler$` thunk (`mov eax,FuncInfo ; jmp __CxxFrameHandler`) that follows this funclet in retail;
//        relocations of the slice that the table binds point at retail's targets (1/1).
#include "../src/compiled/00/c1/global_ReadDeferredBank_00c16f00.cpp"