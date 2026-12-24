// std::_Construct(std::pair<const CCharString, CIVCountedPointer<CAnimComponentBase> >* p, const std::pair<const CCharString, CIVCountedPointer<CAnimComponentBase> >& value) -- copy-construct one element in place (STLport stl/_construct.h)
// Leaf: ??$_Construct@U?$pair@$$CBVCCharString@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@0@ABU10@@Z
// Retail: Fable.exe @ 0x005E0F40, __fastcall (p in ecx, value in edx), nothing for a null p.
// Name: CAnimationSet maps names to components; FableWin.pdb constructs this pair in animation_set.obj (0x01FADB10), and only there. The rows around it are of the same file.
// Copies the key, then the counted pointer (Data, and one more reference when it is not null). Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared STLport header on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_COUNTED_COPY
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimComponentBase.h"
#include "engine/CIVCountedPointer.h"
template void __fastcall std::_Construct(std::pair<const CCharString, CIVCountedPointer<CAnimComponentBase> >*, const std::pair<const CCharString, CIVCountedPointer<CAnimComponentBase> >&);
