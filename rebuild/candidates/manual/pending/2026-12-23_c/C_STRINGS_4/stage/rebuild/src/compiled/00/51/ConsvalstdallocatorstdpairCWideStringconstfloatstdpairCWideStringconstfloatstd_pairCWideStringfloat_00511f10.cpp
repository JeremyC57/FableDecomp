// std::_Construct(std::pair<const CCharString, long>* p, const std::pair<const CCharString, long>& value) -- copy-construct one element in place (STLport stl/_construct.h)
// Leaf: ??$_Construct@U?$pair@$$CBVCCharString@@J@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@J@0@ABU10@@Z
// Retail: Fable.exe @ 0x00511F10, __fastcall (p in ecx, value in edx), nothing for a null p.
// Name: CWorldMap holds a std::map<CCharString,long> (Ego_r.pdb: LoadedScriptedMapBrushes), the only map or record of world_map.obj / region.obj with a string and 4 bytes. The next function, 0x00511F30, is the one of the C2DVector map of the same file.
// Copies the key, then the value. Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared STLport header on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void __fastcall std::_Construct(std::pair<const CCharString, long>*, const std::pair<const CCharString, long>&);
