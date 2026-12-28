// CDisplayManager::InitVirtualPixels() -- switch to resolution-independent virtual coordinates: whole virtual pixels per screen pixel (65536 / size, floored) and the resulting virtual screen size
// Naming (NF480 r2a, 2026-11-28): the global at 0x013961E8 is bound under its PDB data name VIRTUAL_SCREEN_WIDTH (was g_virtualScreenWidth; rename2 reject, T3 rename2).
// Leaf: ?InitVirtualPixels@CDisplayManager@@AAEXXZ
// Name: private in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BE980, length 130 bytes.
// Callees: floor @ 0x00BFEB8A (the CRT import thunk, called directly). Globals (doubles in .data): the virtual pixel scales
// @ 0x013CA800 (x) / 0x013CA808 (y), the virtual screen width @ 0x013961E8 and height @ 0x013961F0 (read by the landed
// 2D-coordinate helpers). Constant 65536.0 (double) @ 0x012387D8.
// Layout: PDB CDisplayManager: RenderTargetDimensions +0x194 (X) / +0x198 (Y), VirtualCoordsResolutionIndependant +0x254
// (PDB +596; the members before it match the PDB).
// Shape: statement by statement on the globals: each scale is stored, re-loaded for floor's double argument (one 8-byte argument
// slot opened once, `sub esp,8 ; ... add esp,8`) and stored again, then the extents are multiplied by the floored scales
// (`fild ; fmul [global]`).
#pragma function(floor)
extern "C" double __cdecl floor(double value);     // 0x00BFEB8A

extern double g_virtualPixelScaleX;                // 0x013CA800
extern double g_virtualPixelScaleY;                // 0x013CA808
extern double VIRTUAL_SCREEN_WIDTH;                // 0x013961E8
extern double VIRTUAL_SCREEN_HEIGHT;               // 0x013961F0

#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_INITVIRTUALPIXELS
#define FABLE_RETAIL_CDISPLAYMANAGER_INITVIRTUALPIXELS_PRIVATE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#include "engine/C2DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/CDisplayManager.h"

void CDisplayManager::InitVirtualPixels()
{
    VirtualCoordsResolutionIndependant = true;
    g_virtualPixelScaleX = 65536.0 / RenderTargetDimensions.X;
    g_virtualPixelScaleY = 65536.0 / RenderTargetDimensions.Y;
    g_virtualPixelScaleX = floor(g_virtualPixelScaleX);
    g_virtualPixelScaleY = floor(g_virtualPixelScaleY);
    VIRTUAL_SCREEN_WIDTH = RenderTargetDimensions.X * g_virtualPixelScaleX;
    VIRTUAL_SCREEN_HEIGHT = RenderTargetDimensions.Y * g_virtualPixelScaleY;
}