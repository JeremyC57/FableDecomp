// C3DAnimFileBoneMaskChunk::CreateNewInstance() const -- a new "AMSK" C3DAnimFileBoneMaskChunk passed through InitNewInstance (the chunk prototype's factory)
// Leaf: ?CreateNewInstance@C3DAnimFileBoneMaskChunk@@UBEPAVCChunkedFileChunk@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AB0730, 83 bytes, thiscall, plain `ret`.
// Identity (proven): slot 9 of vtable 0x0129E980 (RTTI .?AVC3DAnimFileBoneMaskChunk@@ : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass), and the
//   object it builds stores that same vtable; FableWin.pdb ?CreateNewInstance@C3DAnimFileBoneMaskChunk@@UBEPAVCChunkedFileChunk@@XZ; Ego_r.pdb member
//   EnableMask (CArray<bool>) at +0x10.
// Callees: operator new 0x00BFEA1A (0x1C bytes), CChunkedFileChunk::CChunkedFileChunk(const char*) 0x00AA7590 (literal 0x0129E8F8
//   "AMSK"), virtual InitNewInstance(CChunkedFileChunk*) const (slot 10, +0x28).
// Option S thin row: the unit 0x00AB0700 defines this function in retail's source order; it is included below with no code of its own.
#include "../src/compiled/00/ab/C3DAnimFileBoneMaskChunk_C3DAnimFileBoneMaskChunk_00ab0700.cpp"
