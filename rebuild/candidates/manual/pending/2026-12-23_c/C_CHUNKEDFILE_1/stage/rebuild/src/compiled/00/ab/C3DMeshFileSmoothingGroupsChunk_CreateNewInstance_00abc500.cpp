// C3DMeshFileSmoothingGroupsChunk::CreateNewInstance() const -- a new "SMTH" C3DMeshFileSmoothingGroupsChunk passed through InitNewInstance (the chunk prototype's factory)
// Leaf: ?CreateNewInstance@C3DMeshFileSmoothingGroupsChunk@@UBEPAVCChunkedFileChunk@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABC500, 83 bytes, thiscall, plain `ret`.
// Identity (proven): slot 9 of vtable 0x0129EC28 (RTTI .?AVC3DMeshFileSmoothingGroupsChunk@@ : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass), and the
//   object it builds stores that same vtable; FableWin.pdb ?CreateNewInstance@C3DMeshFileSmoothingGroupsChunk@@UBEPAVCChunkedFileChunk@@XZ; Ego_r.pdb member
//   FaceGroupsList (CArray<unsigned long>) at +0x10.
// Callees: operator new 0x00BFEA1A (0x1C bytes), CChunkedFileChunk::CChunkedFileChunk(const char*) 0x00AA7590 (literal 0x0129EB04
//   "SMTH"), virtual InitNewInstance(CChunkedFileChunk*) const (slot 10, +0x28).
// Option S thin row: the unit 0x00ABC470 defines this function in retail's source order; it is included below with no code of its own.
#include "../src/compiled/00/ab/C3DMeshFileSmoothingGroupsChunk_C3DMeshFileSmoothingGroupsChunk_00abc470.cpp"
