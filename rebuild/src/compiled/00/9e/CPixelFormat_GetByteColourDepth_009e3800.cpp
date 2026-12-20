// 009e3800 CPixelFormat::GetByteColourDepth
// Leaf: ?GetByteColourDepth@CPixelFormat@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E3800; FableWin.pdb ?GetByteColourDepth@CPixelFormat@@QBEKXZ (debug body in the
// 0x0308EFF0..0x0308F120 run; engine/CPixelFormat.h). The bit depth of the format's GD3DFormats record (stride 36) divided by 8.
// The body is the header's inline GetByteColourDepth (FABLE_RETAIL_CPIXELFORMAT_CONVERT), which the converter rows emit as pick-any copies;
// the callers that keep it out of line (0x00B67294 and the CTexture rows 0x009F31C0 ...) reach retail's one copy here, emitted through the
// scaffolding helper (rule-3 home change form (b)).
// Data: GD3DFormats 0x0129BA40 (Ego_r.pdb / FableWin.pdb / Ego_d.pdb ?GD3DFormats@@3QBVCD3DFormatInfo@@B), BitDepth +8: retail reads 0x0129BA48 + 36 * FormatIndex
//   (the landed row named that byte g_pixFmtTable; B2 kit B_PIXDEPTH_1, DATA_ADDEND.tsv).
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_CONVERT
#include "engine/CPixelFormat.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member as this row's COMDAT; the address-of form of the rule-3 home change)
typedef unsigned long (CPixelFormat::*GetByteColourDepthPtr)() const;
template<GetByteColourDepthPtr F> struct CAddressOfGetByteColourDepth { static GetByteColourDepthPtr Get() { return F; } };
template struct CAddressOfGetByteColourDepth<&CPixelFormat::GetByteColourDepth>;
}