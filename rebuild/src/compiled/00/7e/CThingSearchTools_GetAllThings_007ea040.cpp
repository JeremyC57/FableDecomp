// CThingSearchTools::GetAllThings(const TFilter& filter, TContainer& result) [TThing = CThing, TContainer = std::list<CIntelligentPointer<CThing> >, TFilter = CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InRegion>] -- append an intelligent pointer to every scan-visible thing passing both filters to the result list
// Naming (NF448, 2026-11-25): callee-only rebind of the list getter 0x0049C770 from the stand-in CThingSearchTools::PeekAllThings
// to its PDB spelling (Ego_r.pdb / FableWin.pdb) CThingSearchTools::PeekClassList() const (protected; this row's caller derives from
// CThingSearchTools), declared by the engine/CThingSearchTools.h add-only opt-in FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKCLASSLIST; the row
// keeps its CThingList view of the returned std::list<CClass*>. Leaf bytes and relocation offsets unchanged.
// Retail: Fable.exe (TLC, VC7.1) @ 0x007EA040, 159 bytes (+ int3 padding to 160) (`ret 8`).
// Callees: PeekClassList() 0x0049C770, CThingFilter_HasTC::operator() 0x006A80A0, CThingFilter_InRegion::operator() 0x006A7960,
// list<CIntelligentPointer<CThing> >::push_back 0x004BA4E0, CIntelligentPointer<CThing> vtable 0x01238C6C.
// Model: CThingSearchTools from engine/CThingSearchTools.h (`this` is only passed through to the list getter);
// CThing, the thing lists, the result container and the filters are local retail-layout models.
// Shape: scan test, then the type-mask test (mask copied into a local), then the filter on the thing reference.
// A vector push takes a by-value ThingCast<T> temporary (homed in the dead argument slot and shared with the
// __true_type tag: the same-TU noinline overflow stand-in shows VC7.1 the tag is never read); a list push
// inserts before end() reading end()->prev once; an intelligent-pointer push builds a named temporary.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   ---- CThing (retail layout; Ego_r.pdb offsets in brackets) -------------------------------------
//   Retail CThing sits 0x10 below the PDB from ThingTypeFlags on: UsingComponents +0x20 [PDB +0x20],
//   ThingTypeFlags +0x6c [PDB +0x7c], the state bit byte +0x91 [PDB +0xa1] = Dead 0x01,
//   IncludeInThingScans 0x04, Activated 0x08, InLimbo 0x20.
//   CThing::IsIncludedInThingScans (out of line at 0x0048BC40), inlined here.
//   The type test: the mask is copied into a local first, so the CThing (mask 0) test folds late and
//   keeps retail's `xor dl,dl ; jne`, and a byte-sized mask compares through the low byte.
//   The thing as the searched type, returned by value (a fresh temporary for push_back's const T&).
//   The thing manager's lists: std::list<CThing*> (STLport: the node pointer at +0, node = next, prev, value).
//   The result: STLport list<CIntelligentPointer<T> >, push_back out of line (0x004BA4E0); the pointer is built in a
//   named stack temporary: CBaseIntelligentPointer() 0x00A01B10, SetPItem 0x00A01B90, ~CBaseIntelligentPointer 0x00A01C10.
//   Every scan-visible thing of the whole thing list that is of type TThing and passes the filter.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007ea040 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$GetAllThings@VCThing@@V?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InRegion@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InRegion@@@@AAV?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_THING_IN_REGION_PASS33
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingSearchTools.h"

typedef CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InRegion> RegionFilter;
typedef std::list<CIntelligentPointer<CThing> > Things;
template void CThingSearchTools::GetAllThings<CThing, Things, RegionFilter>(const RegionFilter&, Things&) const;
