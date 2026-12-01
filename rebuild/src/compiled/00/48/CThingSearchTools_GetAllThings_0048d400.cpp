// CThingSearchTools::GetAllThings<CThing, std::vector<CThing*>, CThingFilter_HasTC>(const CThingFilter_HasTC&, std::vector<CThing*>&) const
// Leaf: ??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_HasTC@@@CThingSearchTools@@QBEXABVCThingFilter_HasTC@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048D400, 140 bytes (`ret 8`).
// NF562 (2026-12-01): was the row-local CThingSearchToolsMethods model, self
//   ??$GetAllThings@...@CThingSearchToolsMethods@@QAEX... (a stand-in spelling); now the shared const member template of
//   engine/CThingSearchTools.h (FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY, with the _EGOD scan order, CTHING_STATTYPEFLAGS and
//   CTHING_SCANINCLUSION_ISALIVE of the landed 0x008E3BB0), emitted pick-any through the nf86 / nf88 address helper (like 0x008E3BB0):
//   the landed 0x008A7F60 emits the same COMDAT equal to retail; the binder 0x00501450's copy differed (RN562-6) and is re-authored in the
//   same NF564 unit (F562-9: its define set gains _EGOD / STATTYPEFLAGS / SCANINCLUSION_ISALIVE, its copy now EQ). Self = Ego_r.pdb / FableWin.pdb
//   ??$GetAllThings@VCThing@@V?$vector@PAVCThing@@...@VCThingFilter_HasTC@@@CThingSearchTools@@QBEX... (Ego_r 0x004964F0, FableWin
//   0x01813A12 thunk), the spelling the table already binds here under witness 0x00501450. NF542-2: retail calls PeekClassList 0x0049C770,
//   CThingFilter_HasTC::operator() 0x006A80A0, vector<CThing*>::_M_insert_overflow 0x00436AC0; Ego_r's twin calls PeekClassList first.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared GetAllThings<CThing, vector<CThing*>, CThingFilter_HasTC> so this
// object emits it out of line as a pick-any COMDAT (retail 0x0048D400 is that out-of-line copy). Internal to this TU; never called.
void (CThingSearchTools::* ReferenceGetAllThingsCThingHasTC())(const CThingFilter_HasTC&, std::vector<CThing*>&) const
{
    return &CThingSearchTools::GetAllThings<CThing, std::vector<CThing*>, CThingFilter_HasTC>;
}
}
