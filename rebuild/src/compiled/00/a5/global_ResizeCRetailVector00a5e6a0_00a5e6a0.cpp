// std::vector<CShaderBase*>::resize(unsigned int, CShaderBase* const&) -- 4-byte elements: shrinking copies the empty tail down and moves the end, growing calls _M_fill_insert
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5E6A0.
// Leaf: ?resize@?$vector@PAVCShaderBase@@V?$allocator@PAVCShaderBase@@@std@@@std@@QAEXIABQAVCShaderBase@@@Z
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x009D3DF0 of the same function)
#include "stlport/fable_containers.h"
class CShaderBase;
template void std::vector<CShaderBase*, std::allocator<CShaderBase*> >::resize(unsigned int, CShaderBase* const&);
