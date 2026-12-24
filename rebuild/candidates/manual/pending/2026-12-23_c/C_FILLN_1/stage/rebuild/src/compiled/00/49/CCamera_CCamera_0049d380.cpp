// CCamera::CCamera(const CCamera&) -- memberwise copy of a camera: position, the right-handed set (Up, Forward), the two lock flags, the field-of-view block, Zoom
// Leaf: ??0CCamera@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049D380, 97 bytes, thiscall, `ret 4`, returns this. Callees: none.
// Layout: Ego_r.pdb CCamera, 0x38 bytes (engine/CCamera.h).
// Form: the implicit copy constructor of the shared class (both PDBs flag it as compiler-generated). Every dword goes through edx one at a time and the two
//   bools as bytes, because C3DVector's own copy constructor is written out member by member.
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CCamera.h"
#include "stlport/fable_containers.h"
// scaffolding, not retail: this instantiation only makes the compiler emit the constructor
template void std::_Construct<CCamera, CCamera>(CCamera*, const CCamera&);
