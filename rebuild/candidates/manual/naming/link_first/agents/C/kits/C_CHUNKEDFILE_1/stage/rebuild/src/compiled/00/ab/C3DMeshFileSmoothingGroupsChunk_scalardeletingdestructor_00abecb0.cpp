// C3DMeshFileSmoothingGroupsChunk::`scalar deleting destructor'(unsigned int flags) -- this class's vptr, free the FaceGroupsList storage, the CChunkedFileChunk destructor, then free this when bit 0 of flags is set
// Leaf: ??_GC3DMeshFileSmoothingGroupsChunk@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABECB0, 54 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): it stores vtable 0x0129EC28 (RTTI .?AVC3DMeshFileSmoothingGroupsChunk@@, bases CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass); Ego_r.pdb ??_GC3DMeshFileSmoothingGroupsChunk@@UAEPAXI@Z and
//   ??1C3DMeshFileSmoothingGroupsChunk@@UAE@XZ; member FaceGroupsList (CArray<unsigned long>) at retail +0x10.
// Callees: free 0x00BFEA14 (the CArray's inline destructor: the trivially destroyed elements fold away), CChunkedFileChunk::~CChunkedFileChunk
//   0x00AA75C0, operator delete 0x00BFE9BC.
// Option S thin row: the unit 0x00ABC470 stores the class table and emits this function as a pick-any COMDAT with retail's bytes; it is included
//   below with no code of its own.
#include "../src/compiled/00/ab/C3DMeshFileSmoothingGroupsChunk_C3DMeshFileSmoothingGroupsChunk_00abc470.cpp"
