// EH funclet @ 0x0121154E of CSoundEventManager::SetEventPosition generated cleanup (parent @ 0x00C11520): VC7.1 emits the unwind funclets and the __ehhandler thunk of an
// EH-framed function as one block after it; the linker placed Fable's blocks at 0x0121xxxx. This row has no code of its own:
// it is produced by the parent's translation unit, included below (Codex pass 23 proved the parent, its EH data and this block). It destroys the local PKCProtectionInstance (0x00C0FFE0).
// Leaf: ?SetEventPosition@CSoundEventManager@@UAEXJABVC3DVector@@@Z
// Flags: /EHsc
// Grade: EH funclet slice (census fix 2026-12-14) -- funclet block offset 0x0 of the parent's 18-byte `$L` block. Proof
//        (pass 33 kit g12 tools/funclet_proof.py): the whole compiled block equals retail [0x0121154E, +18) under a relocation mask, the block
//        ending at the `__ehhandler$` thunk (`mov eax,FuncInfo ; jmp __CxxFrameHandler`) that follows this funclet in retail;
//        relocations of the slice that the table binds point at retail's targets (1/1).
#include "../src/compiled/00/c1/CSoundEventManager_SetEventPosition_00c11520.cpp"