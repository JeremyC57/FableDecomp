// public: float * __thiscall std::vector<float, std::allocator<float>>::erase(float *, float *)
// Leaf: ?erase@?$vector@MV?$allocator@M@std@@@std@@QAEPAMPAM0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00440550.
// Identity: NScript::CQ_HangingTreeGoodScript::SetGuardsHealth 0x00D766C0 calls it (0x00D767D8) on GuardsHealthVector, a vector<float>.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#include "stlport/fable_containers.h"
template float* std::vector<float>::erase(float*, float*);
