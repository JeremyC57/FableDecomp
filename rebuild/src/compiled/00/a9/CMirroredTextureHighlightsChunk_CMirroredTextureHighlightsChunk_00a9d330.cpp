// CMirroredTextureHighlightsChunk::~CMirroredTextureHighlightsChunk() -- the user destructor (empty body): reset the class vtable, free the TriangleVertexIndexList block, then ~CChunkedFileChunk
// Leaf: ??1CMirroredTextureHighlightsChunk@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A9D330, 33 bytes, thiscall, tail `jmp ~CChunkedFileChunk`.
// Identity (proven): vtable 0x0129E0E0 stored first (RTTI .?AVCMirroredTextureHighlightsChunk@@ : CChunkedFileChunk :
//   CBaseClassNonCopyable : CBaseClass); its slot-0 `??_G` 0x00A9D360 (landed, the same out-of-line `{}` model) inlines this
//   body. FableWin.pdb ??1CMirroredTextureHighlightsChunk@@UAE@XZ (0x033D3F70) sits between the class's ctor and
//   GetChunkDescription, as retail's copy sits after GetChunkDescription 0x00A9D310 and before the ??_G. Ego_r.pdb member
//   TriangleVertexIndexList (CArray<unsigned long>) at +0x10. No callers (the ??_G has its own copy). The catalog label
//   "CTCInventoryItem::OnDie" is propagated.
// Callees: free 0x00BFEA14 (~_Vector_base's deallocate), CChunkedFileChunk::~CChunkedFileChunk 0x00AA75C0.
// Option S thin row: the class of engine/CMirroredTextureHighlightsChunk.h has this destructor inline. The unit 0x00AC4FE0 emits it as a pick-any COMDAT
//   with retail's bytes; it is included below with no code of its own.
#include "../src/compiled/00/ac/CMirroredTextureHighlightsChunk_CreateNewInstance_00ac4fe0.cpp"
