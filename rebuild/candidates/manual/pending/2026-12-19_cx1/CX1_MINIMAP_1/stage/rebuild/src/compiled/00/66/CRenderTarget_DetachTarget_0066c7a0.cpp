// CRegionMinimap::ReleaseSurface() -- release the minimap's CSurface (RegionMinimapSurface, +0x24) if it holds a D3D surface
// Leaf: ?ReleaseSurface@CRegionMinimap@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066C7A0, 16 bytes: `mov eax,[ecx+28h] ; test eax,eax ; je ; add ecx,24h ;
//   jmp ?Uninitialise@CSurface@@QAEXXZ 0x009F2E20 ; ret`.
// Name (CX1 link-first, 2026-12-19): Ego_r.pdb 0x006A1800 + FableWin.pdb 0x02185FB0 ?ReleaseSurface@CRegionMinimap@@QAEXXZ (public);
//   symbol map P1 (call-flow and reference families); the only CRegionMinimap member in either PDB that releases the surface. Its
//   caller CMiniMapDisplay::InitialiseMiniMapFileLoading_Region 0x00829D90 calls it on the RegionMinimap member (+0x54) after
//   the texture is built. The row is now the member on the shared engine/CRegionMinimap.h
//   (FABLE_RETAIL_CREGIONMINIMAP_RELEASESURFACE, declaration only).
//   Was a free __fastcall stand-in over a row-local pad struct, a spelling another row (0x006463F0) also defined.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DCOORDI_INITIALISE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_GETD3DSURFACE
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_CREGIONMINIMAP
#define FABLE_RETAIL_CREGIONMINIMAP_POPULATE
#define FABLE_RETAIL_CREGIONMINIMAP_BUILDTGA
#define FABLE_RETAIL_CREGIONMINIMAP_RELEASESURFACE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CMainGameComponent.h"
#include "engine/CRegionMinimap.h"

void CRegionMinimap::ReleaseSurface()
{
    if (RegionMinimapSurface.GetD3DSurface())
        RegionMinimapSurface.Uninitialise();
}
