// std::vector<CMapInfo>::resize(unsigned int newSize) -- STLport one-argument resize: resize(newSize, CMapInfo()) with the default map info built and destroyed in the frame
// Leaf: ?resize@?$vector@VCMapInfo@@V?$allocator@VCMapInfo@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051BE20, 147 bytes (`ret 4`).
// Identity: the manifest label "CThingCreatureBase::GetAnimsWithNameStartingWith" is propagated. The callee 0x0051B770
//   (manifest "vector<CUIMiniMapMarker>::resize", also propagated) is resize(n, const T&) striding 0x48 bytes
//   (`imul 38E38E39h ; sar 4`, `lea [n+n*8]*8`), and the frame element is built by CMapInfo's own constructor
//   sequence (landed 0x004FDE50: PMap cleared, three CCharStrings, Clear() @ 0x004FDDE0), so T = CMapInfo (Ego_r.pdb 72 bytes).
// Callees: CCharString::CCharString() @ 0x0099E4B0 x3, CMapInfo::Clear @ 0x004FDDE0,
//   vector<CMapInfo>::resize(unsigned int, const CMapInfo&) @ 0x0051B770, CCharString::~CCharString @ 0x0099EAE0 x3,
//   the PMap count block's destroy function (+4, object +8) and operator delete @ 0x00BFE9BC.
// Layout (PDB = retail): Area (C2DBoxI) +0x00, PMap (CCountedPointer<CMap>) +0x10, LevelName +0x18, LevelScriptName +0x1c,
//   MapUID +0x20, Used/Placed/Activated/Loading/LoadedOnPlayerProximity +0x24..+0x28, SerialiseScript +0x2c,
//   LevStamp +0x30, TngStamp +0x38, IsSea +0x40.
// Shape: the landed 0x0056A230 resize(n) form; CMapInfo's ctor and dtor inline (members destroyed in reverse, the
//   counted pointer's release re-reading its block).
// Form: explicit instantiation of the shared header's body.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // 0x0051B770
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CMAPINFO_CLEAR_CTOR                   // 0x004FDE50 expanded, 0x004FDDE0 called
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CMapInfo.h"
#include "stlport/fable_containers.h"
template void std::vector<CMapInfo>::resize(unsigned int);
