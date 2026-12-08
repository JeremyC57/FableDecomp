# B12B run-19 landing, 2026-12-08 (Account B): five rows

All five are RELOCATION_MATCH + test PASS under strict headers. Includer recheck: all 218 rows PASS. They are every includer of
CAIStateGroup_BanditSitRoundCampfire.h, CLandscapeTesselatorBase.h, CSalOutputKS.h and CTesselationData.h, plus a seeded 40-row sample of CCamera.h's
871 includers (CCamera.h has no `__LINE__` or assert text after its insertion). Under strict headers: 24 MATCH, 133 RELOCATION_MATCH, and
61 HEADER_POLICY. Those 61 PASS non-strict (2 MATCH, 59 RELOCATION_MATCH).

- **0x00B1BC80 NParticleEngine::CPSCDecalRenderer::GetComponentCost**, 4 grades. FableWin 0x02F55DA0 statement form, on existing opt-ins.
  - Copies of ScaleParticleDimensions, GFUnpackFloat and GFRoundFloatNear are EQ.
  - Name fix queued: 0x005CC530 RoundToDecimalPlaces -> `?GFRoundFloatNear@@YIMMJ@Z` (FableWin; one PDB).
- **0x00BE37E0 CLandscapeTesselatorBase::TesselateEdgeGeneric**, 2 grades. FableWin 0x02CBC6B0 form; object mode was not needed.
  - New add-only opt-ins:
    - CTesselationData.h BUFFER_ACCESSORS (one size assert pinned _AT);
    - CLandscapeTesselatorBase.h LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS and SETBRIDGEINDEXBUFFERSIZE_INLINE.
  - **Header debt:** the enumerator opt-in redefines `LANDSCAPE_EDGE_STRIP_SIDE`, which CLandscapeBackgroundPatch.h defines as an empty stand-in.
    The opt-in says it is not for a TU with both. One definition should carry FableWin's enumerators before any row (or object mode with the
    landed 0x00BE3970) needs both.
- **0x0093AA40 CAIStateGroup_BanditSitRoundCampfire::InitCreaturePosition**, 3 grades. FableWin 0x02B7D360 form.
  - New declaration opt-in in CAIStateGroup_BanditSitRoundCampfire.h. 12 of 12 bound copies are EQ.
  - Name fix queued: 0x00615220 is an ICF-folded list::size; the naming lane picks the instantiation.
- **0x00A0C6F0 CCamera::SetAngleYZ**, 1 grade. FableWin 0x030F62E0 form, with a declaration opt-in in CCamera.h.
- **0x00C5E4E0 CSalOutputKS::Create**, `/GS`, 1 grade. GameCODA 2.10 SDK source (retail is that SDK compiled with /GS).
  - New opt-in CSalOutputKS.h FABLE_RETAIL_CSALFILE_CREATE (CreateFileA import declaration, inline CSalFile::Create / IsOpen). It touches an
    A-area header.
  - The COM interfaces and GUIDs are modelled locally, as in the landed 0x00C5DB40.
  - Name fixes queued (SDK only, one source): 0x012B8FF4 and 0x00C5E220.

CCamera.h sample (seeded, 40 of 871): 00445bc0 00524290 00487120 00445960 0062b4d0 00441cb0 006c0970 0062aa70 00741460 00445bd0 004874a0 00446b40 00859ec0 00445ba0 00439bb0 0062ca20 008995d0 004473a0 00633b70 00876ca0 00633410 00bd2360 00afcc30 00446330 00b23990 004496b0 00636b00 0044a1a0 00bcf2e0 00446220 00774b40 006fda20 0064d92a 00761280 0069e2e0 0069ae80 006a9570 009582d0 00449a30 00b2b000 
