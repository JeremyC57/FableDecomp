// std::_Construct(std::pair<const CCharString, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)>* p, const std::pair<const CCharString, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)>& value) -- copy-construct one element in place (STLport stl/_construct.h)
// Leaf: ??$_Construct@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@U12@@std@@YIXPAU?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@0@ABU10@@Z
// Retail: Fable.exe @ 0x006F0560, __fastcall (p in ecx, value in edx), nothing for a null p.
// Name: The combat manager maps names to the functions that create a sequence; FableWin.pdb constructs this pair in combat_manager.obj (0x0243E4E0), and only there. The iterator of that map is 0x006F00F0.
// Copies the key, then the function pointer. Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared STLport header on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
class CCombatSequenceBase;
class CThingCreatureBase;
template void __fastcall std::_Construct(std::pair<const CCharString, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)>*, const std::pair<const CCharString, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)>&);
