// C3DMeshFileGroupChunk::CreateNewInstance() const -- registers `new C3DMeshFileGroupChunk` (inline ctor) through factory slot 10
// Leaf: ?CreateNewInstance@C3DMeshFileGroupChunk@@UBEPAVCChunkedFileChunk@@XZ
// Identity (P4A_E3D): slot 9 of C3DMeshFileGroupChunk's vftable 0x0129ECB8; the Ego_r.pdb and FableWin.pdb name sets (a public const virtual: the
//   prototype chunk creates its sibling). Was the made-up ?CreateNewInstance@C3DMeshFileGroupChunkFactory@@... on a factory stand-in whose slot-10
//   RegisterNewChunk is the chunk's own protected virtual InitNewInstance. The bases are the shared retail engine/CChunkedFileChunk.h /
//   engine/CChunkedFileSuperChunk.h (their vftable names every slot); the class keeps its row-local retail-layout model, now with the PDB
//   virtuals of its vftable (the shared class header does not expand the constructor here as retail does).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABC6E0, length 90 bytes.
// Callees: 0x00BFEA1A operator new, 0x00AA8360 CChunkedFileSuperChunk ctor, vslot +0x28 RegisterNewChunk
// ---- shared retail model for the C3DMeshFile*Chunk family (TLC Fable.exe) -----------------------
// The PDB header rebuild/include/engine/<Class>.h comes from Ego_r.pdb, a later build in which the
// CChunkedFileSuperChunk base is 0x34 bytes; in retail TLC it is 0x2c (every derived member sits 8 bytes
// lower, and the vtable slots are the same).  The bytes decide, so this file models the retail layout
// with the PDB member names and says so here instead of including the disagreeing header.
// Option S thin row: the unit 0x00ABC650 defines this function in retail's source order; it is included below with no code of its own.
#include "../src/compiled/00/ab/C3DMeshFileGroupChunk_C3DMeshFileGroupChunk_00abc650.cpp"
