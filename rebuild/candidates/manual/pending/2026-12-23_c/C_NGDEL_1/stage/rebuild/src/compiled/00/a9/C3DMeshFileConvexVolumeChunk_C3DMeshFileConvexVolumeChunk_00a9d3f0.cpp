// C3DMeshFileConvexVolumeChunk::~C3DMeshFileConvexVolumeChunk() -- the implicit destructor: frees the Planes array at +0x30, ends Name at +0x2C, then ~CChunkedFileSuperChunk
// Leaf: ??1C3DMeshFileConvexVolumeChunk@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A9D3F0.
// Unit: thin row of 0x00A9BBE0: the constructor of C3DMeshFileLoader keeps chunks of this class, so that file writes the implicit destructor.
// Flags: /Gr
#include "../src/compiled/00/a9/C3DMeshFileLoader_C3DMeshFileLoader_00a9bbe0.cpp"
