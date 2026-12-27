// EH funclet @ 0x01215000 of CCodaContext::Create3DSource (parent @ 0x00C3DB80): VC7.1 emits the unwind funclets and the
// __ehhandler thunk of an EH-framed function as one block after it; the linker placed Fable's blocks at 0x0121xxxx. This row
// has no code of its own: it is produced by the parent's translation unit, included below.
// Retail: Fable.exe (TLC, VC7.1) @ 0x01215000, 21 bytes (11-byte cleanup + 10-byte frame handler). The cleanup frees the memory of the
//   CCoda3DSource (CCodaObjectBase::operator delete 0x00C33100). It runs when CCodaSource::CCodaSource (0x00C42D60) throws; the parent has the constructor of CCoda3DSource expanded (0x00C3DC7D, 0x00C3DC84).
// Leaf: ?Create3DSource@CCodaContext@@QAEPAVCCoda3DSource@@I@Z
// Flags: /EHsc
// Grade: EH funclet slice (census fix 2026-12-14) -- funclet block offset 0x0 of the parent's 21-byte `$L` block. Proof
//        (pass 33 kit g12 tools/funclet_proof.py): the whole compiled block equals retail [0x01215000, +21) under a relocation mask, the block
//        ending at the `__ehhandler$` thunk (`mov eax,FuncInfo ; jmp __CxxFrameHandler`) that follows this funclet in retail;
//        relocations of the slice that the table binds point at retail's targets (0/0).
#include "../src/compiled/00/c3/CCodaContext_Create3DSource_00c3db80.cpp"   // the landed parent 0x00C3DB80 (no code of its own)