// std::__uninitialized_fill_n for pair<CCharString,CCountedPointer<CEntityScriptBindingBase> > -- copy-construct n elements from value and return the end
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@IU12@@std@@YIPAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x00CBA4E0, 60 bytes, __fastcall, `ret 8`.
// Name: FableWin.pdb has std::_Construct of this pair in level_script_base.obj (0x0359CC50). The caller 0x00CBC940 releases the old elements with
//   __destroy_aux 0x00CBB200 of the same pair; the sort family of the same map (0x00CBC3C0, 0x00CBCF70) is landed under it.
// Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30. The counted pointer takes one more reference when it has a count.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CEntityScriptBindingBase;

typedef std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > TEntry;
template TEntry* __fastcall std::__uninitialized_fill_n(TEntry*, unsigned int, const TEntry&, const std::__false_type&);
