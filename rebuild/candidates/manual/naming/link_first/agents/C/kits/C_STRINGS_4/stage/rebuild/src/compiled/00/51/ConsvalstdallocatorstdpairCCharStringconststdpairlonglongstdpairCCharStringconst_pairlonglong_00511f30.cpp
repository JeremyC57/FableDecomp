// std::_Construct(std::pair<const CCharString, C2DVector>* p, const std::pair<const CCharString, C2DVector>& value) -- copy-construct one element in place (STLport stl/_construct.h)
// Leaf: ??$_Construct@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@VC2DVector@@@0@ABU10@@Z
// Retail: Fable.exe @ 0x00511F30, __fastcall (p in ecx, value in edx), nothing for a null p.
// Name: CRegion holds a std::map<CCharString,C2DVector> (Ego_r.pdb: MiniMapRegionExitTextOffsets); FableWin.pdb constructs such pairs in region.obj and world_map.obj and in no other file. The neighbour 0x00511F10 is the one of the long map.
// Copies the key, then the two floats. Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared STLport header on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
template void __fastcall std::_Construct(std::pair<const CCharString, C2DVector>*, const std::pair<const CCharString, C2DVector>&);
