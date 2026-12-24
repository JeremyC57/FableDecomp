// Leaf: ??_GC3DMeshFileUniqueVerticesChunk@@UAEPAXI@Z
// C3DMeshFileUniqueVerticesChunk::`scalar deleting destructor'(unsigned int) -- free the unique-vertex array, ~CChunkedFileChunk, optional delete
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABECF0, length 54 bytes.
// Callees: free @ 0x00BFEA14 (__cdecl, result dropped), CChunkedFileChunk::~CChunkedFileChunk
// @ 0x00AA75C0 (stores vtable 0x0129E474 then tail-jumps to ~CBaseClass), operator delete
// @ 0x00BFE9BC when bit 0 of the flag is set. Vtable 0x0129EC6C C3DMeshFileUniqueVerticesChunk
// (rtti-vtables.tsv); the manifest's "CAInputProcess" label is propagated.
// long> at +0x10, retail 12 bytes: data pointer first) is destroyed by its inline destructor
// `if (m_pData) free(m_pData)`, the chunk base destructor, the deleting tail. The vtable (and this
// `??_G`) is emitted because the TU constructs the object (MakeOne).
// Option S thin row: the unit 0x00ABC560 stores the class table and emits this function as a pick-any COMDAT with retail's bytes; it is included
//   below with no code of its own.
#include "../src/compiled/00/ab/C3DMeshFileUniqueVerticesChunk_C3DMeshFileUniqueVerticesChunk_00abc560.cpp"
