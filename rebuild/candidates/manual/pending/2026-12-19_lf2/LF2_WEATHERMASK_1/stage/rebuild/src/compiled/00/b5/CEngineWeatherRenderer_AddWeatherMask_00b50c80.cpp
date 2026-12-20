// CEngineWeatherRenderer::AddWeatherMask(const CWeatherMask& mask, unsigned long flags) -- copy the 92-byte mask into the ring slot CurrentMask and advance the slot index modulo 3
// Leaf: ?AddWeatherMask@CEngineWeatherRenderer@@QAEXABVCWeatherMask@@K@Z
// Respell (LF2_WEATHERMASK_1): Ego_r.pdb 0x009F21E0 + FableWin.pdb 0x02D39AF0 spell the second parameter unsigned long (K); was `long unused` (J),
//   so the caller 0x00BB6B50 bound its own stand-in copy. Same bytes (the parameter is never read).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B50C80, length 59 bytes.
// Callees: none. Shape: the slot address is `CurrentMask * 0x5c + this + 0x66c` (imul by the element size, lea with the array base), the
// POD mask is copied with `rep movsd` (23 words), then CurrentMask is re-read, incremented and reduced with a signed `idiv` by 3 (the
// remainder in edx is stored). `ret 8`: the second dword argument is never read. Layout from engine/CEngineWeatherRenderer.h
// (WeatherMaskList +0x66c = CWeatherMask[3], CurrentMask +0x780) and the CWeatherMask PDB record (bounding sphere, box, inverse
// transform, scale: 92 bytes).
// Ported (LF2_WEATHERMASK_1) off its local CWeatherMask / CEngineWeatherRenderer models onto engine/CEngineWeatherRenderer.h (the
//   RENDERRAIN branch that lays out WeatherMaskList[3] +0x66C and CurrentMask +0x780, on 0x00B54890's define set) and engine/CWeatherMask.h,
//   with the guarded ADDWEATHERMASK declaration.
#include "fable_compiler.h"
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINEWEATHERRENDERER
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_BUFFERS
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERRAIN
#define FABLE_RETAIL_CENGINEWEATHERRENDERER_ADDWEATHERMASK
#define FABLE_RETAIL_CENGINEWEATHERSETTINGS_TAIL
#define FABLE_RETAIL_C3DBOUNDINGBOX
#include "engine/C3DVector.h"
#include "engine/CEngineWeatherRenderer.h"
#include "engine/CWeatherMask.h"

void CEngineWeatherRenderer::AddWeatherMask(const CWeatherMask& mask, unsigned long flags)
{
    WeatherMaskList[CurrentMask] = mask;
    CurrentMask = (CurrentMask + 1) % 3;
}
