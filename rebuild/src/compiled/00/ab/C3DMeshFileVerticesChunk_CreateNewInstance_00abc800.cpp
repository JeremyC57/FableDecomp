// C3DMeshFileVerticesChunk::CreateNewInstance() const -- a new "VERT" C3DMeshFileVerticesChunk passed through InitNewInstance (the chunk prototype's factory)
// Leaf: ?CreateNewInstance@C3DMeshFileVerticesChunk@@UBEPAVCChunkedFileChunk@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABC800, 83 bytes, thiscall, plain `ret`.
// Identity (proven): slot 9 of vtable 0x0129ECF8 (RTTI .?AVC3DMeshFileVerticesChunk@@ : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass), and the
//   object it builds stores that same vtable; FableWin.pdb ?CreateNewInstance@C3DMeshFileVerticesChunk@@UBEPAVCChunkedFileChunk@@XZ; Ego_r.pdb member
//   VertexList (CArray<C3DVertex2>) at +0x10.
// Callees: operator new 0x00BFEA1A (0x1C bytes), CChunkedFileChunk::CChunkedFileChunk(const char*) 0x00AA7590 (literal 0x0129EAFC
//   "VERT"), virtual InitNewInstance(CChunkedFileChunk*) const (slot 10, +0x28).
// Option S thin row: the unit 0x00ABC780 defines this function in retail's source order; it is included below with no code of its own.
#include "../src/compiled/00/ab/C3DMeshFileVerticesChunk_C3DMeshFileVerticesChunk_00abc780.cpp"
