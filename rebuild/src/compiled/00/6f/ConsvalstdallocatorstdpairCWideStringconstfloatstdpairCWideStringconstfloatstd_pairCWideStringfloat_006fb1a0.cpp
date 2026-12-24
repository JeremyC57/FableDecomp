// std::_Construct(std::pair<CCharString, float>* p, const std::pair<CCharString, float>& value) -- copy-construct one element in place (STLport stl/_construct.h)
// Leaf: ??$_Construct@U?$pair@VCCharString@@M@std@@U12@@std@@YIXPAU?$pair@VCCharString@@M@0@ABU10@@Z
// Retail: Fable.exe @ 0x006FB1A0, __fastcall (p in ecx, value in edx), nothing for a null p.
// Name: The next function, 0x006FB1C0, is __uninitialized_copy of this pair, 0x006FB200 its __uninitialized_fill_n. FableWin.pdb has std::_Construct of the pair (0x0323ED20).
// Copies the string, then the float. Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared STLport header on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void __fastcall std::_Construct(std::pair<CCharString, float>*, const std::pair<CCharString, float>&);
