// CChunkedFileSuperChunk::AddSubChunk(const CCountedPointer<CChunkedFileChunk>& subchunk) -- parent a chunk to this super chunk and append a counted reference to it to SubChunks
// Leaf: ?AddSubChunk@CChunkedFileSuperChunk@@QAEXABV?$CCountedPointer@VCChunkedFileChunk@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA84F0, 69 bytes, thiscall `ret 4`.
// Identity: Ego_r.pdb `?AddSubChunk@CChunkedFileSuperChunk@@QAEXABV?$CCountedPointer@VCChunkedFileChunk@@@@@Z`; the landed COptimisedMesh::CopyTo 0x00ACD5A0 already declares
//   0x00AA84F0 as AddSubChunk, and the other callers (CEngineWorldMap::CreateNewBankMap 0x00AC0C00, COptimisedPrimitive::CopyTo 0x00ACC490) add mesh-file chunks.
// Callees: vector<CCountedPointer<CChunkedFileChunk> >::_M_insert_overflow(pos, x, tag, 1, true) 0x00AA94E0.
// Shape: the inline `subchunk->SetParent(this)` store first, then STLport's `SubChunks.push_back(subchunk)` inline.
// Flags: /GS
// Option S thin row of the unit 0x00AA8830 (CChunkedFileSuperChunk::ReadFromFile): that unit defines this function, because retail expands it there twice; this row has no code of its own.
#include "../src/compiled/00/aa/CChunkedFileSuperChunk_ReadFromFile_00aa8830.cpp"
