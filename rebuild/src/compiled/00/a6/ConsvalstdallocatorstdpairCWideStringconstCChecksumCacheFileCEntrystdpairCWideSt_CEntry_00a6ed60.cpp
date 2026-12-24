// std::_Construct(std::pair<CCharString, C3DDummyObject>* p, const std::pair<CCharString, C3DDummyObject>& value) -- copy-construct one element in place (STLport stl/_construct.h)
// Leaf: ??$_Construct@U?$pair@VCCharString@@VC3DDummyObject@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@VC3DDummyObject@@@0@ABU10@@Z
// Retail: Fable.exe @ 0x00A6ED60, __fastcall (p in ecx, value in edx), nothing for a null p.
// Name: FableWin.pdb has std::_Construct of the pairs with C3DHelperPoint and C3DDummyObject in this order in lib_physics_mesh_2.obj (0x0310A600, 0x0310A6C0); here they are 0x00A6ED30 and 0x00A6ED60. C3DDummyObject has 52 bytes (Ego_r.pdb), the 13 dwords copied. __uninitialized_copy of the pair is 0x00A6EE30.
// Copies the name, then the 52 bytes of the dummy object. Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared STLport header on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DDummyObject.h"
template void __fastcall std::_Construct(std::pair<CCharString, C3DDummyObject>*, const std::pair<CCharString, C3DDummyObject>&);
