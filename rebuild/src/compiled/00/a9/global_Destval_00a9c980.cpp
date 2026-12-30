// C3DMeshFileHelperPointChunk::~C3DMeshFileHelperPointChunk() -- the implicit destructor: Name at +0x40, then the base class
// Leaf: ??1C3DMeshFileHelperPointChunk@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A9C980.
// Unit: thin row of 0x00AA9E10: the deleting destructor 0x00AAB1A0 of the derived class calls this function, so the file writes it.
// Name: the unit of C3DMeshFileLoader::C3DMeshFileLoader() 0x00A9BBE0 writes the implicit destructors of its chunk classes in the order Material, MaterialExt, Map,
//   HelperPoint, DummyObject. Fable.exe holds them in the same order at 0x00A9C930, 0x00A9C950, 0x00A9C960, 0x00A9C980 and 0x00A9C9A0. FableWin.pdb and Ego_d.pdb have the name.
#include "../src/compiled/00/aa/C3DMeshFileDummyObjectChunk_C3DMeshFileDummyObjectChunk_00aa9e10.cpp"
