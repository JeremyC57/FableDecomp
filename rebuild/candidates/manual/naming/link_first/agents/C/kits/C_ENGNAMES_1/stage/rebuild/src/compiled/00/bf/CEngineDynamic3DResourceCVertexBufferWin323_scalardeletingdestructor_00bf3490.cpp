// CEngineDynamic3DResource<CVertexBufferWin32, 3>::`scalar deleting destructor'(unsigned int flags) -- run the destructor, then free the object when bit 0 of flags is set
// Leaf: ??_G?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF3490.
// Identity: slot 0 of the class table 0x012A81A0 in Fable.exe, whose type descriptor names CEngineDynamic3DResource<CVertexBufferWin32, 3>;
//   the name is in Ego_d.pdb, FableWin.pdb (`vector deleting destructor'). It calls 0x00B564C0 and 0x00BFE9BC.
// Unit (Option S): the compiler generates this function beside the class table and it has no text of its own. The unit of the function
//   0x00BF3380 (BuildNewBuffer, where retail makes the buffer with new) emits it.
#include "../src/compiled/00/bf/CEngineVertexBufferPool_BuildNewBuffer_00bf3380.cpp"
