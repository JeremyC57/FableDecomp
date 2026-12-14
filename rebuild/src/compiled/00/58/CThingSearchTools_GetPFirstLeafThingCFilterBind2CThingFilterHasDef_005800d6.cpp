// CThingSearchTools::GetPFirstLeafThing<CFilter_Bind2<CThingFilter_HasDefName,CThingFilter_HasScriptData>,CThingMarker>(const CFilter_Bind2<..>&, CThingMarker**) -- first scan-visible marker (type list 0x0b) passing both bound filters
// Naming (naming wave 23): the search templates call the filter on a reference (`filter(*p)`); CFilter_Bind2/3 hold their filters by pointer (Ego_r.pdb F1/F2/F3) and forward the reference; each CThingFilter_X::operator() takes its PDB `const T&` (DECISIONS_W22_RESOLVED item 2).
// Retail: Fable.exe 0x005800D6, 91 bytes.
// Callees: CThingSearchTools::PeekTypeList(long) 0x0049C780 (`this` passed through in ecx, returns the
// per-type thing list), CThing::IsIncludedInThingScans 0x0048BC40, CThingFilter_HasDefName::operator()
// 0x006A7BE0, CThingFilter_HasScriptData::operator() 0x006A7E70.
// The generated CThingSearchTools.h models `this`; the list (VC6 Dinkumware: head node at +0, node
// next/prev/value) and the filters are local models. Leaf selector: the template's mangled name.
// Shape: a size-optimised TU (`#pragma optimize("s", on)`: unaligned loop head, the found path shares
// the epilogue with a `jmp`); the member template; the bound filter holds its two filters by reference (`[filter+0]`,
// `[filter+4]` re-read per test) and is `__forceinline` `a(thing) && b(thing)` (under /Os
// a plain inline operator() stays out of line); the loop re-reads end()
// (`cmp esi,[ebx]`); the found path stores the out pointer and shares the epilogue (`jmp`).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/004a1cb0/respell/005800d6 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??$GetPFirstLeafThing@V?$CFilter_Bind2@VCThingFilter_HasDefName@@VCThingFilter_HasScriptData@@@@VCThingMarker@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind2@VCThingFilter_HasDefName@@VCThingFilter_HasScriptData@@@@PAPAVCThingMarker@@@Z
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_TYPEACCESSORS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGMARKER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_OUTOFLINE
#define FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_FILLRENDERLISTS
#include "fable_compiler.h"
#include "engine/CThingManager.h"
#include "engine/CThingMarker.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasDefName.h"
#include "engine/CThingFilter_HasScriptData.h"

inline __declspec(noinline) const std::list<CClass*>& CThingSearchTools::PeekTypeList(long type) const
{
    return ThingManager.GetTypeList(static_cast<unsigned char>(type));
}

#pragma optimize("s",on)
template bool CThingSearchTools::GetPFirstLeafThing<CFilter_Bind2<CThingFilter_HasDefName, CThingFilter_HasScriptData>, CThingMarker>(const CFilter_Bind2<CThingFilter_HasDefName, CThingFilter_HasScriptData>& filter,CThingMarker** out) const;
