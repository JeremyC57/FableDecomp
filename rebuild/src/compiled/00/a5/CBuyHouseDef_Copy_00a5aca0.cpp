// CCachedVolumes::InitialiseNavigationContainmentVolumes(const CVectorMap<long, CCountedPointer<CContainmentVolume> >& volumes) -- copy the caller's navigation containment volume map into the cache
// Leaf: ?InitialiseNavigationContainmentVolumes@CCachedVolumes@@QAEXABV?$CVectorMap@JV?$CCountedPointer@VCContainmentVolume@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5ACA0, 23 bytes (+ int3 padding), thiscall, ret 4.
// Callees: vector<pair<long, CCountedPointer<CContainmentVolume> > >::operator= 0x00A5AE00 (landed self, the CVectorMap's vector base).
// Shape: the member-wise CVectorMap assignment expanded (engine/CVectorMap.h FABLE_RETAIL_CVECTORMAP_ASSIGN): the vector operator= out of line,
//   Compare copies nothing, the Dirty byte (+0x0D) copied through al.
// NF556 (2026-11-30): identity and port. Was CBuyHouseDef::Copy on a row-local base view (that spelling, QAEXPAVCDefClassBase@@, is in no PDB
//   set; the PDB CBuyHouseDef::Copy is the virtual UAEXPBVCDefClassBase@@). The landed caller 0x00821850 binds the Ego_r.pdb / FableWin.pdb
//   ?InitialiseNavigationContainmentVolumes@CCachedVolumes@@... here (containment_volumes.InitialiseNavigationContainmentVolumes(volumes)); the
//   body is exactly a CVectorMap assignment into CCachedVolumes' only member (+0): the callee 0x00A5AE00's landed self is that map's vector
//   operator=, then the Dirty byte +0x0D.
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
#include "engine/CCachedVolumes.h"

void CCachedVolumes::InitialiseNavigationContainmentVolumes(const CVectorMap<long,CCountedPointer<CContainmentVolume> >& volumes)
{
    NavigationContainmentVolumes = volumes;
}
