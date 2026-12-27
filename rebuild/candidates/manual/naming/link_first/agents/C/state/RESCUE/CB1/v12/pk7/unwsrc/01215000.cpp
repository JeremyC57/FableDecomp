// EH unwind funclet @ 0x01215000 of CCodaContext::Create3DSource (parent @ 0x00C3DB80): compiler-generated cleanup and frame handler.
// It frees the memory of the CCoda3DSource (operator delete 0x00BFE9BC).
// Retail: 0x01215000, 21 bytes; associated EH section for parent 0x00C3DB80.
// Leaf: .text$x
// Flags: /EHsc
// Extent: unwind01215000..0121500B; handler0121500B..01215015.
// This is the complete associated21-byte compiler section, not one hand-written function.
// Grade: EH funclet slice (census fix 2026-12-14) -- funclet block offset 0x0 of the parent's 21-byte `$L` block. Proof
//        (pass 33 kit g12 tools/funclet_proof.py): the whole compiled block equals retail [0x01215000, +21) under a relocation mask, the block
//        ending at the `__ehhandler$` thunk (`mov eax,FuncInfo ; jmp __CxxFrameHandler`) that follows this funclet in retail;
//        relocations of the slice that the table binds point at retail's targets (0/0).
#include "../src/compiled/00/c3/CCodaContext_Create3DSource_00c3db80.cpp"   // the landed parent 0x00C3DB80 (no code of its own)