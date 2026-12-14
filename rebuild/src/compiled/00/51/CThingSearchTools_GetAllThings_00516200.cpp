// CThingSearchTools::GetAllThings(const CFilter_Bind3<OverlappingArea, HasNavigationInformation, IsInQuestOrNullQuest>& filter, list<const CThingPhysical*>& result) -- appends every scan-visible physical thing whose ceil-rounded bounding circle overlaps the area, that has navigation information and is in the quest (or no quest)
// Grade: RELOCATION_MATCH retry1 (retail_asm) -- the landed engine CeilToLong asm helper for the radius, and the copied area grown IN PLACE (X1, X0, Y0, Y1) before the centre conversions (as 0x00516830)
// Retail-asm: 0x00516294 `fadd [ebp-14h]` + 0x00516297 `fistp dword ptr [ebp-0Ch]` -- the engine inline-assembly GFFloatToLongCeil(landed 0x00772720 / 0x006A68F0); VC7.1 C++ (long)x calls _ftol.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared engine/GFFloatToLongCeil.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// Naming (NF448, 2026-11-25): callee-only rebind of the list getter 0x0049C770 from the stand-in CThingSearchTools::PeekAllThings
// to its PDB spelling (Ego_r.pdb / FableWin.pdb) CThingSearchTools::PeekClassList() const (protected; this row's caller derives from
// CThingSearchTools), declared by the engine/CThingSearchTools.h add-only opt-in FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKCLASSLIST; the row
// keeps its CThingList view of the returned std::list<CClass*>. Leaf bytes and relocation offsets unchanged.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00516200, 423 bytes (+ padding to 432), `ret 8`, ebp frame; one caller 0x00509A98.
// Callees: PeekClassList() 0x0049C770, CTCPhysicsBase::GetBoundingInfo(C3DVector&, float&) const 0x006AF640, _ftol 0x00BFEA70 (six
//   conversions), CTCPhysicsBase virtual +0xa8, CThing virtual +0xdc (both arms of the navigation test), CThingFilter_
//   IsInQuestOrNullQuest::operator() 0x006A7C60, malloc 0x00BFEA0E (list node).
// Shape: the landed GetAllThings 0x004ACD70 (list result) with a by-reference Bind3; the OverlappingArea filter as in
//   0x00516830 (the inline-asm ceil, the area copy grown by the radius, the centre tested inside); the navigation test
//   calls the same thing slot on both arms of the physics-obstacle test.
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
//   The result: STLport list<T*>; push_back is insert(end(), x), the node comes from the CRT malloc 0x00BFEA0E.
//   ---- the overlapping-area filter (inline in retail) ----------------------------------------------------------------
//   the engine's inline-assembly ceil helper (the landed CTCShop::GetMaxStock 0x00772720 / CThingPhysical::ModifyHealth 0x006A68F0 CeilToLong, verbatim)
//   NF537 (2026-11-30; F535-2 / NF533 C2h, R491-6): the inline filter body takes the if-wrapped form (`if (physics) { ... } return false;`, the
//   false exit laid out last) of the landed sibling emitters 0x00511710 / 0x00511810 / 0x00511910 / 0x005163B0 / 0x00516530 / 0x005166B0, so
//   this object's pick-any ??RCThingFilter_OverlappingArea@@QBE_NABVCThing@@@Z copy reads EQ at 0x0050EF30 (242 bytes; the early-return
//   form emitted 238). The inlined leaf is unchanged (raw-equal).
//   The thing's navigation query (virtual slot 55, +0xdc) reached through two inline paths (physics obstacle or not)
//   that both end in the same virtual call, as in retail.
//   Every scan-visible thing of the whole thing list that is of type TThing and passes the filter.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00516200 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_C2DBOXI
// Flags: /Gr
// Leaf: ??$GetAllThings@VCThingPhysical@@V?$list@PBVCThingPhysical@@V?$allocator@PBVCThingPhysical@@@std@@@std@@V?$CFilter_Bind3@VCThingFilter_OverlappingArea@@VCThingFilter_HasNavigationInformation@@VCThingFilter_IsInQuestOrNullQuest@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind3@VCThingFilter_OverlappingArea@@VCThingFilter_HasNavigationInformation@@VCThingFilter_IsInQuestOrNullQuest@@@@AAV?$list@PBVCThingPhysical@@V?$allocator@PBVCThingPhysical@@@std@@@std@@@Z
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGPHYSICAL_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_TYPEMASK
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_NAVIGATION_FILTERS_PASS33
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_MINIMAP_AREA_FILTER_PASS31
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#include "fable_string.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_OverlappingArea.h"
#include "engine/CThingFilter_HasNavigationInformation.h"
#include "engine/CThingFilter_IsInQuestOrNullQuest.h"
#include "engine/CFilter_Bind3.h"
typedef CFilter_Bind3<CThingFilter_OverlappingArea,CThingFilter_HasNavigationInformation,CThingFilter_IsInQuestOrNullQuest> NavFilter;
typedef std::list<const CThingPhysical*> Results;
template void CThingSearchTools::GetAllThings<CThingPhysical, Results, NavFilter>(const NavFilter&,Results&) const;
