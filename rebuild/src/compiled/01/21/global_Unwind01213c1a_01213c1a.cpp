// EH funclet @ 0x01213C1A of CBankProcessor::AddSampleNameTriggers (parent @ 0x00C2E610): VC7.1 emits the unwind funclets and the __ehhandler thunk of an
// EH-framed function as one block after it; the linker placed Fable's blocks at 0x0121xxxx. This row has no code of its own:
// it is produced by the parent's translation unit, included below (Codex pass 23 proved the parent, its EH data and this block). It destroys the local CString `name` at ebp-20h (0x00C0BA40).
// Leaf: ?AddSampleNameTriggers@CBankProcessor@@QAEXXZ
// Flags: /EHsc
// Grade: EH funclet slice (census fix 2026-12-14) -- funclet block offset 0x0 of the parent's 18-byte `$L` block. Proof
//        (pass 33 kit g12 tools/funclet_proof.py): the whole compiled block equals retail [0x01213C1A, +18) under a relocation mask, the block
//        ending at the `__ehhandler$` thunk (`mov eax,FuncInfo ; jmp __CxxFrameHandler`) that follows this funclet in retail;
//        relocations of the slice that the table binds point at retail's targets (1/1).
#include "../src/compiled/00/c2/CBankProcessor_AddSampleNameTriggers_00c2e610.cpp"