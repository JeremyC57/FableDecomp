// CCountedPointer<CShaderResource>::DeleteData(void*) -- the deleter stored in the count block: delete the shader resource through its virtual destructor
// Leaf: ?DeleteData@?$CCountedPointer@VCShaderResource@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098BA10, 1498 bytes.
#include "engine/CShaderResource.h"
#include "engine/CCountedPointer.h"
template void FABLE_FASTCALL CCountedPointer<CShaderResource>::DeleteData(void*);
