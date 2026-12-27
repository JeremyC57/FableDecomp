// CRenderManagerCore::CRenderManagerCore(CDisplayManager& displayManager, unsigned long initFlags) -- construct the render-state base, bind the display manager, and clear the per-stage texture bindings
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0AFE0, length 116 bytes (+12 int3 padding).
// PDB: ??0CRenderManagerCore@@QAE@AAVCDisplayManager@@K@Z.
// Shape: the second argument goes to the out-of-line CRenderStateManager(unsigned long) base ctor (0x00A05970);
// DisplayManager (+0x3A3C) is set from an argument, so it stores before the vtable store (0x0129C9A4); then the
// in-place members in declaration order: the CPixelFormat at +0x3A48 (inline ctor, FormatIndex = -1), the
// CSystemFont at +0x3A4C (out-of-line CInitBaseClass base ctor 0x0099A310, then its own vtable 0x0129C998), and the
// body clears CurrentlySelectedTextures[8] (+0x3D00) with an element loop VC unrolls into eight `mov [..],eax`.
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_SYSTEMFONT
#define FABLE_RETAIL_CRENDERMANAGERCORE_SCREENPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT
#include "engine/CRenderManagerCore.h"
#include "../src/compiled/00/a0/CSystemFont_CSystemFont_00a0a8f0.cpp"   // the constructor before this one, which this one expands

CRenderManagerCore::CRenderManagerCore(CDisplayManager& displayManager, unsigned long initFlags)
    : CRenderStateManager(initFlags), DisplayManager(&displayManager)
{
    for (long i = 0; i < 8; ++i)
        CurrentlySelectedTextures[i] = 0;
}
