// C3DMeshFileDummyObjectChunk::~C3DMeshFileDummyObjectChunk() -- the implicit destructor, with the one of its base class C3DMeshFileHelperPointChunk expanded: the string at +0x40, then ~CChunkedFileSuperChunk
// Leaf: ??1C3DMeshFileDummyObjectChunk@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A9C9A0.
// Unit: thin row of 0x00A9BBE0: the constructor of C3DMeshFileLoader keeps chunks of this class, so that file writes the implicit destructor.
// Name: that file writes the implicit destructors of its chunk classes in the order Bone, Material, MaterialExt, Map, HelperPoint, DummyObject. Fable.exe holds them in the same
//   order at 0x00A9C910, 0x00A9C930, 0x00A9C950, 0x00A9C960, 0x00A9C980 and 0x00A9C9A0.
// Flags: /Gr
#include "../src/compiled/00/a9/C3DMeshFileLoader_C3DMeshFileLoader_00a9bbe0.cpp"
