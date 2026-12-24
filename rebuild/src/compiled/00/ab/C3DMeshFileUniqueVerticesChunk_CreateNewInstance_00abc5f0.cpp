// C3DMeshFileUniqueVerticesChunk::CreateNewInstance() const -- a new "UNIV" C3DMeshFileUniqueVerticesChunk passed through InitNewInstance (the chunk prototype's factory)
// Leaf: ?CreateNewInstance@C3DMeshFileUniqueVerticesChunk@@UBEPAVCChunkedFileChunk@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABC5F0, 83 bytes, thiscall, plain `ret`.
// Identity (proven): slot 9 of vtable 0x0129EC6C (RTTI .?AVC3DMeshFileUniqueVerticesChunk@@ : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass), and the
//   object it builds stores that same vtable; FableWin.pdb ?CreateNewInstance@C3DMeshFileUniqueVerticesChunk@@UBEPAVCChunkedFileChunk@@XZ; Ego_r.pdb member
//   UniqueVerticesList (CArray<unsigned long>) at +0x10.
// Callees: operator new 0x00BFEA1A (0x1C bytes), CChunkedFileChunk::CChunkedFileChunk(const char*) 0x00AA7590 (literal 0x0129EB0C
//   "UNIV"), virtual InitNewInstance(CChunkedFileChunk*) const (slot 10, +0x28).
// Option S thin row: the unit 0x00ABC560 defines this function in retail's source order; it is included below with no code of its own.
#include "../src/compiled/00/ab/C3DMeshFileUniqueVerticesChunk_C3DMeshFileUniqueVerticesChunk_00abc560.cpp"
