// std::vector<std::pair<CCharString,CCountedPointer<CEntityScriptBindingBase> > >::_M_insert_overflow -- grow the vector and insert n elements
// Flags: /O2 /Oy /W3
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@V?$allocator@U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@@2@@std@@IAEXPAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe @ 0x00CBC940. The element has 12 bytes: the string, then the counted pointer (Data, Info).
// Name: FableWin.pdb has std::_Construct of this pair in level_script_base.obj (0x0359CC50). The caller 0x00CBC940 releases the old elements with
//   __destroy_aux 0x00CBB200 of the same pair; the sort family of the same map (0x00CBC3C0, 0x00CBCF70) is landed under it.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x00CBA4A0 (twice), CCharString::CCharString(const CCharString&) 0x0099EC30 (the one-element
//   case), __uninitialized_fill_n 0x00CBA4E0, __destroy_aux 0x00CBB200, free 0x00BFEA14.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CEntityScriptBindingBase;

typedef std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > TEntry;
template void std::vector<TEntry>::_M_insert_overflow(TEntry*, const TEntry&, const std::__false_type&, unsigned int, bool);
