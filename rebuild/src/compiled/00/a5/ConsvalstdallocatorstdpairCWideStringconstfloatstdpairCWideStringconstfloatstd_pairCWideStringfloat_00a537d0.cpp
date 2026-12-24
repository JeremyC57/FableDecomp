// std::_Construct(std::pair<const CCharString, float>* p, const std::pair<const CCharString, float>& value) -- copy-construct one element in place (STLport stl/_construct.h)
// Leaf: ??$_Construct@U?$pair@$$CBVCCharString@@M@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@M@0@ABU10@@Z
// Retail: Fable.exe @ 0x00A537D0, __fastcall (p in ecx, value in edx), nothing for a null p.
// Name: The timing-event tree of C3DAnimation2 (map<CCharString,float>, 0x00A54620, 0x00A54950, 0x00A54E50) is the only container of the file with such an element; FableWin.pdb constructs the pair in lib_3d_animation_2.obj (0x0323BBF0). 0x006FB1A0 is the pair without the const.
// Copies the key, then the float. Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared STLport header on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void __fastcall std::_Construct(std::pair<const CCharString, float>*, const std::pair<const CCharString, float>&);
