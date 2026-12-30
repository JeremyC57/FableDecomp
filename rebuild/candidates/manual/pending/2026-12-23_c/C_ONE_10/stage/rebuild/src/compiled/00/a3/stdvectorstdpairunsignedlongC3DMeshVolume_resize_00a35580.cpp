// std::vector<std::pair<unsigned long, C3DMeshVolume> >::resize(unsigned int newSize) -- STLport one-argument resize: resize(newSize, value_type()) with the default (key 0, empty name, null volume) entry built and destroyed in the frame
// Leaf: ?resize@?$vector@U?$pair@KVC3DMeshVolume@@@std@@V?$allocator@U?$pair@KVC3DMeshVolume@@@std@@@2@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A35580, 107 bytes (`ret 4`).
// Identity: the manifest label "CThingCreatureBase::GetAnimsWithNameStartingWith" is propagated. The only caller
//   (0x00A2F629, in C3DMeshStats::LoadBinary) passes the vector at C3DMeshStats+0x58 = MeshVolumes (Ego_r.pdb
//   CVectorMap<unsigned long, C3DMeshVolume>), and the callee 0x00A35430 (manifest "vector<unsigned int>::resize",
//   propagated) is resize(n, const T&) over 16-byte elements (`sar 4`): pair<unsigned long, C3DMeshVolume>.
// Callees: CCharString::CCharString() @ 0x0099E4B0, resize(unsigned int, const value_type&) @ 0x00A35430, the volume
//   count block's destroy function (+4, object +8), operator delete @ 0x00BFE9BC, CCharString::~CCharString @ 0x0099EAE0.
// Layout: pair.first +0x00; C3DMeshVolume (PDB 12 bytes) at +0x04: Name (CCharString) +0x00, ConvexVolume
//   (CCountedPointer<CContainmentVolume>: object, count block) +0x04/+0x08.
// Shape: the landed 0x0056A230 resize(n) form; one zero register (edi) for the key, the pointer words and the clears;
//   this TU's counted-pointer dtor clears both words after the release.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/C3DMeshVolume.h"
typedef std::pair<unsigned long, C3DMeshVolume> TElem;
template void std::vector<TElem>::resize(unsigned int);
