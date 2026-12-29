// std::vector<std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > >::push_back(const value_type&) -- STLport push_back with the overflow path out of line
// Leaf: ?push_back@?$vector@U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@V?$allocator@U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBD310, length 91 bytes.
// Identity: the vector of CScriptBase::EntityScriptBindings; the callers are CScriptBase::AddEntityScriptBinding 0x00CB8230 and the map's Insert 0x00CBD670.
// Callees: CCharString::CCharString(const CCharString&) 0x0099EC30, _M_insert_overflow 0x00CBC940.
// Body: the shared STLport push_back (stlport/fable_containers.h), explicitly instantiated.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY      // the growth 0x00CBC940 calls them (__fastcall)
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CEntityScriptBindingBase;
typedef std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > TEntry;
template void std::vector<TEntry>::push_back(const TEntry&);
